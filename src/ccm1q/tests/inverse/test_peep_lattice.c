/* inv_peep (004667cf) on the real peep calls: the call records' peep inputs and outputs
   (make_recorder.py).  Each final text's lattice: the inputs' number, sampled members
   (normal-form inputs) peeped again by the linked peep give the same final text.
   Usage: inverse_test.py test_peep_lattice.c Z:options FILE... */
#include "ccm1q_raw.h"
#include "compiler_init.h"
#include "inverse.h"
#include "records.h"
extern int __cdecl peep(FILE *input) __asm__("FUN_004667cf");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern FILE *__cdecl lib_fopen(const char *name, const char *mode) __asm__("FUN_00497720");
extern int __cdecl lib_fclose(FILE *stream) __asm__("FUN_00498b60");
extern int __cdecl lib_fputs(const char *text, FILE *stream) __asm__("_fputs");
extern int __cdecl lib_fseek(FILE *stream, long offset, int whence) __asm__("_fseek");
extern long __cdecl lib_ftell(FILE *stream) __asm__("_ftell");
extern int __cdecl lib_fflush(FILE *stream) __asm__("_fflush");
extern int lib_printf(const char *format, ...) __asm__("FID_conflict:_wprintf");
extern int internal_label_counter_test __asm__("DAT_004b70b0");
int pread(int fd, void *buffer, unsigned int count, long offset);
int atoi(const char *s);
char *getenv(const char *name);
extern int flush_stdout_test(void) __asm__("FUN_004952c8");
#define lib_fflush_out() flush_stdout_test()
long time(long *t);
struct timespec_test { long seconds, nanoseconds; };
int clock_gettime(int clock, struct timespec_test *t);
static double now(void)
{
  struct timespec_test t;
  clock_gettime(1, &t);
  return t.seconds + t.nanoseconds * 1e-9;
}

static unsigned int seed = 777;
static unsigned int next(void)
{
  seed = seed * 1103515245u + 12345u;
  return seed >> 8;
}

/* peep on `input`: its final text */
static int peeped(const char *input, char *out, int max)
{
  static FILE *capture;
  FILE *in, *saved = asm_output;
  long length;
  in = lib_fopen(inv_inst_scratch_path("lattice-in.s"), "w");
  lib_fputs(input, in);
  lib_fclose(in);
  in = lib_fopen(inv_inst_scratch_path("lattice-in.s"), "r");
  if ( !capture )
    capture = lib_fopen(inv_inst_scratch_path("lattice-out.s"), "w+b");
  lib_fseek(capture, 0, 0);
  asm_output = capture;
  peep(in);
  lib_fclose(in);
  lib_fflush(capture);
  length = lib_ftell(capture);
  if ( length > max - 1 )
    length = max - 1;
  length = pread(capture->_file, out, (unsigned int)length, 0);
  out[length < 0 ? 0 : length] = 0;
  asm_output = saved;
  return (int)length;
}

/* --- the real input in its normal form (completeness) ------------------------------- */
extern char *__cdecl peep_subst_registers(char *line) __asm__("FUN_00466fd7");
extern char shift_registers_test __asm__("DAT_004bd6a0");
extern char comment_start_test[] __asm__("DAT_004ab8f8");
extern char comment_end_test[] __asm__("DAT_004ab910");

static int normal_split = 1, found_unsplit;
static char lines[16384][260];   /* the normal form's lines */
static int split_at[16384], line_count;   /* a label in front: where it ends (0 none) */

static int blank(char c)
{
  return c == ' ' || c == '\t';
}

/* the input's lines as peep reads them, the droppable ones left out, the registers
   substituted where peep substitutes, a label line after the comment lines right after
   it (inv_peep's normal form) */
static int normal_form(const char *input, char *out, int max)
{
  static int kind[16384];   /* 1 comment, 2 label alone, 0 other */
  int count = 0, raw = 0, compiler_comment = 0, used = 0, k, j;
  const char *p = input;
  while ( *p && count < 16384 )
  {
    const char *e = strchr(p, '\n');
    int length = e ? (int)(e - p) + 1 : (int)strlen(p), first;
    char *line = lines[count];
    split_at[count] = 0;
    memcpy(line, p, length < 259 ? length : 259), line[length < 259 ? length : 259] = 0;
    p += length;
    if ( line[0] == '\n' )
      continue;
    if ( line[0] == '.' )
    {
      if ( !strncmp(line, comment_start_test, 3) )
        compiler_comment = 1;
      else if ( !strncmp(line, comment_end_test, 3) )
        compiler_comment = 0;
      continue;
    }
    if ( compiler_comment )
      continue;
    if ( line[0] == '!' )
    {
      raw = 1, kind[count++] = 0;
      continue;
    }
    if ( line[0] == '=' )
    {
      if ( raw )
        raw = 0, kind[count++] = 0;
      continue;
    }
    if ( line[0] == '?' )
      line[0] = '\t', peep_subst_registers(line);
    for ( first = 0; blank(line[first]); ++first )
      ;
    if ( line[first] == ';' )
    {
      if ( !raw )
        kind[count++] = 1;
      continue;
    }
    if ( first == 0 )
    {
      int l = 0, b;
      while ( line[l] && !blank(line[l]) && line[l] != '\n' )
        ++l;
      if ( line[l] == '\n' )
      {
        split_at[count] = 0, kind[count++] = 2;
        continue;
      }
      for ( b = l; blank(line[b]); ++b )
        ;
      if ( shift_registers_test )
        peep_subst_registers(line + b);
      /* a label in front of an instruction: as it is, or its own line and the instruction
         line (the same text but where a window's closing line had its label stored): the
         walk takes either (split_at: where the label ends) */
      split_at[count] = l;
    }
    else if ( shift_registers_test )
      peep_subst_registers(line + first);
    if ( first )
      split_at[count] = 0;
    kind[count++] = 0;
  }
  /* a label line after the comment lines right after it */
  for ( k = 0; k < count; ++k )
    if ( kind[k] == 2 && !split_at[k] )
    {
      for ( j = k + 1; j < count && kind[j] == 1; ++j )
        ;
      if ( j > k + 1 )
      {
        static char moved[260];
        int q;
        strcpy(moved, lines[k]);
        for ( q = k; q < j - 1; ++q )
          strcpy(lines[q], lines[q + 1]), kind[q] = kind[q + 1], split_at[q] = split_at[q + 1];
        strcpy(lines[j - 1], moved), kind[j - 1] = 2, split_at[j - 1] = 0;
        k = j - 1;
      }
    }
  line_count = count;
  for ( k = 0; k < count; ++k )
  {
    int length = (int)strlen(lines[k]);
    if ( used + length >= max )
      return -1;
    memcpy(out + used, lines[k], length), used += length;
  }
  out[used] = 0;
  return used;
}

static int along_deepest, along_node;

/* whether a line of an edge is the normal form's unit `u` (whole, or with a label in front
   its label line, half 1 its instruction line): the next (unit, half) */
static int unit_step(const char *line, int length, int u, int half, int *next_u, int *next_half)
{
  int count = 0, l = split_at[u], whole = (int)strlen(lines[u]);
  if ( u >= line_count )
    return 0;
  if ( half )
  {
    if ( length == whole - l && !memcmp(line, lines[u] + l, length) )
      next_u[count] = u + 1, next_half[count++] = 0;
    return count;
  }
  if ( length == whole && !memcmp(line, lines[u], length) )
    next_u[count] = u + 1, next_half[count++] = 0;
  if ( l && length == l + 1 && !memcmp(line, lines[u], l) && line[l] == '\n' )
    next_u[count] = u, next_half[count++] = 1;
  return count;
}

/* the (unit, half) positions an edge's lines can end at from (u, half): into ends[] */
static int edge_steps(const char *text, int length, int u, int half, int *ends_u, int *ends_half, int max)
{
  static int at_u[64], at_half[64], next_u2[64], next_half2[64];
  int states = 1, p = 0, k;
  at_u[0] = u, at_half[0] = half;
  while ( p < length && states )
  {
    const char *nl = memchr(text + p, '\n', length - p);
    int line_length = nl ? (int)(nl - (text + p)) + 1 : length - p, next_states = 0;
    for ( k = 0; k < states; ++k )
    {
      int nu[2], nh[2], c = unit_step(text + p, line_length, at_u[k], at_half[k], nu, nh), j;
      for ( j = 0; j < c && next_states < 64; ++j )
        next_u2[next_states] = nu[j], next_half2[next_states++] = nh[j];
    }
    for ( k = 0; k < next_states; ++k )
      at_u[k] = next_u2[k], at_half[k] = next_half2[k];
    states = next_states, p += line_length;
  }
  for ( k = 0; k < states && k < max; ++k )
    ends_u[k] = at_u[k], ends_half[k] = at_half[k];
  return states < max ? states : max;
}

/* a walk of the lattice along the normal form's units: depth first over the edges reaching
   the end and their local choices whose lines are the next units */
static int along(const InvPeep *lattice, const char *input, int length)
{
  static int stack_node[65536], stack_u[65536], stack_half[65536], stack_edge[65536], pending_n[65536];
  static unsigned int stack_choice[65536];
  static int pending_u[65536][4], pending_h[65536][4], pending_to[65536];
  static char edge_lines[1 << 16];
  int depth = 0, k = 0, j;
  (void)input, (void)length;
  along_deepest = -1, along_node = -1;
  for ( j = lattice->head[0]; j >= 0; j = lattice->node[j].next )
    if ( lattice->node[j].flags == 1u )
      k = j;
  stack_node[0] = k, stack_u[0] = 0, stack_half[0] = 0, stack_edge[0] = 0, stack_choice[0] = 0, pending_n[0] = 0;
  while ( depth >= 0 )
  {
    int node_index = stack_node[depth], u = stack_u[depth], half = stack_half[depth], advanced = 0;
    const InvPeepNode *node = &lattice->node[node_index];
    if ( node->flags == 0xffffffffu && u == line_count && !half )
      return 1;
    while ( !advanced )
    {
      /* the ends of the last edge's lines not yet tried */
      if ( pending_n[depth] > 0 && depth + 1 < 65536 )
      {
        int c = --pending_n[depth];
        ++depth;
        stack_node[depth] = pending_to[depth - 1], stack_u[depth] = pending_u[depth - 1][c], stack_half[depth] = pending_h[depth - 1][c];
        stack_edge[depth] = 0, stack_choice[depth] = 0, pending_n[depth] = 0;
        advanced = 1;
        break;
      }
      if ( stack_edge[depth] >= node->edges )
        break;
      {
        int edge = node->first_edge + stack_edge[depth], to;
        const InvPeepEdge *e = &lattice->edge[edge];
        unsigned int limit = e->count < 4096 ? (unsigned int)e->count : 4096;
        int m;
        if ( e->count <= 0 || (e->to >= 0 && lattice->node[e->to].count <= -1e299) || stack_choice[depth] >= limit )
        {
          ++stack_edge[depth], stack_choice[depth] = 0;
          continue;
        }
        m = inv_peep_edge(lattice, edge, stack_choice[depth]++, edge_lines, sizeof(edge_lines), &to);
        if ( m >= 0 && to >= 0 )
        {
          pending_n[depth] = m ? edge_steps(edge_lines, m, u, half, pending_u[depth], pending_h[depth], 4) : (pending_u[depth][0] = u, pending_h[depth][0] = half, 1);
          pending_to[depth] = to;
        }
      }
    }
    if ( !advanced )
    {
      if ( u > along_deepest )
        along_deepest = u, along_node = node_index;
      --depth;
    }
  }
  return 0;
}

/* the local choices of a member: the first, the last, or random */
static int choice_mode;
static unsigned int choice_seed = 99;   /* (its own sequence: the synthetic inputs stay the same) */
static unsigned int choose(unsigned int count, void *context)
{
  (void)context;
  choice_seed = choice_seed * 1103515245u + 12345u;
  return choice_mode == 0 ? 0 : choice_mode == 1 ? count - 1 : (choice_seed >> 8) % count;
}

/* one synthetic peep input: the windows' scripts (cut short, branches), labels on their
   own lines and in front of instructions, comments, empty lines, compiler comment
   blocks, raw lines, '?' lines */
static int synthetic(char *out, int max)
{
  static const char *scripts[][5] = {
    {"\tMOVE.W\tD3,D2\n", "\tSUBQ.W\t#--1,D3\n", "\tTST.W\tD2\n", "@", 0},
    {"\tMOVE.W\tD3,D2\n", "\tSUBQ.W\t#--1,D3\n", "\tCMP.W\t#-1,D3\n", "@", 0},
    {"\tSUBQ.W\t#--1,D3\n", "\tCMP.W\t#-1,D3\n", "@", 0, 0},
    {"\tSUBQ.W\t#--1,D3\n", "\tMOVE.W\tD3,D4\n", "\tADDQ.W\t#1,D4\n", "@", 0},
    {"\tMOVE.L\tD2,A1\n", "\tMOVE.L\tA1,D2\n", "\tBLE\t_L7\n", 0, 0},
    {"\tMOVE.L\tD2,D3\n", "\tMOVE.L\tD3,D2\n", 0, 0, 0},
    {"\tADD.L\tD1,D0\n", 0, 0, 0, 0},
    {"\tMOVE.W\tD5,D6\n", "\tSUBQ.W\t#--1,D6\n", 0, 0, 0},
  };
  static const char *extras[] = {"_81\n", "_8123\n", "_L5\n", "\t\t\t\t; D7 <- bVar7\n", "; c\n", "\n", ".-+\n", "!\t.STK\t_999\n=\n", "?\tMOVE.L\tD0,D1\n"};
  int used = 0, pieces = 1 + (int)(next() % 12), k;
  out[0] = 0;
  for ( k = 0; k < pieces; ++k )
  {
    int script = (int)(next() % 8), step;
    for ( step = 0; step < 5 && scripts[script][step]; ++step )
    {
      const char *line = scripts[script][step];
      int cut = (int)(next() % 7);
      if ( cut == 0 )
        break;
      if ( cut == 1 )
      {
        const char *extra = extras[next() % 9];
        if ( extra[0] == '.' )
          extra = next() % 2 ? ".-+\n" : ".--\n";   /* (a compiler comment marker) */
        if ( used + (int)strlen(extra) < max )
          strcpy(out + used, extra), used += (int)strlen(extra);
      }
      if ( line[0] == '@' )
        line = next() % 2 ? "\tBNE\t_L5\n" : "\tBEQ\t_L5\n";
      if ( next() % 5 == 0 && used + 4 < max )
        strcpy(out + used, next() % 2 ? "_82" : "_L9"), used += 3;   /* (a label in front) */
      if ( used + (int)strlen(line) < max )
        strcpy(out + used, line), used += (int)strlen(line);
    }
  }
  (void)comment_end_test;
  return used;
}

int test_main(int argc, const char **argv, const char **envp) __asm__("FUN_00418282");
int test_main(int argc, const char **argv, const char **envp)
{
  static InvPeep lattice;
  static char final_text[1 << 20], member[1 << 20], again[1 << 20];
  int p, calls = 0, inverted = 0, sound = 0, checked = 0, found = 0;
  (void)envp;
  compiler_init(argv[1]);
  if ( argc > 3 && argv[2][0] == 'P' )
  {
    /* P TEXT: peep on TEXT ('|' for newlines) */
    static char input[4096];
    int k;
    for ( k = 0; argv[3][k] && k < 4095; ++k )
      input[k] = argv[3][k] == '|' ? '\n' : argv[3][k] == '~' ? '\t' : argv[3][k];
    input[k] = 0;
    internal_label_counter_test = 1;
    peeped(input, final_text, sizeof(final_text));
    lib_printf("[%s]\n", final_text);
    return 0;
  }
  if ( argc > 2 && argv[2][0] == 'S' )
  {
    /* S COUNT: synthetic inputs */
    static char input[1 << 16], normal[1 << 16];
    int count = argc > 3 ? atoi(argv[3]) : 1000, c, shown = 0, normal_differs = 0;
    for ( c = 0; c < count; ++c )
    {
      double inputs;
      int t, ok = 1, m;
      synthetic(input, sizeof(input));
      choice_seed = 99 + (unsigned int)c * 7919u;
      if ( getenv("ONLY") && c != atoi(getenv("ONLY")) )
        continue;
      internal_label_counter_test = 1;
      if ( argc > 4 )
        lib_printf("[%s]\n", input), lib_fflush_out();
      peeped(input, final_text, sizeof(final_text));
      if ( argc > 4 )
        lib_printf("peeped %d bytes at %.3f s\n", (int)strlen(final_text), now()), lib_fflush_out();
      inputs = inv_peep(final_text, &lattice);
      if ( argc > 4 )
        lib_printf("lattice %d nodes at %.3f s\n", lattice.nodes, now()), lib_fflush_out();
      if ( getenv("DUMP_POS") )
      {
        static char lines[1 << 16];
        int at = atoi(getenv("DUMP_POS")), kk, j, to;
        for ( kk = lattice.head[at]; kk >= 0; kk = lattice.node[kk].next )
        {
          const InvPeepNode *node = &lattice.node[kk];
          lib_printf("node %d flags %x counter %d log10 %g:\n", kk, node->flags, node->counter, node->count);
          for ( j = 0; j < node->edges; ++j )
          {
            const InvPeepEdge *e = &lattice.edge[node->first_edge + j];
            int m = inv_peep_edge(&lattice, node->first_edge + j, 0, lines, sizeof(lines), &to);
            lib_printf("   edge kind %d end %d to %d count %g state %d: %.80s\n", e->kind, e->end, to, e->count, e->state, m > 0 ? lines : "");
          }
        }
      }
      ++calls, inverted += inputs > -1e299;
      for ( t = 0; t < 3 && inputs > -1e299; ++t )
      {
        choice_mode = t;
        m = inv_peep_member(&lattice, choose, 0, member, sizeof(member));
        if ( argc > 4 )
          lib_printf("member %d: %d bytes at %.3f s\n", t, m, now()), lib_fflush_out();
        internal_label_counter_test = lattice.member_counter >= 0 ? lattice.member_counter : 1;
        if ( m >= 0 )
          peeped(member, again, sizeof(again));
        ++checked;
        if ( m < 0 || strcmp(again, final_text) )
        {
          if ( ok && shown < 6 )
          {
            int d = 0;
            while ( again[d] && again[d] == final_text[d] )
              ++d;
            ++shown;
            lib_printf("  synthetic %d choice %d: member peeps differently at %d\n--- member:\n%s--- its text after %d:\n%.120s\n--- the text:\n%.120s\n", c, t, d,
                       member, d, again + d, final_text + d);
          }
          ok = 0;
        }
      }
      m = normal_form(input, normal, sizeof(normal));
      if ( m >= 0 && inputs > -1e299 && along(&lattice, normal, m) )
        ++found;
      else
      {
        /* the normal form peeped: the same text (a gap of the lattice) or not (of the test's
           normal form) */
        internal_label_counter_test = 1;
        peeped(normal, again, sizeof(again));
        if ( strcmp(again, final_text) )
        {
          if ( argc > 4 && normal_differs < 2 )
          {
            int d = 0;
            while ( again[d] && again[d] == final_text[d] )
              ++d;
            lib_printf("  synthetic %d: the normal form peeps differently at %d\n--- input:\n%s--- normal form:\n%s--- its text after:\n%.150s\n--- the text after:\n%.150s\n", c, d,
                       input, normal, again + d, final_text + d);
          }
          ++normal_differs;
        }
        else if ( argc > 4 && shown < 6 )
        {
          static char lines[1 << 16];
          int j, to;
          const InvPeepNode *node = &lattice.node[along_node];
          ++shown;
          lib_printf("  synthetic %d: not along; the normal form's deepest %d at node %d (text %d, flags %x), next:\n%.200s\n--- text there:\n%.200s\n--- its edges:\n", c,
                     along_deepest, along_node, node->pos, node->flags, along_deepest >= 0 && along_deepest < line_count ? lines[along_deepest] : "", final_text + node->pos);
          if ( getenv("START") )
            for ( j = lattice.head[0]; j >= 0; j = lattice.node[j].next )
              if ( lattice.node[j].flags == 1u )
                node = &lattice.node[j];
          for ( j = 0; j < node->edges; ++j )
          {
            const InvPeepEdge *e = &lattice.edge[node->first_edge + j];
            int m = inv_peep_edge(&lattice, node->first_edge + j, 0, lines, sizeof(lines), &to);
            lib_printf("  edge kind %d at %d end %d to %d count %g state %d: %.100s\n", e->kind, e->at, e->end, to, e->count, e->state, m > 0 ? lines : "");
          }
        }
      }

      sound += ok && inputs > -1e299;
      inv_peep_free(&lattice);
    }
    lib_printf("inv_peep synthetic: %d inputs, %d inverted, %d along their lattice (%d unsplit; of the others %d with a normal form peeping differently), %d with every sampled member peeping to the same text (%d checked)\n",
               calls, inverted, found, found_unsplit, normal_differs, sound, checked);
    return 0;
  }
  for ( p = 2; p < argc; ++p )
  {
    unsigned int length;
    const unsigned char *data = records_map(argv[p], &length), *at, *next_at;
    Record r;
    if ( !data )
      continue;
    for ( at = data + 8; record_read(at, data + length, &r, &next_at); at = next_at )
    {
      double count;
      int t, ok = 1;
      if ( r.function != 0x004667cf )
        continue;
      ++calls;
      record_restore(r.before, r.before_count);
      memcpy(final_text, r.text, r.text_length), final_text[r.text_length] = 0;
      count = inv_peep(final_text, &lattice);
      inverted += count > -1e299;
      for ( t = 0; t < 4 && count > -1e299; ++t )
      {
        int m;
        choice_mode = t < 2 ? t : 2;
        m = inv_peep_member(&lattice, choose, 0, member, sizeof(member));
        record_restore(r.before, r.before_count);
        if ( lattice.member_counter >= 0 )
          internal_label_counter_test = lattice.member_counter;
        if ( m >= 0 )
          peeped(member, again, sizeof(again));
        ++checked;
        if ( m < 0 || strcmp(again, final_text) )
        {
          int d = 0;
          while ( again[d] && again[d] == final_text[d] )
            ++d;
          if ( ok )
            lib_printf("  call %u choice %d: member %d bytes, peeped again differs at %d: [%.80s] / [%.80s]\n", r.sequence, t, m, d, again + d, final_text + d);
          ok = 0;
        }
      }
      {
        /* the real input, in its normal form, along the lattice */
        static char input[1 << 20], normal[1 << 20];
        unsigned int n_in;
        const unsigned char *b = record_find(r.before, r.before_count, 3, 0, &n_in);
        int m;
        memcpy(input, b, n_in), input[n_in] = 0;
        record_restore(r.before, r.before_count);
        m = normal_form(input, normal, sizeof(normal));
        if ( m >= 0 && along(&lattice, normal, m) )
          ++found;
        else
          lib_printf("  call %u: the real input (normal form %d bytes) not along the lattice\n", r.sequence, m);
      }
      sound += ok && count > -1e299;
      lib_printf("peep call %u: %u bytes, 10^%.1f inputs (%d nodes, %d edges)%s\n", r.sequence, r.text_length, count, lattice.nodes, lattice.edges,
                 ok ? "" : " NOT SOUND");
      inv_peep_free(&lattice);
    }
  }
  lib_printf("inv_peep: %d real peep calls, %d inverted, %d real inputs (normal form) along their lattice, %d with every sampled member peeping to the same text (%d checked)\n",
             calls, inverted, found, sound, checked);
  return 0;
}
