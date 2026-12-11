/* Round trips of the peep layer's functions, each against the linked function itself.

   peep_subst_registers (00466fd7): random lines of literal text, register names and
   placeholders "&X&" under random register shift maps (the identity, or saved registers
   sent to scratch ones); the inverse's places must hold every placeholder with its index,
   choosing those gives the line back, and any choice substitutes to the same line.
   is_statement_label, peep_put_label_field, peep_put_stage, put_label, peep_flush_pending_
   label/_text: random inputs printed (captured from asm_output) and given back.
   peep_abort_window, peep_emit_rewrite_prefix: random windows (state, lines, stages,
   dangling flag); the original among the inverse's preimages, sampled preimages printed
   again give the same text and value.
   Usage: inverse_test.py test_layer_peep.c Z:options [count]. */
#include "ccm1q_raw.h"
#include "compiler_init.h"
#include "inverse.h"
int write(int fd, const void *buffer, unsigned int size);
extern char *__cdecl peep_subst_registers(char *line) __asm__("FUN_00466fd7");
extern const char *register_names_test[] __asm__("PTR_DAT_004abf78");
extern int register_shift_map_test[24] __asm__("DAT_004bd400");
extern unsigned char register_count_test __asm__("DAT_004ac10c");
extern int lib_printf(const char *format, ...) __asm__("FID_conflict:_wprintf");
extern int lib_sprintf(char *buffer, const char *format, ...) __asm__("_sprintf");

static unsigned int seed = 31337;
static unsigned int next(void)
{
  seed = seed * 1103515245u + 12345u;
  return seed >> 8;
}

#define length_of(t) ((int)strlen(t))
#define same(a, b) (!strcmp((a), (b)))
#define copy_text(to, from) strcpy((to), (from))

static void test_subst_registers(int count)
{
  /* (no lone '&': its branch moves the output by `Destination - Source` and corrupts the
     line; the compiler writes '&' only in placeholders) */
  static const char *literals[] = {"\tMOVE.L\t", "#5,", "(", ")", "+", ",", "_L12", "\tADDQ.W\t#1,", "-(", ")+", "%-_998-0x14"};
  char original[512], expected[512], forward[1024], back[512], again[1024];
  int placeholder_at[64], placeholder_index[64], places;
  int at[128], length[128], chosen[128], sites, k, n, ok_model = 0, ok_back = 0, ok_any = 0, shown = 0;
  unsigned int indices[128];
  for ( n = 0; n < count; ++n )
  {
    int o = 0, e = 0, t, tokens = 1 + next() % 10, r;
    /* the shift map: the identity, sometimes a saved register sent to a scratch one */
    for ( r = 0; r < 24; ++r )
      register_shift_map_test[r] = r;
    if ( next() % 2 )
      register_shift_map_test[2 + next() % 6] = next() % 2;           /* D2-D7 -> D0/D1 */
    if ( next() % 2 )
      register_shift_map_test[10 + next() % 5] = 8 + next() % 2;      /* A2-A6 -> A0/A1 */
    places = 0;
    for ( t = 0; t < tokens; ++t )
    {
      const char *piece;
      int kind = next() % 3, q;
      if ( kind == 0 )
        piece = literals[next() % (sizeof(literals) / sizeof(literals[0]))];
      else if ( kind == 1 )
        piece = register_names_test[next() % 16];                     /* a register written so */
      else
      {
        int x = next() % 16;
        placeholder_at[places] = e, placeholder_index[places] = x, ++places;
        original[o++] = '&', original[o++] = (char)('A' + x), original[o++] = '&';
        for ( piece = register_names_test[register_shift_map_test[x]], q = 0; piece[q]; ++q )
          expected[e++] = piece[q];
        continue;
      }
      for ( q = 0; piece[q]; ++q )
        original[o++] = piece[q], expected[e++] = piece[q];
    }
    original[o] = 0, expected[e] = 0;
    for ( k = 0; k <= o; ++k )
      forward[k] = original[k];
    peep_subst_registers(forward);
    if ( same(forward, expected) )
      ++ok_model;
    sites = inv_peep_subst_registers_sites(forward, at, length, indices, 128);
    {
      /* the original's placeholders among the places, then given back */
      int p, found = 1, s;
      for ( s = 0; s < sites; ++s )
        chosen[s] = -1;
      for ( p = 0; p < places && found; ++p )
      {
        for ( s = 0; s < sites && at[s] != placeholder_at[p]; ++s )
          ;
        found = s < sites && ((indices[s] >> placeholder_index[p]) & 1);
        if ( found )
          chosen[s] = placeholder_index[p];
      }
      inv_peep_subst_registers_apply(forward, at, length, chosen, sites, back);
      if ( found && same(back, original) )
        ++ok_back;
      else if ( shown++ < 8 )
        lib_printf("subst: \"%s\" -> \"%s\", given back \"%s\"\n", original, forward, back);
    }
    {
      /* any choice substitutes to the same line */
      int s, b;
      for ( s = 0; s < sites; ++s )
      {
        chosen[s] = -1;
        if ( next() % 2 )
          for ( b = 0; b < 32; ++b )
            if ( (indices[s] >> b) & 1 && (chosen[s] < 0 || next() % 2) )
              chosen[s] = b;
      }
      inv_peep_subst_registers_apply(forward, at, length, chosen, sites, back);
      for ( k = 0; back[k]; ++k )
        again[k] = back[k];
      again[k] = 0;
      peep_subst_registers(again);
      if ( same(again, forward) )
        ++ok_any;
    }
  }

  lib_printf("peep_subst_registers round trip: %d lines, model %d, given back %d, any choice the same %d\n", count, ok_model, ok_back, ok_any);
}

extern int __cdecl is_statement_label(const char *text, int n) __asm__("FUN_00467187");
extern int __cdecl peep_put_stage(char *stage, int a2, int a3) __asm__("FUN_004825fe");
extern int __cdecl peep_put_label_field(const char *line) __asm__("FUN_004833eb");
extern char label_dangling __asm__("DAT_004bc462");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern FILE *__cdecl lib_fopen(const char *name, const char *mode) __asm__("FUN_00497720");
extern int __cdecl lib_fclose(FILE *stream) __asm__("FUN_00498b60");
extern int __cdecl lib_fread_test(void *buffer, unsigned int size, unsigned int count, FILE *stream) __asm__("_fread");

/* what a call printed into asm_output: one capture file kept open, rewound before each
   call and read back with pread (the runtime's FILE maps to a glibc FILE on its _file) */
extern int __cdecl lib_fseek(FILE *stream, long offset, int whence) __asm__("_fseek");
extern long __cdecl lib_ftell(FILE *stream) __asm__("_ftell");
extern int __cdecl lib_fflush(FILE *stream) __asm__("_fflush");
int pread(int fd, void *buffer, unsigned int count, long offset);
static FILE *capture;
static FILE *capture_begin(void)
{
  FILE *saved = asm_output;
  if ( !capture )
    capture = lib_fopen(inv_inst_scratch_path("layer.s"), "w+b");   /* (binary: the runtime writes a text file's newlines as CR LF) */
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

static void test_statement_label(int count)
{
  char text[64];
  int n, ok_gen = 0, ok_read = 0, ok_predicate = 0;
  for ( n = 0; n < count; ++n )
  {
    unsigned int number = next() % 5000;
    int digit = next() % 2 ? 8 : 9, d = -1, len, k;
    len = inv_is_statement_label(digit, number, text);
    ok_gen += is_statement_label(text, len) == 1;
    ok_read += inv_statement_label_number(text, len, &d) == (int)number && d == digit;
    /* a random text: the predicate accepts it exactly when it reads back */
    len = 1 + next() % 6;
    for ( k = 0; k < len; ++k )
      text[k] = "_89017ax"[next() % 8];
    text[len] = 0;
    ok_predicate += (is_statement_label(text, len) == 1) == (inv_statement_label_number(text, len, &d) >= 0);
  }
  lib_printf("is_statement_label round trip: %d numbers, accepted %d, read back %d; %d random texts, predicate = readable %d\n", count, ok_gen,
             ok_read, count, ok_predicate);
}

static void test_label_field(int count)
{
  static const char *fields[] = {"", "_81", "_8123", "_44", "_test_main", "L1"};
  char line[128], printed[256], field[128];
  int n, ok = 0;
  for ( n = 0; n < count; ++n )
  {
    const char *f = fields[next() % 6];
    int dangling = next() % 2, k = 0, q;
    FILE *saved;
    for ( q = 0; f[q]; ++q )
      line[k++] = f[q];
    line[k++] = '\t';
    for ( q = 0; q < (int)(next() % 4); ++q )
      line[k++] = "MOVE.L"[q];
    line[k] = 0;
    label_dangling = (char)dangling;
    saved = capture_begin();
    peep_put_label_field(line);
    capture_end(saved, printed, sizeof(printed));
    if ( inv_peep_put_label_field(printed, dangling, field) >= 0 )
    {
      for ( q = 0; f[q] && f[q] == field[q]; ++q )
        ;
      ok += !f[q] && !field[q];
    }
    else if ( n < 6 )
      lib_printf("label field: dangling %d, line \"%s\", printed \"%s\"\n", dangling, line, printed);
  }
  lib_printf("peep_put_label_field round trip: %d lines, field given back %d\n", count, ok);
}

static void test_put_stage(int count)
{
  static const char *comments[] = {"", "; a\n", "; a\n; b\n", "; partial", "* x <- D3\n", "; a\n; tail"};
  static const char *labels[] = {"", "_81", "_8123", "_44"};
  static char buffer[1 + 1024];
  static InvPeepStage original, member;
  char printed[2048], reprinted[2048];
  int n, ok_found = 0, ok_sound = 0, ok_rank = 0, total = 0;
  for ( n = 0; n < count; ++n )
  {
    char *stage = buffer + 1;   /* (stage[-1] 0: the empty comments' byte before) */
    int a2 = next() % 2, a3 = next() % 2, k, m, length, sound = 1, rank = 1;
    InvPeepStageSet set;
    FILE *saved;
    buffer[0] = 0;
    copy_text(original.comments, comments[next() % 6]), copy_text(original.label, labels[next() % 4]);
    copy_text(stage, original.comments), copy_text(stage + 512, original.label);
    saved = capture_begin();
    peep_put_stage(stage, a2, a3);
    capture_end(saved, printed, sizeof(printed));
    length = length_of(printed);
    m = inv_peep_put_stage(printed, length, a2, a3, &set);
    total += m;
    if ( inv_peep_stage_find(printed, length, a2, a3, &set, &original) >= 0 )
      ++ok_found;
    else if ( n < 400 && ok_found - n > -4 )
      lib_printf("stage: comments \"%s\" label \"%s\" a2 %d a3 %d printed \"%s\": after %d first %d..%d\n", original.comments, original.label, a2, a3, printed,
                 set.after_comments, set.first_low, set.first_high);
    /* every member (the set is O(n)) prints the text, and its rank is its own */
    for ( k = 0; k < m; ++k )
    {
      inv_peep_stage_member(printed, length, a2, a3, &set, k, &member);
      rank &= inv_peep_stage_find(printed, length, a2, a3, &set, &member) == k;
      copy_text(stage, member.comments), copy_text(stage + 512, member.label);
      saved = capture_begin();
      peep_put_stage(stage, a2, a3);
      capture_end(saved, reprinted, sizeof(reprinted));
      sound &= same(printed, reprinted);
    }
    ok_sound += sound, ok_rank += rank;
  }
  lib_printf("peep_put_stage round trip: %d stages, the original among the preimages %d, every preimage prints the same %d, ranks %d (%d preimages)\n",
             count, ok_found, ok_sound, ok_rank, total);
}

extern int __cdecl put_label(const char *name) __asm__("FUN_00454b94");
extern int peep_flush_pending_label(void) __asm__("FUN_00466f53");
extern int peep_flush_pending_text(void) __asm__("FUN_00466f95");
extern char pending_label_test[256] __asm__("DAT_004b89a8");
extern char pending_text_test[256] __asm__("DAT_004b88a8");

static void random_text(char *out, int max, const char *alphabet)
{
  int n = next() % max, k, a = length_of(alphabet);
  for ( k = 0; k < n; ++k )
    out[k] = alphabet[next() % a];
  out[n] = 0;
}

static void test_put_label(int count)
{
  char name[64], printed[128], back[128];
  int n, ok = 0;
  for ( n = 0; n < count; ++n )
  {
    FILE *saved;
    random_text(name, 20, "_81Ltest_fn\t;.");
    saved = capture_begin();
    put_label(name);
    capture_end(saved, printed, sizeof(printed));
    ok += inv_put_label(printed, back) >= 0 && same(back, name);
  }
  lib_printf("put_label round trip: %d names, given back %d\n", count, ok);
}

static void test_flush_pending(int count)
{
  char kept[64], printed[128], back[128];
  int n, which, ok[2] = {0, 0}, cleared[2] = {0, 0};
  for ( which = 0; which < 2; ++which )
    for ( n = 0; n < count; ++n )
    {
      char *buffer = which ? pending_text_test : pending_label_test;
      FILE *saved;
      int q;
      random_text(kept, 40, "_81\n\t;MOVE.L");
      for ( q = 0; (buffer[q] = kept[q]); ++q )
        ;
      saved = capture_begin();
      which ? peep_flush_pending_text() : peep_flush_pending_label();
      capture_end(saved, printed, sizeof(printed));
      cleared[which] += buffer[0] == 0;
      ok[which] += (which ? inv_peep_flush_pending_text(printed, back) : inv_peep_flush_pending_label(printed, back)) >= 0 && same(back, kept);
    }
  lib_printf("peep_flush_pending_label round trip: %d texts, given back %d, emptied %d\n", count, ok[0], cleared[0]);
  lib_printf("peep_flush_pending_text round trip: %d texts, given back %d, emptied %d\n", count, ok[1], cleared[1]);
}

/* the window peepins holds (peep_abort_window, peep_emit_rewrite_prefix) */
extern int __cdecl peep_abort_window(int newline_after_last) __asm__("FUN_0048212e");
extern int peep_emit_rewrite_prefix(void) __asm__("FUN_00483194");
extern int window_state_test __asm__("DAT_004b9e98");
extern char window_line_0[256] __asm__("DAT_004bb060");
extern char window_line_1[256] __asm__("DAT_004bb160");
extern char window_line_2[256] __asm__("DAT_004b9d98");
extern char window_line_3[256] __asm__("DAT_004b9ea0");
extern char window_stage_1[536] __asm__("DAT_004b9fa0");
extern char window_stage_2[536] __asm__("DAT_004ba1b8");
extern char window_stage_3[536] __asm__("DAT_004ba3d0");
extern char window_stage_4[536] __asm__("DAT_004ba5e8");
extern char window_stage_5[536] __asm__("DAT_004ba800");
extern char window_stage_6[536] __asm__("DAT_004baa18");
extern char window_stage_7[536] __asm__("DAT_004bac30");
extern char window_stage_8[536] __asm__("DAT_004bae48");
extern char window_stage_10[536] __asm__("DAT_004bb260");
extern char window_stage_11[536] __asm__("DAT_004bb478");
extern char window_stage_20[536] __asm__("DAT_004bb690");

/* per state (by the two switches): the line, the stages, how many each call prints */
static const struct
{
  int state;
  char *line;
  char *stages[3];
  int abort_stages, prefix_stages, prefix_field;
} window_states[] = {
  {1, window_line_0, {window_stage_1, 0, 0}, 1, 0, 0},
  {2, window_line_0, {window_stage_1, window_stage_2, 0}, 2, 0, 0},
  {3, window_line_0, {window_stage_1, window_stage_2, window_stage_3}, 3, 3, 0},
  {4, window_line_1, {window_stage_4, 0, 0}, 1, 0, 0},
  {5, window_line_1, {window_stage_4, window_stage_5, 0}, 2, 2, 1},
  {6, window_line_0, {window_stage_1, window_stage_2, window_stage_6}, 3, 3, 0},
  {7, window_line_1, {window_stage_4, window_stage_7, 0}, 2, 0, 0},
  {8, window_line_1, {window_stage_4, window_stage_7, window_stage_8}, 3, 3, 1},
  {10, window_line_2, {window_stage_10, 0, 0}, 1, 0, 0},
  {11, window_line_2, {window_stage_10, window_stage_11, 0}, 2, 1, 0},
  {20, window_line_3, {window_stage_20, 0, 0}, 1, 1, 0},
};
#define WINDOW_STATES ((int)(sizeof(window_states) / sizeof(window_states[0])))
static char *all_lines[] = {window_line_0, window_line_1, window_line_2, window_line_3};
static char *all_stages[] = {window_stage_1, window_stage_2, window_stage_3, window_stage_4, window_stage_5, window_stage_6,
                             window_stage_7, window_stage_8, window_stage_10, window_stage_11, window_stage_20};

static int window_row(int state)
{
  int r;
  for ( r = 0; r < WINDOW_STATES; ++r )
    if ( window_states[r].state == state )
      return r;
  return -1;
}


/* prints a window with the call under test (prefix: peep_emit_rewrite_prefix, else
   peep_abort_window(a1)); its value */
static int reprint_window(int prefix, int a1, int dangling, const InvPeepWindow *w, char *out, int max)
{
  int r = window_row(w->state), k, value;
  FILE *saved;
  if ( r >= 0 )
  {
    copy_text(window_states[r].line, w->line);
    if ( prefix && window_states[r].prefix_field )
    {
      int q = length_of(w->line);
      window_states[r].line[q] = '\t', window_states[r].line[q + 1] = 'X', window_states[r].line[q + 2] = 0;
    }
    for ( k = 0; k < 3 && window_states[r].stages[k]; ++k )
      copy_text(window_states[r].stages[k], w->stage[k].comments), copy_text(window_states[r].stages[k] + 512, w->stage[k].label);
  }
  window_state_test = w->state < 0 ? 9 : w->state;
  label_dangling = (char)dangling;
  saved = capture_begin();
  value = prefix ? peep_emit_rewrite_prefix() : peep_abort_window(a1);
  capture_end(saved, out, max);
  return value;
}

static int same_window(const InvPeepWindow *a, const InvPeepWindow *b, int stages)
{
  int k;
  if ( a->state != b->state || !same(a->line, b->line) )
    return 0;
  for ( k = 0; k < stages; ++k )
    if ( !same(a->stage[k].comments, b->stage[k].comments) || !same(a->stage[k].label, b->stage[k].label) )
      return 0;
  return 1;
}

extern char window_texts_test[160] __asm__("DAT_004b4760");   /* 004b4760 .. 004b47ff: the ten texts */
static InvWindowParse window_parse;
static InvWindowMember window_member;

/* random window buffers: lines, stages' comments and labels */
static void random_window_buffers(void)
{
  static const char *lines[] = {"\tMOVE.W\tD3,D2\n", "_81\tMOVE.W\tD3,(A0)\n", "\tSUBQ.W\t#1,D3\n", "_8123\tMOVE.L\tD2,D3\n", "L1\t"};
  static const char *comments[] = {"", "; a\n", "; b", "* x <- D3\n"};
  static const char *labels[] = {"", "_81", "_8123"};
  int k;
  for ( k = 0; k < 4; ++k )
    copy_text(all_lines[k], lines[next() % 5]);
  for ( k = 0; k < 11; ++k )
    copy_text(all_stages[k], comments[next() % 4]), copy_text(all_stages[k] + 512, labels[next() % 3]);
}

/* the window held in `state` as the inverses name it (prefix: as peep_emit_rewrite_prefix
   prints it); the number of its stages printed */
static int held_window(int state, int prefix, InvPeepWindow *w)
{
  int r = window_row(state), stages = 0, k;
  w->state = state;
  if ( prefix && (r < 0 || !window_states[r].prefix_stages) )
    w->state = 6, r = window_row(6);
  if ( !prefix && r < 0 && state )
    w->state = -1;
  w->line[0] = 0;
  for ( k = 0; k < 3; ++k )
    w->stage[k].comments[0] = 0, w->stage[k].label[0] = 0;
  if ( r >= 0 )
  {
    int q;
    stages = prefix ? window_states[r].prefix_stages : window_states[r].abort_stages;
    copy_text(w->line, window_states[r].line);
    if ( prefix && window_states[r].prefix_field )
    {
      /* (the field: the line to its tab) */
      for ( q = 0; w->line[q] && w->line[q] != '\t'; ++q )
        ;
      w->line[q] = 0;
    }
    for ( k = 0; k < stages; ++k )
      copy_text(w->stage[k].comments, window_states[r].stages[k]), copy_text(w->stage[k].label, window_states[r].stages[k] + 512);
  }
  return stages;
}

static void test_windows(int count, int prefix)
{
  static const int states[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 20, 15};
  static const int named[] = {0, -1, 1, 2, 3, 4, 5, 6, 7, 8, 10, 11, 20};
  static char printed[4096], reprinted[4096];
  static InvPeepWindow original, member;
  int n, ok_found = 0, ok_sound = 0, ok_back = 0, shown = 0, checked = 0;
  double all = 0;
  for ( n = 0; n < count; ++n )
  {
    int state = prefix ? states[1 + next() % 13] : states[next() % 14], value, stages, a1 = next() % 2, dangling = next() % 2, found = 0, sound = 1;
    int back = 1, q;
    random_window_buffers();
    stages = held_window(state, prefix, &original);
    window_state_test = state;
    label_dangling = (char)dangling;
    {
      FILE *saved = capture_begin();
      value = prefix ? peep_emit_rewrite_prefix() : peep_abort_window(a1);
      capture_end(saved, printed, sizeof(printed));
    }
    /* every state's parses: the original among its own state's, sampled members print the
       same text and value */
    for ( q = 0; q < 13; ++q )
    {
      int s = named[q], t;
      double c = prefix ? inv_peep_emit_rewrite_prefix(printed, dangling, window_texts_test, s, value, &window_parse)
                        : inv_peep_abort_window(printed, a1, dangling, window_texts_test, s, value, &window_parse);
      if ( prefix && s != 3 && s != 5 && s != 8 && s != 11 && s != 20 && s != 6 )
        continue;
      all += c;
      if ( s == original.state )
      {
        if ( !stages )
          found = c == 1;
        else
        {
          double rank = inv_peep_window_rank(&window_parse, &original);
          found = rank >= 0;
          if ( found )
          {
            inv_peep_abort_window_member(&window_parse, rank, &window_member);
            inv_peep_window_of(&window_parse, &window_member, s, &member);
            back = same_window(&member, &original, stages);
          }
        }
      }
      if ( !window_parse.items )
        continue;
      for ( t = 0; t < 3 && c > 0; ++t )
      {
        double rank = t == 0 ? 0 : t == 1 ? c - 1 : (double)(next() % (unsigned int)(c < 4e9 ? c : 4e9));
        int again;
        inv_peep_abort_window_member(&window_parse, rank, &window_member);
        inv_peep_window_of(&window_parse, &window_member, s, &member);
        again = reprint_window(prefix, a1, dangling, &member, reprinted, sizeof(reprinted));
        ++checked;
        if ( !same(reprinted, printed) || again != value )
          sound = 0;
      }
    }
    if ( (!found || !sound || !back) && shown++ < 6 )
      lib_printf("%s: state %d dangling %d a1 %d printed \"%.120s\": found %d sound %d back %d\n", prefix ? "prefix" : "abort", state, dangling, a1,
                 printed, found, sound, back);
    ok_found += found, ok_sound += sound, ok_back += back;
  }
  lib_printf("%s round trip: %d windows, the original among the parses %d (its rank's member the same %d), every member checked prints the "
             "same %d (%d checked of %.0f)\n", prefix ? "peep_emit_rewrite_prefix" : "peep_abort_window", count, ok_found, ok_back, ok_sound, checked, all);
}

extern int __cdecl put_label_line(const char *name) __asm__("FUN_00454bfc");
extern char *__cdecl gensym(unsigned int number) __asm__("FUN_004057f5");
extern int ccm_new_internal_name_id(void) __asm__("FUN_004058a7");
extern int __cdecl put_internal_label_line(unsigned int number) __asm__("FUN_00454cc9");
extern int peep_finish(void) __asm__("FUN_00483484");
extern int internal_label_counter_test __asm__("DAT_004b70b0");
extern int __cdecl peeplab(char *label_text, int length) __asm__("FUN_00481f2c");
extern int __cdecl peepcmts(char *comment) __asm__("FUN_004826fc");
extern char *__cdecl peepcmtc(char character) __asm__("FUN_00482891");

static void test_label_lines(int count)
{
  char name[64], printed[128], back[128];
  int n, ok_line = 0, ok_gensym = 0, ok_internal = 0, ok_id = 0;
  for ( n = 0; n < count; ++n )
  {
    FILE *saved;
    unsigned int number = next() % 3 ? 1 + next() % 4096 : (next() << 8) | 1, got = 0;
    int before = (int)(next() % 100000), id, b = -1, a = -1;
    random_text(name, 20, "_81Ltest_fn;.");
    saved = capture_begin();
    put_label_line(name);
    capture_end(saved, printed, sizeof(printed));
    ok_line += inv_put_label_line(printed, back) >= 0 && same(back, name);
    ok_gensym += inv_gensym(gensym(number), &got) == 0 && got == number;
    saved = capture_begin();
    put_internal_label_line(number);
    capture_end(saved, printed, sizeof(printed));
    got = 0;
    ok_internal += inv_put_internal_label_line(printed, &got) == 0 && got == number;
    internal_label_counter_test = before;
    id = ccm_new_internal_name_id();
    ok_id += inv_ccm_new_internal_name_id(id, &b, &a) == 0 && b == before && a == internal_label_counter_test;
  }
  lib_printf("put_label_line round trip: %d names, given back %d\n", count, ok_line);
  lib_printf("gensym round trip: %d numbers, given back %d\n", count, ok_gensym);
  lib_printf("put_internal_label_line round trip: %d numbers, given back %d\n", count, ok_internal);
  lib_printf("ccm_new_internal_name_id round trip: %d ids, counter before and after given back %d\n", count, ok_id);
}

/* the window fed: peeplab, peepcmts, peepcmtc */
enum { FEED_LABEL, FEED_COMMENT, FEED_CHARACTER, FEED_FINISH };

static void set_window(const InvPeepWindow *w, int dangling)
{
  int r = window_row(w->state), k, stages = r >= 0 ? window_states[r].abort_stages : 0;
  if ( r >= 0 )
  {
    copy_text(window_states[r].line, w->line);
    for ( k = 0; k < stages; ++k )
      copy_text(window_states[r].stages[k], w->stage[k].comments), copy_text(window_states[r].stages[k] + 512, w->stage[k].label);
  }
  window_state_test = w->state < 0 ? 9 : w->state;
  label_dangling = (char)dangling;
}

/* one feed with the call under test: the text printed, the value, the state and last
   stage's label or comments after */
static int feed_window(int feed, const char *text, int none, char *printed, int max, int *state_after, char *after)
{
  int value = 0, r, n = length_of(text);
  FILE *saved = capture_begin();
  if ( feed == FEED_LABEL )
    value = peeplab(none ? 0 : (char *)text, n);
  else if ( feed == FEED_COMMENT )
    value = peepcmts((char *)text);
  else if ( feed == FEED_CHARACTER )
    peepcmtc(text[0]);
  else
    value = peep_finish();
  capture_end(saved, printed, max);
  *state_after = window_state_test;
  r = window_row(*state_after);
  after[0] = 0;
  if ( r >= 0 )
  {
    char *last = window_states[r].stages[window_states[r].abort_stages - 1];
    copy_text(after, feed == FEED_LABEL ? last + 512 : last);
  }
  return value;
}

static void test_fed(int count, int feed)
{
  static const char *names[] = {"peeplab", "peepcmts", "peepcmtc", "peep_finish"};
  static const char *labels[] = {"_81", "_8123", "_9", "L1", "_test_fn", "_8", ""};
  static const char *comments[] = {"; c\n", "; a longer comment\n", "", "x"};
  static const int states[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 10, 11, 20, 9, 15};
  static const int named[] = {0, -1, 1, 2, 3, 4, 5, 6, 7, 8, 10, 11, 20};
  static const int kinds[] = {INV_PEEP_FED_STORED, INV_PEEP_FED_LABEL_TAKEN, INV_PEEP_FED_NOT_LABEL, INV_PEEP_FED_NO_WINDOW, INV_PEEP_FED_NONE,
                              INV_PEEP_FED_FULL};
  static char printed[4096], after[600], reprinted[4096], again_after[600], fed_text[600];
  static InvPeepWindow original, member;
  int n, ok_found = 0, ok_sound = 0, shown = 0, k, kinds_seen[8] = {0}, checked = 0;
  for ( n = 0; n < count; ++n )
  {
    int state, r, last, stages, kind, dangling = next() % 2, none = 0, value, state_after, found = 0, sound = 1, q, t;
    random_window_buffers();
    if ( feed == FEED_LABEL )
      none = next() % 5 == 0, copy_text(fed_text, labels[next() % 7]);
    else if ( feed == FEED_COMMENT )
      copy_text(fed_text, comments[next() % 4]);
    else
      fed_text[0] = "; a\nx"[next() % 5], fed_text[1] = 0;
    /* (a statement label, a comment fed in a state the switches do not name: an internal
       error, which exits) */
    state = states[next() % ((feed == FEED_LABEL && (none || !is_statement_label(fed_text, length_of(fed_text)))) || feed == FEED_FINISH ? 14 : 12)];
    r = window_row(state);
    if ( r >= 0 )
    {
      char *stage = window_states[r].stages[window_states[r].abort_stages - 1];
      if ( next() % 2 )
        stage[512] = 0;      /* the label free */
      if ( feed != FEED_LABEL && next() % 3 == 0 )
      {
        /* comments nearly full */
        int length = feed == FEED_CHARACTER ? 509 + next() % 3 : 480 + next() % 32;
        for ( k = 0; k < length; ++k )
          stage[k] = k % 40 == 39 ? '\n' : ';';
        stage[length] = 0;
      }
    }
    stages = held_window(state, 0, &original);
    last = stages - 1;
    /* the kind the call takes */
    if ( feed == FEED_FINISH || (feed == FEED_LABEL && none) )
      kind = INV_PEEP_FED_NONE;
    else if ( feed == FEED_LABEL )
      kind = !is_statement_label(fed_text, length_of(fed_text)) ? INV_PEEP_FED_NOT_LABEL : !stages ? INV_PEEP_FED_NO_WINDOW
             : original.stage[last].label[0] ? INV_PEEP_FED_LABEL_TAKEN : INV_PEEP_FED_STORED;
    else if ( !stages )
      kind = INV_PEEP_FED_NO_WINDOW;
    else
      kind = length_of(original.stage[last].comments) + (feed == FEED_COMMENT ? length_of(fed_text) : 1) >= 512 ? INV_PEEP_FED_FULL : INV_PEEP_FED_STORED;
    window_state_test = state;
    label_dangling = (char)dangling;
    value = feed_window(feed, fed_text, none, printed, sizeof(printed), &state_after, after);
    ++kinds_seen[kind];
    /* every kind and state: the preimages' number; the original's among its own, sampled
       members fed again give the same text, value, state and stage after */
    for ( k = 0; k < 6; ++k )
      for ( q = 0; q < 13; ++q )
      {
        int s = named[q], windowed = kinds[k] != INV_PEEP_FED_STORED && kinds[k] != INV_PEEP_FED_NO_WINDOW;
        double c;
        window_parse.items = 0;
        if ( feed == FEED_FINISH )
          c = kinds[k] == INV_PEEP_FED_NONE ? inv_peep_finish(printed, value, dangling, window_texts_test, s, &window_parse) : 0;
        else if ( feed == FEED_LABEL )
          c = inv_peeplab(printed, value, dangling, state_after, after, window_texts_test, kinds[k], s, &window_parse);
        else if ( feed == FEED_COMMENT )
          c = inv_peepcmts(printed, value, dangling, state_after, after, window_texts_test, kinds[k], s, &window_parse);
        else
          c = inv_peepcmtc(printed, dangling, state_after, after, window_texts_test, kinds[k], s, &window_parse);
        if ( c <= 0 )
          continue;
        if ( kinds[k] == kind && s == original.state )
          found = !windowed || !window_parse.items ? 1 : inv_peep_window_rank(&window_parse, &original) >= 0;
        for ( t = 0; t < 2; ++t )
        {
          double rank = t == 0 ? 0 : (double)(next() % (unsigned int)(c < 4e9 ? c : 4e9));
          int state_again, value_again, stage_last;
          static char text_again[600];
          if ( windowed && window_parse.items )
          {
            inv_peep_abort_window_member(&window_parse, rank, &window_member);
            inv_peep_window_of(&window_parse, &window_member, s, &member);
          }
          else
          {
            /* (no window printed: the window after, as it was before) */
            held_window(s, 0, &member);
            member.state = s;
          }
          stage_last = inv_peep_window_stages(s) - 1;
          /* the fed input of the preimage */
          if ( kinds[k] == INV_PEEP_FED_STORED )
          {
            if ( feed == FEED_LABEL )
              copy_text(text_again, after), member.stage[stage_last].label[0] = 0;
            else if ( feed == FEED_COMMENT )
            {
              int split = (int)rank;
              copy_text(text_again, after + split), copy_text(member.stage[stage_last].comments, after);
              member.stage[stage_last].comments[split] = 0;
            }
            else
              text_again[0] = after[length_of(after) - 1], text_again[1] = 0, copy_text(member.stage[stage_last].comments, after),
              member.stage[stage_last].comments[length_of(after) - 1] = 0;
          }
          else if ( kinds[k] == INV_PEEP_FED_FULL && feed == FEED_COMMENT )
          {
            int least = 512 - length_of(member.stage[stage_last].comments), z;
            for ( z = 0; z < least; ++z )
              text_again[z] = 'x';
            text_again[least] = 0;
          }
          else if ( feed == FEED_CHARACTER )
            text_again[0] = printed[length_of(printed) - 1], text_again[1] = 0;
          else
            copy_text(text_again, kinds[k] == INV_PEEP_FED_NOT_LABEL ? "L1" : "_81");
          set_window(&member, dangling);
          if ( stage_last >= 0 )
          {
            /* (the last stage as the preimage holds it) */
            int rr = window_row(s);
            copy_text(window_states[rr].stages[stage_last], member.stage[stage_last].comments);
            copy_text(window_states[rr].stages[stage_last] + 512, member.stage[stage_last].label);
          }
          value_again = feed_window(feed, text_again, kinds[k] == INV_PEEP_FED_NONE, reprinted, sizeof(reprinted), &state_again, again_after);
          ++checked;
          if ( !same(reprinted, printed) || state_again != state_after || !same(again_after, after) || (feed != FEED_CHARACTER && value_again != value) )
          {
            if ( shown < 6 )
              lib_printf("  %s kind %d state %d rank %.0f: reprinted \"%.80s\" state %d value %d\n", names[feed], kinds[k], s, rank, reprinted, state_again,
                         value_again);
            sound = 0;
          }
        }
      }
    if ( (!found || !sound) && shown++ < 6 )
      lib_printf("%s: state %d kind %d dangling %d fed \"%.40s\" printed \"%.120s\" value %d: found %d sound %d\n", names[feed], state, kind, dangling,
                 none ? "(null)" : fed_text, printed, value, found, sound);
    ok_found += found, ok_sound += sound;
  }
  lib_printf("%s round trip: %d feeds (stored %d, label taken %d, not a label %d, no window %d, none %d, full %d), the original among the "
             "preimages %d, every preimage checked feeds the same %d (%d checked)\n", names[feed], count, kinds_seen[1], kinds_seen[2], kinds_seen[3],
             kinds_seen[4], kinds_seen[5], kinds_seen[6], ok_found, ok_sound, checked);
}

/* peepins: sequences of code lines (the windows' scripts, cut short or interrupted),
   statement labels and comments fed by the real calls; every peepins call inverted */
extern int __cdecl peepins(char *line, char *instruction) __asm__("FUN_00482a3a");
extern void peep_reset(void) __asm__("FUN_00481f10");
extern char opt_16_test __asm__("DAT_004be656");
extern short ptrf_option_test __asm__("DAT_004bdb7a");

/* the window's buffers lie in one block (DAT_004b9d98 .. 004bb8a8: the four lines, the
   state, the eleven stages): a snapshot copies it whole */
#define WINDOW_BLOCK 0x1b10
typedef struct
{
  int dangling, counter;
  char block[WINDOW_BLOCK], texts[160];
} WindowSnapshot;

static void snapshot_take(WindowSnapshot *w)
{
  w->dangling = label_dangling, w->counter = internal_label_counter_test;
  memcpy(w->block, window_line_2, WINDOW_BLOCK);
  memcpy(w->texts, window_texts_test, 160);
}

static void snapshot_put(const WindowSnapshot *w)
{
  label_dangling = (char)w->dangling, internal_label_counter_test = w->counter;
  memcpy(window_line_2, w->block, WINDOW_BLOCK);
  memcpy(window_texts_test, w->texts, 160);
}

/* a snapshot's peep_window_state and held lines */
#define snapshot_state(w) (*(const int *)((w)->block + ((char *)&window_state_test - window_line_2)))
#define snapshot_line(w, line) ((w)->block + ((line) - window_line_2))

static InvPeepInsCase ins_cases[64];

/* peepins again from a preimage (the window buffers before, then the preimage's parts);
   whether it gives the text, the state after, its own dangling flag after and the held
   line after */
static int reprint_ins(const WindowSnapshot *before, const WindowSnapshot *after, const InvPeepIns *ins, const char *printed, int state_after)
{
  static char reprinted[4096], line[256];
  int r, k;
  snapshot_put(before);
  window_state_test = ins->state < 0 ? 9 : ins->state;
  if ( ins->printed_window )
  {
    r = window_row(ins->window.state);
    if ( r >= 0 )
    {
      copy_text(window_states[r].line, ins->window.line);
      if ( ins->printed_window == 2 && window_states[r].prefix_field )
      {
        int q = length_of(ins->window.line);
        window_states[r].line[q] = '\t', window_states[r].line[q + 1] = 'X', window_states[r].line[q + 2] = 0;
      }
      for ( k = 0; k < window_states[r].abort_stages; ++k )
        copy_text(window_states[r].stages[k], ins->window.stage[k].comments), copy_text(window_states[r].stages[k] + 512, ins->window.stage[k].label);
    }
  }
  for ( k = 0; k < 160; ++k )
    window_texts_test[k] = ins->texts[k];
  if ( ins->internal_label >= 0 )
    internal_label_counter_test = ins->internal_label;
  copy_text(line, ins->line);
  {
    FILE *saved = capture_begin();
    peepins(line, line + (ins->instruction_at < 0 ? 0 : ins->instruction_at));
    capture_end(saved, reprinted, sizeof(reprinted));
  }
  if ( !same(reprinted, printed) || window_state_test != state_after || label_dangling != ins->dangling_after )
    return 0;
  r = window_row(state_after);
  if ( state_after == 1 || state_after == 4 || state_after == 10 || state_after == 20 )
    if ( !same(window_states[r].line, snapshot_line(after, window_states[r].line)) )
      return 0;
  return 1;
}

static void test_peepins(int count)
{
  static const char *scripts[][5] = {
    {"MOVE.W\tD3,D2\n", "SUBQ.W\t#--1,D3\n", "TST.W\tD2\n", "@", 0},
    {"MOVE.W\tD3,D2\n", "SUBQ.W\t#--1,D3\n", "CMP.W\t#-1,D3\n", "@", 0},
    {"SUBQ.W\t#--1,D3\n", "CMP.W\t#-1,D3\n", "@", 0, 0},
    {"SUBQ.W\t#--1,D3\n", "MOVE.W\tD3,D4\n", "ADDQ.W\t#1,D4\n", "@", 0},
    {"MOVE.L\tD2,A1\n", "MOVE.L\tA1,D2\n", "%", 0, 0},
    {"MOVE.L\tD2,D3\n", "MOVE.L\tD3,D2\n", 0, 0, 0},
    {"ADD.L\tD1,D0\n", 0, 0, 0, 0},
    {"MOVE.W\tD5,D6\n", "SUBQ.W\t#--1,D6\n", 0, 0, 0},
  };
  static const char *heads[] = {"\t", "_81\t", "L1\t"};
  static char printed[4096], line[256];
  static WindowSnapshot before, after;
  static InvPeepIns original, member;
  int n = 0, ok_found = 0, ok_sound = 0, ok_back = 0, shown = 0, states[32] = {0}, checked = 0;
  double all = 0;
  opt_16_test = 0;
  peep_reset();
  while ( n < count )
  {
    int script = next() % 8, step;
    if ( next() % 4 == 0 )
      peep_reset();
    for ( step = 0; step < 5 && scripts[script][step] && n < count; ++step )
    {
      const char *instruction = scripts[script][step];
      int cut = next() % 6, instruction_at, state_after, dangling_after, cases, c, found = 0, sound = 1, back = 1;
      FILE *saved;
      if ( cut == 0 )
        break;
      if ( cut == 1 )
      {
        /* a statement label or a comment fed meanwhile */
        static char discard[4096];
        saved = capture_begin();
        if ( next() % 2 )
          peeplab(next() % 2 ? "_81" : "_8123", next() % 2 ? 3 : 5);
        else
          peepcmts(next() % 2 ? "; c\n" : "; b");
        capture_end(saved, discard, sizeof(discard));
      }
      if ( instruction[0] == '@' )
        instruction = next() % 2 ? "\tBNE\t_L5\n" : "\tBEQ\t_L5\n";
      else if ( instruction[0] == '%' )
        instruction = "\tBLE\t_L7\n";
      if ( instruction[0] == '\t' )
        copy_text(line, instruction), instruction_at = 1;
      else
      {
        int head = next() % 3;
        copy_text(line, heads[head]), copy_text(line + length_of(heads[head]), instruction);
        instruction_at = length_of(heads[head]);
      }
      snapshot_take(&before);
      saved = capture_begin();
      {
        static char fed[256];
        copy_text(fed, line);
        peepins(fed, fed + instruction_at);
      }
      capture_end(saved, printed, sizeof(printed));
      state_after = window_state_test, dangling_after = label_dangling;
      snapshot_take(&after);
      /* the branches: the original among one's preimages; sampled members of each give the
         same */
      cases = inv_peepins_cases(printed, before.dangling, state_after, ins_cases, 64);
      for ( c = 0; c < cases; ++c )
      {
        const InvPeepInsCase *k = &ins_cases[c];
        double total = inv_peepins_parse(printed, before.dangling, state_after, k, &window_parse), rank;
        int t;
        all += total;
        if ( total <= 0 )
          continue;
        if ( k->state == snapshot_state(&before) )
        {
          /* the original as this branch names it */
          int rewrite = k->kind == INV_PEEPINS_DBF || k->kind == INV_PEEPINS_TST_L || k->kind == INV_PEEPINS_COPY_BACK, stages;
          snapshot_put(&before);
          stages = held_window(snapshot_state(&before), rewrite, &original.window);
          if ( k->kind == INV_PEEPINS_TST_L )
            copy_text(original.window.stage[1].comments, window_stage_11), copy_text(original.window.stage[1].label, window_stage_11 + 512);
          snapshot_put(&after);
          (void)stages;
          original.state = snapshot_state(&before);
          original.head_unknown = k->kind == INV_PEEPINS_MOVE || k->kind == INV_PEEPINS_COPY_BACK;
          copy_text(original.line, original.head_unknown ? line + instruction_at : line);
          original.instruction_at = original.head_unknown ? 0 : instruction_at;
          rank = inv_peepins_rank(printed, state_after, k, &window_parse, &original);
          if ( rank >= 0 && dangling_after == (inv_peepins_member(printed, state_after, k, &window_parse, rank, &member), member.dangling_after) )
          {
            found = 1;
            back &= same(member.line, original.line) && (member.instruction_at < 0 || member.instruction_at == original.instruction_at);
          }
        }
        for ( t = 0; t < 2; ++t )
        {
          rank = t == 0 ? 0 : (double)(next() % (unsigned int)(total < 4e9 ? total : 4e9));
          inv_peepins_member(printed, state_after, k, &window_parse, rank, &member);
          ++checked;
          if ( !reprint_ins(&before, &after, &member, printed, state_after) )
          {
            if ( shown < 8 )
              lib_printf("  peepins case %d (kind %d state %d) rank %.0f: line \"%.40s\" at %d not the same\n", c, k->kind, k->state, rank, member.line,
                         member.instruction_at);
            sound = 0;
          }
          snapshot_put(&after);
        }
      }
      snapshot_put(&after);
      ++states[snapshot_state(&before) & 31];
      if ( (!found || !sound || !back) && shown++ < 8 )
        lib_printf("peepins: state %d -> %d, line \"%.60s\" printed \"%.200s\": found %d sound %d back %d\n", snapshot_state(&before), state_after, line, printed, found,
                   sound, back);
      ok_found += found, ok_sound += sound, ok_back += back, ++n;
    }
  }
  lib_printf("peepins round trip: %d lines (from states 0: %d, 1: %d, 2: %d, 3: %d, 4: %d, 5: %d, 6: %d, 7: %d, 8: %d, 10: %d, 11: %d, 20: %d), "
             "the original among the preimages %d (its rank's member the same %d), every member checked gives the same %d (%d checked of %.0f)\n",
             count, states[0], states[1], states[2], states[3], states[4], states[5], states[6], states[7], states[8], states[10], states[11], states[20],
             ok_found, ok_back, ok_sound, checked, all);
}

/* --- the real calls (call records of the 12 C1 TUs, make_recorder.py) --------------------- */
#include "records.h"
extern int __cdecl put_stage_replay(char *stage, int a2, int a3) __asm__("FUN_004825fe");
extern int __cdecl ccm_new_internal_name_id_replay(void) __asm__("FUN_004058a7");
extern int peep_flush_pending_text_replay(void) __asm__("FUN_00466f95");

typedef struct
{
  unsigned int function;
  const char *name;
  int calls, forward, found, sound, checked;
} ReplayCount;
static ReplayCount replays[] = {
  {0x00454b94, "put_label"}, {0x004057f5, "gensym"}, {0x00481f2c, "peeplab"}, {0x0048212e, "peep_abort_window"}, {0x00482a3a, "peepins"},
  {0x004058a7, "ccm_new_internal_name_id"}, {0x00454bfc, "put_label_line"}, {0x00466f53, "peep_flush_pending_label"},
  {0x00467187, "is_statement_label"}, {0x004826fc, "peepcmts"}, {0x004825fe, "peep_put_stage"}, {0x00454cc9, "put_internal_label_line"},
  {0x00466fd7, "peep_subst_registers"}, {0x00466f95, "peep_flush_pending_text"}, {0x00483484, "peep_finish"}, {0x004667cf, "peep"},
};
#define REPLAYS ((int)(sizeof(replays) / sizeof(replays[0])))

/* the placeholders of `before` at the substituted names of `after`: given back? */
static int subst_given_back(const char *before, const char *after)
{
  static int at[128], length[128], chosen[128];
  static unsigned int indices[128];
  static char back[1024];
  int sites = inv_peep_subst_registers_sites(after, at, length, indices, 128), i = 0, j = 0, s;
  for ( s = 0; s < sites; ++s )
    chosen[s] = -1;
  while ( before[i] && after[j] && (i == 0 || before[i - 1] != '\n') )
  {
    if ( before[i] == '&' && before[i + 1] && before[i + 2] == '&' )
    {
      int x = before[i + 1] >= 'a' ? before[i + 1] - 'a' : before[i + 1] - 'A';
      for ( s = 0; s < sites && at[s] != j; ++s )
        ;
      if ( s == sites || !((indices[s] >> x) & 1) )
        return 0;
      chosen[s] = x, i += 3, j += length[s];
      continue;
    }
    if ( before[i] != after[j] )
      return 0;
    ++i, ++j;
  }
  inv_peep_subst_registers_apply(after, at, length, chosen, sites, back);
  /* (upper case placeholders given back: the line's own may be lower case; the line to its
     newline: a shorter line leaves the buffer's old tail after it) */
  for ( i = 0; before[i] && back[i] && before[i - (i > 0)] != '\n'; ++i )
    if ( before[i] != back[i] && !(before[i] >= 'a' && before[i] - 'a' + 'A' == back[i]) )
      return 0;
  return (!before[i] && !back[i]) || before[i - 1] == '\n';
}

static void replay_record(const Record *r)
{
  static char arguments[4][4096], printed[1 << 16], after_text[600];
  static WindowSnapshot before, after;
  static InvPeepWindow original;
  unsigned int a[4] = {0, 0, 0, 0}, k, n, value = 0;
  int q, slot, found = 0, sound = 1, checked = 0, state, dangling, state_after;
  ReplayCount *count = 0;
  for ( q = 0; q < REPLAYS; ++q )
    if ( replays[q].function == r->function )
      count = &replays[q];
  if ( !count || r->function == 0x004667cf )
  {
    if ( count )
      ++count->calls;
    return;
  }
  ++count->calls;
  record_restore(r->before, r->before_count);
  for ( k = 0; k < r->arguments && k < 4; ++k )
  {
    const unsigned char *b = record_find(r->before, r->before_count, 1, k, &n);
    a[k] = r->argument[k];
    if ( b )
    {
      memcpy(arguments[k], b, n), memset(arguments[k] + n, 0, sizeof(arguments[k]) - n);
      a[k] = (unsigned int)arguments[k];
    }
  }
  if ( r->function == 0x00482a3a && r->arguments == 2 )
    a[1] = a[0] + (r->argument[1] - r->argument[0]);   /* (the instruction: inside the line) */
  state = window_state_test, dangling = label_dangling;
  snapshot_take(&before);
  {
    /* the call again: the same text and value as recorded */
    FILE *saved = capture_begin();
    switch ( r->function )
    {
      case 0x00454b94: value = put_label((const char *)a[0]); break;
      case 0x004057f5: value = (unsigned int)gensym(a[0]); break;
      case 0x00481f2c: value = peeplab((char *)a[0], (int)a[1]); break;
      case 0x0048212e: value = peep_abort_window((int)a[0]); break;
      case 0x00482a3a: value = (unsigned char)peepins((char *)a[0], (char *)a[1]); break;
      case 0x004058a7: value = ccm_new_internal_name_id_replay(); break;
      case 0x00454bfc: value = put_label_line((const char *)a[0]); break;
      case 0x00466f53: value = peep_flush_pending_label(); break;
      case 0x00467187: value = is_statement_label((const char *)a[0], (int)a[1]); break;
      case 0x004826fc: value = peepcmts((char *)a[0]); break;
      case 0x004825fe: value = put_stage_replay((char *)a[0], (int)a[1], (int)a[2]); break;
      case 0x00454cc9: value = put_internal_label_line(a[0]); break;
      case 0x00466fd7: value = 0, peep_subst_registers((char *)a[0]); break;
      case 0x00466f95: value = peep_flush_pending_text_replay(); break;
      case 0x00483484: value = peep_finish(); break;
    }
    capture_end(saved, printed, sizeof(printed));
  }
  state_after = window_state_test;
  snapshot_take(&after);
  /* (put_label and the flushes return check_output_stream's value, the stream's: not
     compared; gensym's is its buffer, peepins' a low byte, subst's the line) */
  if ( (unsigned int)length_of(printed) == r->text_length && !memcmp(printed, r->text, r->text_length)
       && (value == r->value || r->function == 0x004057f5 || r->function == 0x00482a3a || r->function == 0x00466fd7 || r->function == 0x00454b94
           || r->function == 0x00454bfc || r->function == 0x00454cc9 || r->function == 0x00466f53 || r->function == 0x00466f95) )
    ++count->forward;
  else if ( count->calls - count->forward <= 3 )
  {
    unsigned int d = 0;
    while ( d < r->text_length && printed[d] == r->text[d] )
      ++d;
    lib_printf("  replay %s #%u: forward value %u (recorded %u), %d characters (recorded %u), first difference at %u: [%.40s] / [%.40s]\n", count->name,
               r->sequence, value, r->value, length_of(printed), r->text_length, d, printed + d, r->text + d);
  }
  /* the inverse on the outputs */
  switch ( r->function )
  {
    case 0x00454b94: { static char back[4096]; found = inv_put_label(printed, back) >= 0 && same(back, (const char *)a[0]); break; }
    case 0x00454bfc: { static char back[4096]; found = inv_put_label_line(printed, back) >= 0 && same(back, (const char *)a[0]); break; }
    case 0x004057f5: { unsigned int got = 0; found = inv_gensym((const char *)value, &got) == 0 && got == a[0]; break; }
    case 0x00454cc9: { unsigned int got = 0; found = inv_put_internal_label_line(printed, &got) == 0 && got == a[0]; break; }
    case 0x004058a7: { int b = -1, c = -1; found = inv_ccm_new_internal_name_id((int)value, &b, &c) == 0 && b == before.counter && c == after.counter; break; }
    case 0x00467187: { int d; found = (value == 1) == (inv_statement_label_number((const char *)a[0], (int)a[1], &d) >= 0); break; }
    case 0x00466fd7:
      found = subst_given_back((const char *)record_find(r->before, r->before_count, 1, 0, &n), (const char *)a[0]);
      if ( !found && count->calls - count->found <= 2 )
        lib_printf("  subst: [%s] -> [%s]\n", (const char *)record_find(r->before, r->before_count, 1, 0, &n), (const char *)a[0]);
      break;
    case 0x00466f53: case 0x00466f95:
    {
      static char back[4096];
      static char held[257];
      const unsigned char *b = record_find(r->before, r->before_count, 0, r->function == 0x00466f53 ? 0x4b89a8 : 0x4b88a8, &n);
      memset(held, 0, sizeof(held));
      if ( b )
        memcpy(held, b, n < 256 ? n : 256);
      found = r->function == 0x00466f95 && !held[0] ? !printed[0] : (inv_peep_flush_pending_label(printed, back), same(back, held));
      if ( r->function == 0x00466f95 )
        found = same(held, printed);
      break;
    }
    case 0x004825fe:
    {
      InvPeepStageSet set;
      static InvPeepStage stage;
      static char held[536];
      /* (the stage as recorded: the call empties it) */
      const unsigned char *b = record_find(r->before, r->before_count, 1, 0, &n);
      memset(held, 0, sizeof(held));
      if ( b )
        memcpy(held, b, n < 536 ? n : 536);
      copy_text(stage.comments, held), copy_text(stage.label, held + 512);
      inv_peep_put_stage(printed, length_of(printed), (int)a[1], (int)a[2], &set);
      found = inv_peep_stage_find(printed, length_of(printed), (int)a[1], (int)a[2], &set, &stage) >= 0;
      if ( !found && count->calls - count->found <= 2 )
        lib_printf("  stage: comments \"%.60s\" label \"%s\" a2 %u a3 %u printed \"%.80s\": after %d first %d..%d\n", stage.comments, stage.label, a[1], a[2], printed,
                   set.after_comments, set.first_low, set.first_high);
      break;
    }
    case 0x0048212e: case 0x00483484:
    {
      int a1 = r->function == 0x0048212e ? (int)a[0] : 0, stages;
      double c, rank;
      snapshot_put(&before);
      stages = held_window(state, 0, &original);
      snapshot_put(&after);
      c = inv_peep_abort_window(printed, a1, dangling, before.texts, original.state, (int)value, &window_parse);
      found = !stages ? c == 1 : (rank = inv_peep_window_rank(&window_parse, &original)) >= 0;
      for ( slot = 0; slot < 2 && c > 0 && window_parse.items; ++slot )
      {
        static InvPeepWindow member;
        static char reprinted[1 << 16];
        rank = slot ? (double)(next() % (unsigned int)(c < 4e9 ? c : 4e9)) : 0;
        inv_peep_abort_window_member(&window_parse, rank, &window_member);
        inv_peep_window_of(&window_parse, &window_member, original.state, &member);
        snapshot_put(&before);
        sound &= reprint_window(0, a1, dangling, &member, reprinted, sizeof(reprinted)) == (int)value && same(reprinted, printed), ++checked;
      }
      break;
    }
    case 0x00481f2c: case 0x004826fc:
    {
      /* the kind the call took, from the state before; the original among that kind's */
      int feed = r->function == 0x00481f2c ? FEED_LABEL : FEED_COMMENT, stages, last, kind, none = feed == FEED_LABEL && !r->argument[0];
      const char *fed = (const char *)a[0];
      static char label_part[4096];
      double c;
      snapshot_put(&before);
      stages = held_window(state, 0, &original);
      last = stages - 1;
      if ( feed == FEED_LABEL && !none )
      {
        memcpy(label_part, fed, a[1] < 4095 ? a[1] : 4095), label_part[a[1] < 4095 ? a[1] : 4095] = 0;
        fed = label_part;
      }
      if ( none )
        kind = INV_PEEP_FED_NONE;
      else if ( feed == FEED_LABEL )
        kind = !is_statement_label(fed, length_of(fed)) ? INV_PEEP_FED_NOT_LABEL : !stages ? INV_PEEP_FED_NO_WINDOW
               : original.stage[last].label[0] ? INV_PEEP_FED_LABEL_TAKEN : INV_PEEP_FED_STORED;
      else
        kind = !stages ? INV_PEEP_FED_NO_WINDOW : length_of(original.stage[last].comments) + length_of(fed) >= 512 ? INV_PEEP_FED_FULL : INV_PEEP_FED_STORED;
      snapshot_put(&after);
      after_text[0] = 0;
      if ( window_row(state_after) >= 0 )
      {
        int rr = window_row(state_after);
        const char *stage = window_states[rr].stages[window_states[rr].abort_stages - 1];
        copy_text(after_text, feed == FEED_LABEL ? stage + 512 : stage);
      }
      c = feed == FEED_LABEL ? inv_peeplab(printed, (int)value, dangling, state_after, after_text, before.texts, kind, original.state, &window_parse)
                             : inv_peepcmts(printed, (int)value, dangling, state_after, after_text, before.texts, kind, original.state, &window_parse);
      found = c > 0 && (kind == INV_PEEP_FED_STORED || kind == INV_PEEP_FED_NO_WINDOW || !window_parse.items || inv_peep_window_rank(&window_parse, &original) >= 0);
      break;
    }
    case 0x00482a3a:
    {
      static InvPeepIns ins, member;
      int cases = inv_peepins_cases(printed, dangling, state_after, ins_cases, 64), cc;
      const char *line = (const char *)a[0];
      int instruction_at = (int)(a[1] - a[0]);
      for ( cc = 0; cc < cases; ++cc )
      {
        const InvPeepInsCase *kc = &ins_cases[cc];
        double total = inv_peepins_parse(printed, dangling, state_after, kc, &window_parse), rank;
        if ( total <= 0 )
          continue;
        if ( kc->state == state && !found )
        {
          int rewrite = kc->kind == INV_PEEPINS_DBF || kc->kind == INV_PEEPINS_TST_L || kc->kind == INV_PEEPINS_COPY_BACK;
          snapshot_put(&before);
          held_window(state, rewrite, &ins.window);
          if ( kc->kind == INV_PEEPINS_TST_L )
            copy_text(ins.window.stage[1].comments, window_stage_11), copy_text(ins.window.stage[1].label, window_stage_11 + 512);
          snapshot_put(&after);
          ins.state = state;
          ins.head_unknown = kc->kind == INV_PEEPINS_MOVE || kc->kind == INV_PEEPINS_COPY_BACK;
          copy_text(ins.line, ins.head_unknown ? line + instruction_at : line);
          ins.instruction_at = ins.head_unknown ? 0 : instruction_at;
          rank = inv_peepins_rank(printed, state_after, kc, &window_parse, &ins);
          found = rank >= 0;
        }
        for ( slot = 0; slot < 1; ++slot )
        {
          rank = (double)(next() % (unsigned int)(total < 4e9 ? total : 4e9));
          inv_peepins_member(printed, state_after, kc, &window_parse, rank, &member);
          sound &= reprint_ins(&before, &after, &member, printed, state_after), ++checked;
          snapshot_put(&after);
        }
      }
      break;
    }
  }
  count->found += found, count->sound += sound, count->checked += checked;
  if ( !found && count->calls - count->found <= 3 )
    lib_printf("  replay %s #%u: state %d, printed \"%.100s\": not found\n", count->name, r->sequence, state, printed);
}

static void replay(int count, const char **paths)
{
  int p, q;
  for ( p = 0; p < count; ++p )
  {
    unsigned int length;
    const unsigned char *data = records_map(paths[p], &length), *at, *next;
    Record r;
    if ( !data )
    {
      lib_printf("replay: %s not a records file\n", paths[p]);
      continue;
    }
    for ( at = data + 8; record_read(at, data + length, &r, &next); at = next )
      replay_record(&r);
  }
  for ( q = 0; q < REPLAYS; ++q )
    lib_printf("replay %-26s %6d calls: forward the same %6d, original found %6d, sampled members the same %6d (%d checked)\n", replays[q].name,
               replays[q].calls, replays[q].forward, replays[q].found, replays[q].sound, replays[q].checked);
}

int test_main(int argc, const char **argv, const char **envp) __asm__("FUN_00418282");
int test_main(int argc, const char **argv, const char **envp)
{
  int n = 20000, k;
  (void)envp;
  compiler_init(argv[1]);
  if ( argc > 2 && argv[2][0] == 'R' )
  {
    /* R FILE...: every recorded call of the layer */
    opt_16_test = 0;
    replay(argc - 3, argv + 3);
    return 0;
  }
  if ( argc > 2 )
    for ( n = 0, k = 0; argv[2][k]; ++k )
      n = n * 10 + argv[2][k] - '0';
  {
    char t[200];
    int w;
    lib_sprintf(t, "register_count %d, names %p %p\n", register_count_test, (void *)register_names_test[0], (void *)register_names_test[1]);
    for ( w = 0; t[w]; ++w )
      ;
    write(2, t, w);
  }
  test_subst_registers(n);
  test_statement_label(n);
  test_label_field(n / 10);
  test_put_stage(n / 10);
  test_put_label(n / 10);
  test_flush_pending(n / 10);
  test_windows(n / 40, 0);
  test_label_lines(n / 10);
  test_fed(n / 40, FEED_LABEL);
  test_fed(n / 40, FEED_COMMENT);
  test_fed(n / 40, FEED_CHARACTER);
  test_fed(n / 40, FEED_FINISH);
  test_windows(n / 40, 1);
  test_peepins(n / 20);   /* (its line and stages meet without marks: ~10^6 preimages a window) */
  return 0;
}
