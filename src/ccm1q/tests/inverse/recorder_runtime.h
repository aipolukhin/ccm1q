/* The call recorder's runtime (make_recorder.py's wrappers): records built in memory per
   call (nested calls each their own), written to the records file through one buffer.
   The format is make_recorder.py's; what a call prints is captured in one file per
   nesting depth kept open (rewound, read back with pread) and passed on to the stream the
   call had. */
#ifndef RECORDER_RUNTIME_H
#define RECORDER_RUNTIME_H
extern int named_sds_main(int argc, const char **argv, const char **envp) __asm__("named_sds_main");
extern FILE *asm_output_recorded __asm__("DAT_004a26c0");
extern FILE *__cdecl lib_fopen_recorded(const char *name, const char *mode) __asm__("FUN_00497720");
extern int __cdecl lib_fclose_recorded(FILE *stream) __asm__("FUN_00498b60");
extern char *__cdecl lib_fgets_recorded(char *buffer, int size, FILE *stream) __asm__("_fgets");
extern int __cdecl lib_fputs_recorded(const char *text, FILE *stream) __asm__("_fputs");
extern int __cdecl lib_fseek_recorded(FILE *stream, long offset, int whence) __asm__("_fseek");
extern long __cdecl lib_ftell_recorded(FILE *stream) __asm__("_ftell");
extern int __cdecl lib_fflush_recorded(FILE *stream) __asm__("_fflush");
void *malloc(unsigned int size);
void *realloc(void *p, unsigned int size);
void free(void *p);
int open(const char *path, int flags, ...);
int write(int fd, const void *buffer, unsigned int size);
int close(int fd);
int pread(int fd, void *buffer, unsigned int count, long offset);
int sprintf(char *out, const char *format, ...);

#define RECORD_DEPTHS 32

typedef struct
{
  unsigned char *bytes;
  unsigned int length, capacity;
  unsigned int before_count_at, after_count_at, blocks;
  const unsigned int (*regions)[2];
  int region_count;
  unsigned int *before_at;      /* each region's stored bytes in the record */
  FILE *saved_output, *file_copy;
  char *text;
  unsigned int text_length;
  int depth;
} RecordCall;

static int record_depth;
static const char *record_path;   /* (opened at each flush: the compiler closes descriptors it did not open) */
static unsigned int record_sequence;
static unsigned char record_out[1 << 20];
static unsigned int record_out_used;
static FILE *record_capture[RECORD_DEPTHS];

static void record_write(const void *bytes, unsigned int n)
{
  int fd = open(record_path, 01 | 02000);   /* O_WRONLY | O_APPEND */
  write(fd, bytes, n);
  close(fd);
}

static void record_flush(void)
{
  if ( record_out_used )
    record_write(record_out, record_out_used);
  record_out_used = 0;
}

static void record_open(const char *path)
{
  int fd = open(path, 01 | 0100 | 01000, 0644);   /* O_WRONLY | O_CREAT | O_TRUNC */
  write(fd, "CCMREC01", 8);
  close(fd);
  record_path = path;
}

static void record_put(RecordCall *c, const void *from, unsigned int n)
{
  if ( c->length + n + 4 > c->capacity )
  {
    while ( c->length + n + 4 > c->capacity )
      c->capacity = c->capacity ? c->capacity * 2 : 4096;
    c->bytes = realloc(c->bytes, c->capacity);
  }
  memcpy(c->bytes + c->length, from, n);
  c->length += n;
}

static void record_word(RecordCall *c, unsigned int w)
{
  record_put(c, &w, 4);
}

static void record_pad(RecordCall *c)
{
  static const unsigned char zero[4];
  if ( c->length & 3 )
    record_put(c, zero, 4 - (c->length & 3));
}

/* a block: the bytes up to the last nonzero one stored; its bytes' offset in the record */
static unsigned int record_block(RecordCall *c, unsigned int kind, unsigned int index, const void *at, unsigned int length)
{
  const unsigned char *p = at;
  unsigned int stored = length, offset;
  while ( stored && !p[stored - 1] )
    --stored;
  record_word(c, kind), record_word(c, index), record_word(c, (unsigned int)at), record_word(c, length), record_word(c, stored);
  offset = c->length;
  record_put(c, p, stored);
  record_pad(c);
  ++c->blocks;
  return offset;
}

static void record_begin(RecordCall *c, unsigned int function, const unsigned int *arguments, int count, const unsigned int (*regions)[2], int region_count)
{
  int k;
  memset(c, 0, sizeof(*c));
  c->depth = record_depth++;
  c->regions = regions, c->region_count = region_count;
  record_word(c, 0);                              /* (the length, set at the end) */
  record_word(c, function), record_word(c, record_sequence++), record_word(c, (unsigned int)c->depth);
  record_word(c, (unsigned int)count);
  for ( k = 0; k < count; ++k )
    record_word(c, arguments[k]);
  c->before_count_at = c->length;
  record_word(c, 0);
  c->before_at = malloc(sizeof(unsigned int) * (region_count + 1));
  for ( k = 0; k < region_count; ++k )
    if ( regions[k][1] )
      c->before_at[k] = record_block(c, 0, k, (const void *)regions[k][0], regions[k][1]);
}

static void record_string(RecordCall *c, unsigned int kind, unsigned int index, const char *text)
{
  if ( text && (unsigned int)text >= 0x1000 )
    record_block(c, kind, index, text, strlen(text) + 1);
}

static void record_buffer(RecordCall *c, unsigned int kind, unsigned int index, const void *at, unsigned int length)
{
  if ( at && (unsigned int)at >= 0x1000 )
    record_block(c, kind, index, at, length);
}

/* a FILE argument: its stream read whole into the record, the call reads a copy */
static FILE *record_file(RecordCall *c, unsigned int index, FILE *stream)
{
  static char line[4096], name[64];
  char *text = 0;
  unsigned int n = 0, capacity = 0, k;
  FILE *copy;
  while ( lib_fgets_recorded(line, sizeof(line), stream) )
  {
    k = strlen(line);
    if ( n + k + 1 > capacity )
      capacity = (n + k + 1) * 2, text = realloc(text, capacity);
    memcpy(text + n, line, k), n += k;
  }
  sprintf(name, "record-file-%d.s", c->depth);
  copy = lib_fopen_recorded(inv_inst_scratch_path(name), "w");
  if ( text )
    text[n] = 0, lib_fputs_recorded(text, copy);
  lib_fclose_recorded(copy);
  record_word(c, 3), record_word(c, index), record_word(c, (unsigned int)stream), record_word(c, n), record_word(c, n);
  if ( n )
    record_put(c, text, n);
  record_pad(c);
  ++c->blocks;
  free(text);
  c->file_copy = lib_fopen_recorded(inv_inst_scratch_path(name), "r");
  return c->file_copy;
}

static void record_call_begin(RecordCall *c)
{
  memcpy(c->bytes + c->before_count_at, &c->blocks, 4);
  c->blocks = 0;
  if ( c->depth < RECORD_DEPTHS )
  {
    if ( !record_capture[c->depth] )
    {
      char name[64];
      sprintf(name, "record-%d.s", c->depth);
      record_capture[c->depth] = lib_fopen_recorded(inv_inst_scratch_path(name), "w+b");
    }
    lib_fseek_recorded(record_capture[c->depth], 0, 0);
    c->saved_output = asm_output_recorded;
    asm_output_recorded = record_capture[c->depth];
  }
}

static void record_call_end(RecordCall *c)
{
  if ( c->depth < RECORD_DEPTHS )
  {
    FILE *capture = record_capture[c->depth];
    long n;
    lib_fflush_recorded(capture);
    n = lib_ftell_recorded(capture);
    c->text = malloc((unsigned int)n + 1);
    n = pread(capture->_file, c->text, (unsigned int)n, 0);
    c->text[n < 0 ? 0 : n] = 0, c->text_length = n < 0 ? 0 : (unsigned int)n;
    asm_output_recorded = c->saved_output;
    if ( c->text_length && asm_output_recorded )
      lib_fputs_recorded(c->text, asm_output_recorded);   /* (the stream the call had) */
  }
  if ( c->file_copy )
    lib_fclose_recorded(c->file_copy), c->file_copy = 0;
}

/* the value, then the regions that changed */
static void record_value(RecordCall *c, unsigned int value)
{
  int k;
  record_word(c, value);
  c->after_count_at = c->length;
  record_word(c, 0);
  for ( k = 0; k < c->region_count; ++k )
  {
    const unsigned char *now = (const unsigned char *)c->regions[k][0];
    unsigned int length = c->regions[k][1], stored, q;
    int changed = 0;
    if ( !length )
      continue;
    memcpy(&stored, c->bytes + c->before_at[k] - 4, 4);
    changed = memcmp(now, c->bytes + c->before_at[k], stored) != 0;
    for ( q = stored; !changed && q < length; ++q )
      changed = now[q] != 0;
    if ( changed )
      record_block(c, 0, k, now, length);
  }
}

static void record_end(RecordCall *c)
{
  unsigned int total;
  memcpy(c->bytes + c->after_count_at, &c->blocks, 4);
  record_word(c, c->text_length);
  if ( c->text_length )
    record_put(c, c->text, c->text_length);
  record_pad(c);
  total = c->length - 4;
  memcpy(c->bytes, &total, 4);
  if ( record_out_used + c->length > sizeof(record_out) )
    record_flush();
  if ( c->length > sizeof(record_out) )
    record_write(c->bytes, c->length);
  else
    memcpy(record_out + record_out_used, c->bytes, c->length), record_out_used += c->length;
  free(c->bytes), free(c->before_at), free(c->text);
  if ( !--record_depth )
    record_flush();          /* (the outermost call done: the compiler may leave by _exit) */
}
#endif
