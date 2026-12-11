/* inv_parse_declaration_initializer_generate and inv_parse_operator_c_initializer on the real functions of a
   compilation (the generating direction, Phase 12 task 12), in two runs.

   The truth: parse_declaration_initializer 004370d9 itself.  For an auto object initialized from a constant (its lines
   141-217) it leaves initializer_symbol (DAT_004bd630) the anonymous constant, whose +0xc is its label's number; the
   declared symbol is its first argument.  genblk 004479d4's text of each function (a scratch file) holds the
   constant's data (its label, gensym 004057f5's text of the number, in the const section, DC.B / DC.W / DC.L lines: strings, numbers, "[n]v" runs) and the
   block copy (from "MOVE.L #_<label>,A1" to its last move or its DBF and the tail).
   Gen run (test_real_initializer OPTIONS INPUT GEN.i): the copy's lines with the label as a constant address (SDS debug records
   has no symbol for it), split as the core splits them (inv_split_calls_emissions: one emission), generated
   (inv_codexp_generate) and read by inv_parse_declaration_initializer_generate with the object's frame home: it must
   give the declared symbol and the address; inv_parse_operator_c_initializer prints the constant's bytes for the
   object's type, and GEN.i gets a function declaring an object of that type with the printed initializer, the bytes
   expected in a comment line.  Check run (test_real_initializer OPTIONS GEN.i check): each such function's constant
   must hold the expected bytes.  A wrong reading or a different constant exits 1; a type the printer refuses (a
   structure) is counted.
   Usage: test_real_initializer OPTIONS INPUT GEN.i | test_real_initializer OPTIONS GEN.i check */
#include "ccm1q_raw.h"
#include "inverse.h"
extern int __cdecl genblk_real(void *first_block) __asm__("FUN_004479d4_real");
extern int __cdecl parse_declaration_initializer_real(int declared_symbol, int scope_kind, int initializer_flags) __asm__("FUN_004370d9_real");
extern int initializer_symbol_test __asm__("DAT_004bd630");
extern char *__cdecl gensym_initializer(unsigned int label_number) __asm__("FUN_004057f5");
extern int named_sds_main(int argc, const char **argv, const char **envp) __asm__("named_sds_main");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern FILE *__cdecl lib_fopen(const char *name, const char *mode) __asm__("FUN_00497720");
extern int __cdecl lib_fclose(FILE *stream) __asm__("FUN_00498b60");
extern char *__cdecl lib_fgets(char *buffer, int size, FILE *stream) __asm__("_fgets");
extern int __cdecl lib_fputs(const char *text, FILE *stream) __asm__("_fputs");
int write(int fd, const void *buffer, unsigned int size);
int on_exit(void (*function)(int, void *), void *argument);
void _exit(int code);

#define INIT_PAIRS 64
#define INIT_LINES 8000
#define INIT_BYTES 4096
static int checking, objects, read_back, unnamed, printed, refused, matched, wrong, temporaries;
static int pair_symbol[INIT_PAIRS], pair_label[INIT_PAIRS], pairs;
static FILE *gen;
static const char *gen_path, *input_path;   /* (opened at the first function: the compiler's files after its start) */
static char expect[256][2 * INIT_BYTES + 1];
static int expects, expect_at;

static void say(const char *text)
{
  write(2, text, strlen(text));
}

/* parse_declaration_initializer: an auto object's anonymous constant (initializer_symbol left on it).  O(1) besides
   the call */
int __cdecl parse_declaration_initializer_wrapper(int declared_symbol, int scope_kind, int initializer_flags) __asm__("FUN_004370d9");
int __cdecl parse_declaration_initializer_wrapper(int declared_symbol, int scope_kind, int initializer_flags)
{
  int r = parse_declaration_initializer_real(declared_symbol, scope_kind, initializer_flags);
  if ( initializer_symbol_test && initializer_symbol_test != declared_symbol && pairs < INIT_PAIRS )
    pair_symbol[pairs] = declared_symbol, pair_label[pairs++] = *(const int *)(initializer_symbol_test + 12);
  return r;
}

static char raw[INIT_LINES][INV_LINE];
static unsigned char data[INIT_BYTES];

/* a const section label's bytes in the captured text: its DC.B / DC.W / DC.L lines up to the next label or section
   (strings with C escapes, numbers, "[n]v" runs).  The count, -1 none.  O(lines) */
static int label_bytes(int count, int label, unsigned char *out)
{
  char name[32];
  int k, n = 0, in = 0, section = 0;
  snprintf(name, sizeof(name), "_%s", gensym_initializer((unsigned int)label));   /* (the label's text: gensym's) */
  for ( k = 0; k < count; ++k )
  {
    const char *l = raw[k], *p;
    int size;
    if ( strstr(l, "\tSECTION\t") )
    {
      section = strstr(l, "\tSECTION\tconst") != 0, in = 0;
      continue;
    }
    if ( l[0] == '_' )
    {
      unsigned int length = strcspn(l, "\t");
      if ( in )
        break;
      in = section && length == strlen(name) && !strncmp(l, name, length);
      l += length;
    }
    if ( !in || strncmp(l, "\tDC.", 4) )
      continue;
    size = l[4] == 'B' ? 1 : l[4] == 'W' ? 2 : 4;
    for ( p = l + 6; *p && n < INIT_BYTES - 4; )
    {
      if ( *p == '"' )
      {
        for ( ++p; *p && *p != '"' && n < INIT_BYTES; ++p )
        {
          if ( *p != '\\' )
            out[n++] = (unsigned char)*p;
          else if ( p[1] >= '0' && p[1] <= '7' )
          {
            char *end;
            out[n++] = (unsigned char)strtol(p + 1, &end, 8), p = end - 1;
          }
          else
            ++p, out[n++] = (unsigned char)(*p == 't' ? '\t' : *p == 'n' ? '\n' : *p);
        }
        p += *p == '"';
      }
      else
      {
        long repeat = 1;
        unsigned long value;
        char *end;
        if ( *p == '[' )
          repeat = strtol(p + 1, &end, 0), p = end + 1;
        value = strtoul(p, &end, 0);   /* (a negative number's words its two's complement) */
        if ( end == p )
          break;
        for ( ; repeat > 0 && n + size <= INIT_BYTES; --repeat )
        {
          int b;
          for ( b = size - 1; b >= 0; --b )
            out[n++] = (unsigned char)(value >> 8 * b);
        }
        p = end;
      }
      p += *p == ',';
    }
  }
  return in || n ? n : -1;
}

/* the copy of the constant (label) as SDS debug records's lines: from its source load to its last move or its DBF and a tail,
   the label as a constant address, a loop label its own line.  The count, -1 none.  O(lines) */
static int temporary_register = -1;   /* (the copy's destination copied from opt_freq's temporary of the object's address) */
static int copy_lines(int count, int label, unsigned int address, char (*out)[INV_LINE], int *offset)
{
  char load[48];
  int k, n = 0, r, j;
  temporary_register = -1;
  snprintf(load, sizeof(load), "\tMOVE.L\t#_%s,", gensym_initializer((unsigned int)label));
  for ( k = 0; k < count && strncmp(raw[k] + strcspn(raw[k], "\t"), load, strlen(load)); ++k )
    ;
  if ( k >= count )
    return -1;
  if ( strchr(raw[k], '&') )
    return 0;   /* (registers genblk leaves unnamed: shift_register names them at the output) */
  snprintf(out[n++], INV_LINE, "\tMOVE.L\t#0x%X,A1\n", address);
  for ( ++k; k < count && n < 30; ++k )
  {
    const char *l = raw[k];
    unsigned int length = strcspn(l, "\t");
    if ( l[0] == 1 || l[0] == '.' || !l[0] )
      continue;
    if ( length )
      snprintf(out[n++], INV_LINE, "%.*s\n", (int)length, l), l += length;
    if ( !l[0] || l[strspn(l, "\t")] == ';' )
      continue;
    snprintf(out[n++], INV_LINE, "%s\n", l);
    if ( sscanf(l, "\tLEA\t%%-_998-%i(A7),A0", offset) == 1 )
      continue;
    if ( sscanf(l, "\tMOVE.L\tA%d,A0", &r) == 1 && r >= 2 && r <= 6 )
    {
      /* (the object's address in opt_freq's temporary: its frame address loaded before, LEA %-_998-n(A7),An) */
      char lea[32];
      snprintf(lea, sizeof(lea), "(A7),A%d", r);
      for ( j = k - 1; j >= 0 && !(strstr(raw[j], "\tLEA\t%-_998-") && strstr(raw[j], lea)); --j )
        ;
      if ( j >= 0 && sscanf(strstr(raw[j], "\tLEA\t"), "\tLEA\t%%-_998-%i(A7)", offset) == 1 )
        temporary_register = 8 + r;
      continue;
    }
    if ( !strncmp(l, "\tDBF\t", 5) || (strstr(l, "(A1),(A0)") && !strstr(l, "+")) )
    {
      if ( !strncmp(l, "\tDBF\t", 5) && k + 1 < count && strstr(raw[k + 1], "(A1),(A0)") )
        snprintf(out[n++], INV_LINE, "%s\n", raw[k + 1] + strcspn(raw[k + 1], "\t"));
      return n;
    }
  }
  return -1;
}

static char lines[32][INV_LINE], code[INIT_LINES][INV_LINE];
static InvGenTree trees[16];

/* the function's initialized objects: the gen run's reading, printing and GEN.i function, the check run's bytes (GEN.i
   opened, or the expected bytes read, at the first function).  O(lines x objects + the copies' generation) */
static void check(int count)
{
  int p, n, k, q, c = 0;
  char row[2 * INIT_BYTES + 512], text[INIT_BYTES * 6], type[512];
  if ( gen_path && (gen = lib_fopen(gen_path, "w")) )
    lib_fputs("extern void use(void *);\n", gen);
  if ( input_path )
  {
    static char line[2 * INIT_BYTES + 64];
    FILE *in = lib_fopen(input_path, "r");
    while ( in && expects < 256 && lib_fgets(line, sizeof(line), in) )
      if ( !strncmp(line, "/*X ", 4) )
        snprintf(expect[expects++], sizeof(expect[0]), "%.*s", (int)strcspn(line + 4, " "), line + 4);
    if ( in )
      lib_fclose(in);
  }
  gen_path = input_path = 0;
  for ( k = 0; k < count && c < INIT_LINES; ++k )
    if ( raw[k][strcspn(raw[k], "\t")] == '\t' )
      snprintf(code[c++], INV_LINE, "%s\n", raw[k] + strcspn(raw[k], "\t"));
  inv_split_calls_shifted = inv_split_calls_shifted_registers(code, c, 0);   /* (as the core: the function's lines) */
  for ( p = 0; p < pairs; ++p )
  {
    const InvType *t = (const InvType *)(pair_symbol[p] + 24);
    int size = inv_backend_type_size_bytes_quiet(t), got = label_bytes(count, pair_label[p], data), offset = 0;
    ++objects;
    if ( got != size )
    {
      ++wrong, snprintf(row, sizeof(row), "object %d: constant _%d has %d bytes, the object %d\n", objects, pair_label[p], got, size), say(row);
      continue;
    }
    if ( checking )
    {
      for ( k = 0; k < size; ++k )
        snprintf(text + 2 * k, 3, "%02x", data[k]);
      if ( expect_at < expects && !strcmp(expect[expect_at++], text) )
        ++matched;
      else
        ++wrong, snprintf(row, sizeof(row), "object %d: the printed initializer gives %s\n", objects, text), say(row);
      continue;
    }
    {
      /* the reading: the copy's one emission generated, the link on its trees */
      InvHomes h;
      InvGenState state;
      int ends[32], roles[32], e, g, total, entry = 0, found = 0;
      unsigned int address = 0x10000u + (unsigned int)pair_label[p], at = 0;
      n = copy_lines(count, pair_label[p], address, lines, &offset);
      e = n > 0 ? inv_split_calls_emissions(lines, n, 0, 0, ends, roles, 32) : 0;
      if ( !n )
        ++unnamed;   /* (not read here: the core reads the named lines, e.g. the recorded example) */
      else if ( n < 0 || e < 1 || ends[0] != n )
      {
        ++wrong, snprintf(row, sizeof(row), "object %d: the copy of _%d is not one emission (%d lines, %d emissions)\n", objects, pair_label[p], n, e), say(row);
        continue;
      }
      else
      {
        for ( k = 0; k < n; ++k )
          lines[k][strcspn(lines[k], "\n")] = 0, inv_lines_register_placeholders(lines[k]);
        inv_repl_auto_homes_clear(&h);
        inv_repl_auto_homes_note(&h, 2, offset, pair_symbol[p]);
        if ( temporary_register >= 0 )
        {
          /* (the core's TEMP row of the frame address: the variable) */
          h.temp_value[temporary_register].count = 0;
          h.temp_value[temporary_register].root = inv_inst_tree_add(&h.temp_value[temporary_register], OP_VARIABLE, 0, pair_symbol[p], -1, -1);
          h.temp[temporary_register] = 1, ++temporaries;
        }
        memset(&state, 0, sizeof(state)), state.wanted = -1;
        g = inv_codexp_generate(lines, n, -1, &state, trees, 16, &total);
        for ( q = 0; q < g && !found; ++q )
          found = inv_parse_declaration_initializer_generate(&trees[q], &h, &entry, &at) && entry == pair_symbol[p] && at == address;
        read_back += found, wrong += !found;
        if ( !found )
        {
          snprintf(row, sizeof(row), "object %d: the copy of _%d not read as its initializer (%d trees)\n", objects, pair_label[p], g), say(row);
          continue;
        }
      }
    }
    if ( inv_parse_operator_c_initializer(t, data, size, text, sizeof(text)) < 0 || inv_parse_operator_c_type(t, "v", type, sizeof(type)) <= 0 )
    {
      ++refused;
      continue;
    }
    ++printed;
    {
      int at2 = snprintf(row, sizeof(row), "/*X ");
      for ( k = 0; k < size; ++k )
        at2 += snprintf(row + at2, sizeof(row) - (unsigned int)at2, "%02x", data[k]);
      snprintf(row + at2, sizeof(row) - (unsigned int)at2, " */\nvoid init_%d(void) { %s = %s; use(v); }\n", objects, type, text);
      if ( gen )
        lib_fputs(row, gen);
    }
  }
  pairs = 0;
}

/* genblk: the function's code into the scratch file, read back and checked.  O(the function's code) */
int __cdecl genblk_wrapper(void *first_block) __asm__("FUN_004479d4");
int __cdecl genblk_wrapper(void *first_block)
{
  const char *path = inv_inst_scratch_path("initializer.s");
  FILE *saved = asm_output, *in;
  int r, n = 0;
  asm_output = lib_fopen(path, "w");
  r = genblk_real(first_block);
  lib_fclose(asm_output);
  asm_output = saved;
  in = lib_fopen(path, "r");
  while ( in && n < INIT_LINES && lib_fgets(raw[n], INV_LINE, in) )
    raw[n][strcspn(raw[n], "\n")] = 0, ++n;
  if ( in )
    lib_fclose(in);
  check(n);
  return r;
}

/* the counts at the compiler's exit.  O(1) */
static void report(int status, void *argument)
{
  char text[300];
  (void)status, (void)argument;
  if ( gen )
    lib_fclose(gen);
  if ( checking )
    snprintf(text, sizeof(text), "initializer check: %d objects, %d constants as expected (of %d), %d wrong\n", objects, matched, expects, wrong);
  else
    snprintf(text, sizeof(text), "initializer: %d objects, %d read as initializers (%d through a temporary), %d with registers unnamed, %d printed, %d refused, %d wrong\n", objects,
             read_back, temporaries, unnamed, printed, refused, wrong);
  say(text);
  if ( wrong || (checking && matched != expects) )
    _exit(1);
}

/* the compiler on OPTIONS INPUT with the wrappers in place (GEN.i to write, or the input's expected bytes to read).
   O(the compilation) */
int test_main(int argc, const char **argv, const char **envp) __asm__("FUN_00418282");
int test_main(int argc, const char **argv, const char **envp)
{
  const char *compile[3];
  checking = argc > 3 && !strcmp(argv[3], "check");
  if ( checking )
    input_path = argv[2];
  else if ( argc > 3 )
    gen_path = argv[3];
  on_exit(report, 0);
  compile[0] = "cc68000";
  compile[1] = argv[1];
  compile[2] = argv[2];
  return named_sds_main(3, compile, envp);
}
