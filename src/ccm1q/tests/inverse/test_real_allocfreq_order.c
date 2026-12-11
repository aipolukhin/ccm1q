/* inv_allocfreq_generate_order on the real allocations of a compilation (the generating direction, the allocator's
   plan: docs/stages/allocator-model-plan.md step 3).

   The truth: allocfreq 004030e1 itself.  At its entry the queue (cost_head DAT_004b7094's order) is taken; after the
   real call each binding's place (record_allocation's class +0x5c, 97 a register, value +0x58).  Each binding with its
   statements (+0x2c), owner (+0x18), type class (a variable's backend_type_class 00486135 of its type, an expression's
   node class: its preserved class +0x2c under flag 4, else backend_type_class of the node) and place as the target:
   (a) the forward's own places in its own order need no precedence (no pair but those of a register outside the
   queue, first -1); (b) with the input's `@expect allocfreq_order_swaps <n>`, for each two bindings of one type class
   whose registers differ and whose statements meet, their targets exchanged: some pair must be reported (the order
   breaks the code's places); at least n swaps.  Exit 1 on a wrong one or too few.
   Usage: test_real_allocfreq_order OPTIONS INPUT */
#include "ccm1q_raw.h"
#include "inverse.h"
extern int named_sds_main(int argc, const char **argv, const char **envp) __asm__("named_sds_main");
extern int __cdecl allocfreq_real_ao(unsigned int ignored, signed char placed) __asm__("FUN_004030e1_real");
extern SdsSourceBindingCandidate *cost_head_ao __asm__("DAT_004b7094");
extern int __cdecl bv_is_and_null_ao(const void *first, const void *second) __asm__("FUN_004112bf");
extern int __cdecl backend_type_class_ao(void *type_header) __asm__("FUN_00486135");
FILE *fopen(const char *path, const char *mode);
int fclose(FILE *stream);
char *fgets(char *buffer, int size, FILE *stream);
int write(int fd, const void *buffer, unsigned int size);
int on_exit(void (*function)(int, void *), void *argument);
void _exit(int code);

#define AO_MAX 2048
static SdsSourceBindingCandidate *order[AO_MAX];
static InvAllocBinding bindings[AO_MAX];
static InvAllocPrecedence pairs[AO_MAX];
static int calls, consistent, wrong, swaps, swaps_found, wanted_swaps = -1;

static void say(const char *text)
{
  write(2, text, (unsigned int)strlen(text));
}

/* a binding's type class as allocate_rule_register is asked for it: the variable's (alloc_register_binding at 75), the
   expression node's (alloc_expression at 22-31); -1 neither.  O(1) */
static int binding_class(SdsSourceBindingCandidate *b)
{
  SdsSourceScopeOwnerCandidate *owner = b->scope_or_alias_owner_candidate;
  const unsigned char *node;
  if ( !owner )
    return -1;
  if ( (b->cost_kind_31 & ~7) == 0x10 && (node = (const unsigned char *)owner->promotion_expression_0c) )
    return (*(const unsigned short *)(node + 8) & 4) ? (signed char)node[0x2c] : backend_type_class_ao((void *)node);
  if ( owner->source_analysis_or_payload_24 )
    return backend_type_class_ao((unsigned char *)owner->source_analysis_or_payload_24 + 0x18);
  return -1;
}

/* allocfreq: the queue taken, the real call, the checks (a) and (b).  O(n^2 x n) per call (the swaps) */
int __cdecl allocfreq_wrapper_ao(unsigned int ignored, signed char placed) __asm__("FUN_004030e1");
int __cdecl allocfreq_wrapper_ao(unsigned int ignored, signed char placed)
{
  SdsSourceBindingCandidate *b;
  int n = 0, r, k, j, m, q;
  char text[200];
  for ( b = cost_head_ao; b && n < AO_MAX; b = b->next_in_cost_order )
    order[n++] = b;
  r = allocfreq_real_ao(ignored, placed);
  ++calls;
  for ( k = 0; k < n; ++k )
  {
    const unsigned char *raw = (const unsigned char *)order[k];
    bindings[k].bits = order[k]->statement_index_bitmap_2c;
    bindings[k].owner = order[k]->scope_or_alias_owner_candidate;
    bindings[k].type_class = binding_class(order[k]);
    bindings[k].target = (order[k]->binding_flags & 0x28) || bindings[k].type_class < 0 ? -2 : raw[0x5c] == 97 ? *(const int *)(raw + 0x58) : -1;
  }
  m = inv_allocfreq_generate_order(bindings, n, pairs, AO_MAX);
  for ( k = 0, q = 0; k < m; ++k )
    q += pairs[k].first >= 0;
  if ( q )
  {
    ++wrong;
    snprintf(text, sizeof(text), "WRONG ORDER: the forward's own places need %d precedences (first %d before %d, register %d)\n", q,
             pairs[0].first, pairs[0].second, pairs[0].reg);
    say(text);
  }
  else
    ++consistent;
  for ( k = 0; wanted_swaps >= 0 && k < n; ++k )
    for ( j = k + 1; j < n; ++j )
    {
      int tk = bindings[k].target, tj = bindings[j].target, found;
      if ( tk < 0 || tj < 0 || tk == tj || bindings[k].type_class != bindings[j].type_class || bindings[k].owner == bindings[j].owner
           || !bindings[k].bits || !bindings[j].bits || bv_is_and_null_ao(bindings[k].bits, bindings[j].bits) )
        continue;
      bindings[k].target = tj, bindings[j].target = tk;
      m = inv_allocfreq_generate_order(bindings, n, pairs, AO_MAX);
      bindings[k].target = tk, bindings[j].target = tj;
      for ( found = 0, q = 0; q < m && !found; ++q )
        found = pairs[q].first >= 0;
      ++swaps, swaps_found += found;
      if ( !found )
      {
        ++wrong;
        snprintf(text, sizeof(text), "WRONG SWAP: bindings %d and %d (registers %d, %d) exchanged, no precedence reported\n", k, j, tk, tj);
        say(text);
      }
    }
  return r;
}

/* the counts at the compiler's exit.  O(1) */
static void report(int status, void *argument)
{
  char text[200];
  (void)status, (void)argument;
  snprintf(text, sizeof(text), "allocfreq order: %d calls, %d consistent; swaps %d, %d reported; %d wrong\n", calls, consistent, swaps, swaps_found,
           wrong);
  say(text);
  if ( wrong || (wanted_swaps >= 0 && swaps_found < wanted_swaps) )
    _exit(1);
}

/* the compiler on OPTIONS INPUT with the wrapper in place, the input's expectation read.  O(the compilation) */
int test_main(int argc, const char **argv, const char **envp) __asm__("FUN_00418282");
int test_main(int argc, const char **argv, const char **envp)
{
  const char *compile[3], *at;
  static char line[512];
  FILE *f = fopen(argv[2], "r");
  while ( f && fgets(line, sizeof(line), f) )
    if ( (at = strstr(line, "@expect allocfreq_order_swaps ")) )
      wanted_swaps = (int)strtol(at + 30, 0, 10);
  if ( f )
    fclose(f);
  on_exit(report, 0);
  compile[0] = "cc68000";
  compile[1] = argv[1];
  compile[2] = argv[2];
  return named_sds_main(3, compile, envp);
}
