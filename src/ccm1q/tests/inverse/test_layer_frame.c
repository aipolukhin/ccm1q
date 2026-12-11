/* The frame layer's inverses on the real calls: the call records of the 12 C1 TUs
   (make_recorder.py, record_frame.c).  Each recorded call is run again from its record
   (its text and value the same), then its inverse on the outputs must give the inputs.
   Usage: inverse_test.py test_layer_frame.c Z:options FILE... */
#include "ccm1q_raw.h"
#include "compiler_init.h"
#include "inverse.h"
#include "records.h"
extern int lib_printf(const char *format, ...) __asm__("FID_conflict:_wprintf");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern FILE *__cdecl lib_fopen(const char *name, const char *mode) __asm__("FUN_00497720");
extern int __cdecl lib_fseek(FILE *stream, long offset, int whence) __asm__("_fseek");
extern long __cdecl lib_ftell(FILE *stream) __asm__("_ftell");
extern int __cdecl lib_fflush(FILE *stream) __asm__("_fflush");
int pread(int fd, void *buffer, unsigned int count, long offset);
extern int __cdecl hex_digit(int number) __asm__("FUN_00494580");
extern char *__cdecl hex_digits(unsigned int number, int digits) __asm__("FUN_0048f44a");
extern char *__cdecl hex_text(unsigned int number) __asm__("FUN_0048f4c1");
extern char *__cdecl format_number(char *out, unsigned int number, int is_signed) __asm__("FUN_0048f510");
extern int __cdecl fits_signed(int number, int width) __asm__("FUN_0048f5e1");
extern int __cdecl select_section(int section) __asm__("FUN_00454ad8");
extern int __cdecl format_register_list(char *out, int mask, int first, int last) __asm__("FUN_0041f4a9");
extern int __cdecl save_registers(int mask) __asm__("FUN_0041f21d");
extern int __cdecl restore_registers(int mask) __asm__("FUN_0041f7ad");
extern int __cdecl begin_frame(int needs_frame_link) __asm__("FUN_0041f55c");
extern int __cdecl endfrm(int needs_frame_link, int is_interrupt, int callee_pop_bytes, int return_kind) __asm__("FUN_0041f9d5");
extern char hex_overflow_test __asm__("DAT_004becb4");
extern int current_section_test __asm__("DAT_004bd604");
extern int registers_taken_test __asm__("DAT_004bdc24");
extern int frame_size_test __asm__("DAT_004bdc20");

static FILE *capture;
static FILE *capture_begin(void)
{
  FILE *saved = asm_output;
  if ( !capture )
    capture = lib_fopen(inv_inst_scratch_path("frame.s"), "w+b");
  lib_fseek(capture, 0, 0);
  asm_output = capture;
  return saved;
}
static int capture_end(FILE *saved, char *out, int max)
{
  long n;
  lib_fflush(capture);
  n = lib_ftell(capture);
  if ( n > max - 1 )
    n = max - 1;
  n = pread(capture->_file, out, (unsigned int)n, 0);
  out[n < 0 ? 0 : n] = 0;
  asm_output = saved;
  return (int)n;
}


typedef struct
{
  unsigned int function;
  const char *name;
  int calls, forward, found;
} Count;
static Count counts[] = {
  {0x00494580, "hex_digit"}, {0x0048f44a, "hex_digits"}, {0x0048f4c1, "hex_text"}, {0x0048f510, "format_number"}, {0x0048f5e1, "fits_signed"},
  {0x00454ad8, "select_section"}, {0x0041f4a9, "format_register_list"}, {0x0041f21d, "save_registers"}, {0x0041f7ad, "restore_registers"},
  {0x0041f55c, "begin_frame"}, {0x0041f9d5, "endfrm"},
};
#define COUNTS ((int)(sizeof(counts) / sizeof(counts[0])))

static void replay_record(const Record *r)
{
  static char buffer[4][4096], printed[1 << 16];
  unsigned int a[4] = {0, 0, 0, 0}, k, n, value = 0;
  int q, found = 0, before_section, before_taken, before_frame;
  Count *count = 0;
  for ( q = 0; q < COUNTS; ++q )
    if ( counts[q].function == r->function )
      count = &counts[q];
  if ( !count )
    return;
  ++count->calls;
  record_restore(r->before, r->before_count);
  for ( k = 0; k < r->arguments && k < 4; ++k )
  {
    const unsigned char *b = record_find(r->before, r->before_count, 1, k, &n);
    a[k] = r->argument[k];
    if ( b )
      memcpy(buffer[k], b, n), memset(buffer[k] + n, 0, sizeof(buffer[k]) - n), a[k] = (unsigned int)buffer[k];
  }
  before_section = current_section_test, before_taken = registers_taken_test, before_frame = frame_size_test;
  {
    FILE *saved = capture_begin();
    switch ( r->function )
    {
      case 0x00494580: value = (unsigned int)hex_digit((int)a[0]); break;
      case 0x0048f44a: value = (unsigned int)hex_digits(a[0], (int)a[1]); break;
      case 0x0048f4c1: value = (unsigned int)hex_text(a[0]); break;
      case 0x0048f510: value = (unsigned int)format_number((char *)a[0], a[1], (int)a[2]); break;
      case 0x0048f5e1: value = (unsigned int)fits_signed((int)a[0], (int)a[1]); break;
      case 0x00454ad8: value = (unsigned int)select_section((int)a[0]); break;
      case 0x0041f4a9: value = (unsigned int)format_register_list((char *)a[0], (int)a[1], (int)a[2], (int)a[3]); break;
      case 0x0041f21d: value = (unsigned int)save_registers((int)a[0]); break;
      case 0x0041f7ad: value = (unsigned int)restore_registers((int)a[0]); break;
      case 0x0041f55c: value = (unsigned int)begin_frame((int)a[0]); break;
      case 0x0041f9d5: value = (unsigned int)endfrm((int)a[0], (int)a[1], (int)a[2], (int)a[3]); break;
    }
    capture_end(saved, printed, sizeof(printed));
  }
  /* (pointers, stream results: not compared) */
  if ( (unsigned int)strlen(printed) == r->text_length && !memcmp(printed, r->text, r->text_length)
       && (value == r->value || r->function == 0x0048f44a || r->function == 0x0048f4c1 || r->function == 0x0048f510 || r->function == 0x00454ad8
           || r->function == 0x0041f21d || r->function == 0x0041f7ad || r->function == 0x0041f55c || r->function == 0x0041f9d5) )
    ++count->forward;
  switch ( r->function )
  {
    case 0x00494580: found = inv_hex_digit((int)value) == (int)(a[0] & 15); break;
    case 0x0048f44a:
    {
      unsigned int low = 0, mask = a[1] >= 8 ? 0xffffffffu : (1u << (4 * a[1])) - 1;
      int more = inv_hex_digits((const char *)value, (int)a[1], hex_overflow_test, &low);
      found = more >= 0 && low == (a[0] & mask) && more == (a[1] < 8 && (a[0] >> (4 * a[1])) != 0);
      break;
    }
    case 0x0048f4c1: { unsigned int got; found = inv_hex_text((const char *)value, &got) == (int)strlen((const char *)value) && got == a[0]; break; }
    case 0x0048f510: { int got; found = inv_format_number((const char *)a[0], &got) == (int)strlen((const char *)a[0]) && got == (int)a[1]; break; }
    case 0x0048f5e1:
    {
      int low, high;
      inv_fits_signed((int)a[1], &low, &high);
      found = ((int)a[0] == 0 || ((int)a[0] >= low && (int)a[0] <= high)) == (value != 0);
      break;
    }
    case 0x00454ad8: { int s = -1; found = inv_select_section(printed, before_section, &s) == 0 && s == (int)a[0]; break; }
    case 0x0041f4a9:
    {
      int m = 0, c = 0, range = 0, b;
      for ( b = (int)a[2]; b <= (int)a[3]; ++b )
        range |= 1 << b;
      found = inv_format_register_list((const char *)a[0], (int)a[2], (int)a[3], &m, &c) == (int)strlen((const char *)a[0]) && m == ((int)a[1] & range)
              && (c > 1) == (value != 0);
      break;
    }
    case 0x0041f21d: { int m = -1; found = inv_save_registers(printed, &m) == (int)strlen(printed) && m == ((int)a[0] & 0x00ff7fff); break; }
    case 0x0041f7ad:
    {
      int m = -1, fp = -1;
      found = inv_restore_registers(printed, &m, &fp) == (int)strlen(printed) && m == ((int)a[0] & 0x7fff) && fp == (a[0] ? before_taken & 0x00ff0000 : 0);
      break;
    }
    case 0x0041f55c:
    {
      InvFrame frame;
      found = inv_begin_frame(printed, &frame) == (int)strlen(printed) && frame.needs_frame_link == (a[0] != 0) && frame.frame_size == before_frame
              && frame.registers_taken == (before_taken & 0x00ff7fff);
      break;
    }
    case 0x0041f9d5:
    {
      InvFrame frame;
      found = inv_endfrm(printed, &frame) == (int)strlen(printed) && frame.needs_frame_link == (a[0] != 0) && frame.is_interrupt == (a[1] != 0)
              && frame.callee_pop_bytes == (int)a[2] && (!frame.frame_size_known || frame.frame_size == before_frame)
              && frame.registers_taken == ((a[0] || 1 ? before_taken : 0) & 0x00ff7fff);
      break;
    }
  }
  count->found += found;
  if ( !found && count->calls - count->found <= 3 )
    lib_printf("  %s #%u: args %x %x %x %x printed [%s] value %x: not found\n", count->name, r->sequence, a[0], a[1], a[2], a[3], printed, value);
}

extern int adjusted_negative_test __asm__("DAT_004bd69c");
extern char cpu_flags_test[4] __asm__("DAT_004bd3fc");
extern int symbol_999_test __asm__("DAT_004bd6b8");

static unsigned int seed = 4711;
static unsigned int next(void)
{
  seed = seed * 1103515245u + 12345u;
  return seed >> 8;
}

/* random frames through begin_frame and endfrm: sizes around their spelling bounds, masks,
   the CPU's long LINK / RTD bits, links, interrupts, callee pops */
static void random_frames(int count)
{
  static const int sizes[] = {0, -2, -8, -10, -32768, -32770, -100000, -6, -40};
  static const int pops[] = {0, 4, 8, 12, 16000};
  static char printed[4096];
  int c, ok_begin = 0, ok_end = 0;
  for ( c = 0; c < count; ++c )
  {
    int link = next() % 2, interrupt = next() % 4 == 0, pop = interrupt ? 0 : pops[next() % 5];
    InvFrame frame;
    FILE *saved;
    frame_size_test = sizes[next() % 9];
    registers_taken_test = (int)(next() & 0x00ff7ffc) & (next() % 3 ? 0x00ff7ffc : 0);
    adjusted_negative_test = next() % 4 == 0;
    cpu_flags_test[3] = next() % 2 ? 0x10 : 0, cpu_flags_test[1] = next() % 2 ? 0x20 : 0;
    symbol_999_test = next() % 5 == 0;
    {
      int size = frame_size_test, taken = registers_taken_test, adjusted = adjusted_negative_test, wide = cpu_flags_test[3] & 0x10;
      int low, high;
      inv_fits_signed(16, &low, &high);
      if ( link && !wide && (size < low || size > high) )
        ;   /* (the MOVE.L pair form) */
      saved = capture_begin();
      begin_frame(link);
      capture_end(saved, printed, sizeof(printed));
      ok_begin += inv_begin_frame(printed, &frame) == (int)strlen(printed) && frame.needs_frame_link == link && frame.frame_size == size
                  && frame.registers_taken == taken && frame.adjusted_negative == (!link && adjusted) && frame.symbol_999 == (symbol_999_test != 0);
      saved = capture_begin();
      endfrm(link, interrupt, pop, 0);
      capture_end(saved, printed, sizeof(printed));
      ok_end += inv_endfrm(printed, &frame) == (int)strlen(printed) && frame.needs_frame_link == link && frame.is_interrupt == interrupt
                && frame.callee_pop_bytes == pop && (!frame.frame_size_known || frame.frame_size == size) && frame.registers_taken == taken;
    }
  }
  lib_printf("random frames: %d, begin_frame given back %d, endfrm given back %d\n", count, ok_begin, ok_end);
}

int test_main(int argc, const char **argv, const char **envp) __asm__("FUN_00418282");
int test_main(int argc, const char **argv, const char **envp)
{
  int p, q;
  (void)envp;
  compiler_init(argv[1]);
  if ( argc > 2 && argv[2][0] == 'S' )
  {
    /* texts the functions never print: each spelling rule refuses them */
    static const char *not_numbers[] = {"0x5", "0x05", "10", "-0", "0x0A", "0xa", "0x100000000"};
    static const char *not_begin[] = {"\tLEA\t-8(A7),A7\n", "\tSUBQ.L\t#9,A7\n", "\tSUB.L\t#16,A7\n", "\tLINK.L\tA6,#-8\n"};
    static const char *not_end[] = {"\tADDQ.L\t#9,A7\n\n\tRTS\n", "\tLEA\t8(A7),A7\n\n\tRTS\n", "\tADD.L\t#16,A7\n\n\tRTS\n"};
    int k, refused = 0, total = 0, v;
    unsigned int u;
    InvFrame frame;
    for ( k = 0; k < (int)(sizeof(not_numbers) / sizeof(not_numbers[0])); ++k, ++total )
      refused += inv_format_number(not_numbers[k], &v) != (int)strlen(not_numbers[k]);
    refused += inv_hex_text("05", &u) < 0, ++total;
    for ( k = 0; k < (int)(sizeof(not_begin) / sizeof(not_begin[0])); ++k, ++total )
      refused += inv_begin_frame(not_begin[k], &frame) != (int)strlen(not_begin[k]);
    for ( k = 0; k < (int)(sizeof(not_end) / sizeof(not_end[0])); ++k, ++total )
      refused += inv_endfrm(not_end[k], &frame) != (int)strlen(not_end[k]);
    lib_printf("spelling rules: %d texts never printed, %d refused\n", total, refused);
    random_frames(20000);
    return 0;
  }
  for ( p = 2; p < argc; ++p )
  {
    unsigned int length;
    const unsigned char *data = records_map(argv[p], &length), *at, *next;
    Record r;
    if ( !data )
      continue;
    for ( at = data + 8; record_read(at, data + length, &r, &next); at = next )
      replay_record(&r);
  }
  for ( q = 0; q < COUNTS; ++q )
    lib_printf("replay %-22s %8d calls: forward the same %8d, original found %8d\n", counts[q].name, counts[q].calls, counts[q].forward, counts[q].found);
  return 0;
}
