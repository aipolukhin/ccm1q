/* Call records (make_recorder.py's format) read back: the file mapped whole (mmap), each
   record's blocks restored to their addresses (a region's bytes after `stored` zero) or
   handed out (the strings an argument or the value points to, a FILE argument's text). */
#ifndef RECORDS_H
#define RECORDS_H
void *mmap(void *at, unsigned int length, int protection, int flags, int fd, long offset);
int open(const char *path, int flags, ...);
int close(int fd);
long lseek(int fd, long offset, int whence);
void *memset(void *at, int c, unsigned int n);

typedef struct
{
  unsigned int kind, index, address, length, stored;
  const unsigned char *bytes;
} RecordBlock;

typedef struct
{
  const unsigned char *at, *end;         /* the record's words after its length */
  unsigned int function, sequence, depth, arguments;
  const unsigned int *argument;
  unsigned int before_count, after_count, value, text_length;
  const unsigned char *before, *after;   /* the first block of each list */
  const char *text;
} Record;

/* the file mapped, its records' bounds */
static const unsigned char *records_map(const char *path, unsigned int *length)
{
  int fd = open(path, 0);
  long n = fd < 0 ? -1 : lseek(fd, 0, 2);
  const unsigned char *data = n > 8 ? mmap(0, (unsigned int)n, 1, 2, fd, 0) : 0;   /* PROT_READ, MAP_PRIVATE */
  if ( fd >= 0 )
    close(fd);
  if ( !data || data == (void *)-1 || memcmp(data, "CCMREC01", 8) )
    return 0;
  *length = (unsigned int)n;
  return data;
}

static const unsigned char *record_skip_blocks(const unsigned char *p, unsigned int count)
{
  while ( count-- )
  {
    unsigned int stored;
    memcpy(&stored, p + 16, 4);
    p += 20 + ((stored + 3) & ~3u);
  }
  return p;
}

/* the record at p (0 at the end); *next the one after */
static int record_read(const unsigned char *p, const unsigned char *end, Record *r, const unsigned char **next)
{
  unsigned int length;
  const unsigned char *q;
  if ( p + 4 > end )
    return 0;
  memcpy(&length, p, 4);
  *next = p + 4 + length;
  q = p + 4;
  memcpy(&r->function, q, 4), memcpy(&r->sequence, q + 4, 4), memcpy(&r->depth, q + 8, 4), memcpy(&r->arguments, q + 12, 4);
  r->argument = (const unsigned int *)(q + 16);
  q += 16 + 4 * r->arguments;
  memcpy(&r->before_count, q, 4), r->before = q + 4;
  q = record_skip_blocks(q + 4, r->before_count);
  memcpy(&r->value, q, 4), memcpy(&r->after_count, q + 4, 4), r->after = q + 8;
  q = record_skip_blocks(q + 8, r->after_count);
  memcpy(&r->text_length, q, 4), r->text = (const char *)(q + 4);
  return 1;
}

/* block k of a list */
static void record_block_at(const unsigned char *list, unsigned int k, RecordBlock *b)
{
  const unsigned char *p = record_skip_blocks(list, k);
  memcpy(&b->kind, p, 4), memcpy(&b->index, p + 4, 4), memcpy(&b->address, p + 8, 4), memcpy(&b->length, p + 12, 4), memcpy(&b->stored, p + 16, 4);
  b->bytes = p + 20;
}

/* the regions of a list put back where they were */
static void record_restore(const unsigned char *list, unsigned int count)
{
  unsigned int k;
  RecordBlock b;
  for ( k = 0; k < count; ++k )
  {
    record_block_at(list, k, &b);
    if ( b.kind )
      continue;
    memcpy((void *)b.address, b.bytes, b.stored);
    memset((char *)b.address + b.stored, 0, b.length - b.stored);
  }
}

/* a list's block of kind / index (its bytes, length; 0 none) */
static const unsigned char *record_find(const unsigned char *list, unsigned int count, unsigned int kind, unsigned int index, unsigned int *length)
{
  unsigned int k;
  RecordBlock b;
  for ( k = 0; k < count; ++k )
  {
    record_block_at(list, k, &b);
    if ( b.kind == kind && (kind == 0 ? b.address == index : b.index == index) )
    {
      *length = b.stored;
      return b.bytes;
    }
  }
  return 0;
}
#endif
