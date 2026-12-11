/* Probe: the rule grammar reachable from the opcode lists (operand rules through
   left_rules_08 / right_rules_0c), one line per distinct rule. */
#include "ccm1q_raw.h"
#include "compiler_init.h"
typedef struct Rule Rule;
struct Rule
{
  unsigned int type_class_mask_00;
  unsigned char type_selector_04, node_opcode_05, opcode_aux_06, temporary_selector_07;
  Rule **left_rules_08, **right_rules_0c;
  const char *template_10;
  unsigned int unknown_14;
};
extern Rule **rules_by_opcode[] __asm__("DAT_004bd260");
extern int lib_printf_raw(const char *format, ...) __asm__("FID_conflict:_wprintf");
extern FILE native_stdout __asm__("DAT_004b60a0");
extern int __cdecl lib_fflush(FILE *stream) __asm__("_fflush");
#define lib_printf(...) (lib_printf_raw(__VA_ARGS__), lib_fflush(&native_stdout))

static Rule *seen[4096];
static int seen_count;
static Rule **lists[2048];
static int list_ids;

static int list_id(Rule **list)
{
  int k;
  if ( !list )
    return -1;
  for ( k = 0; k < list_ids; ++k )
    if ( lists[k] == list )
      return k;
  lists[list_ids] = list;
  return list_ids++;
}

static void escape(const char *t, char *out)
{
  int k = 0;
  if ( !t )
  {
    out[0] = '-';
    out[1] = 0;
    return;
  }
  while ( *t && k < 200 )
  {
    if ( *t == '\t' )
      out[k++] = '\\', out[k++] = 't';
    else if ( *t == '\n' )
      out[k++] = '\\', out[k++] = 'n';
    else
      out[k++] = *t;
    ++t;
  }
  out[k] = 0;
}

static void visit_list(Rule **list);
static void visit(Rule *r)
{
  int k;
  char text[256];
  for ( k = 0; k < seen_count; ++k )
    if ( seen[k] == r )
      return;
  seen[seen_count++] = r;
  escape(r->template_10, text);
  lib_printf("rule %08x op %d aux %d tmp %d mask %08x sel %d L%d R%d [%s]\n", (unsigned int)r, r->node_opcode_05,
             r->opcode_aux_06, r->temporary_selector_07, r->type_class_mask_00, r->type_selector_04,
             list_id(r->left_rules_08), list_id(r->right_rules_0c), text);
  visit_list(r->left_rules_08);
  visit_list(r->right_rules_0c);
}

static void visit_list(Rule **list)
{
  int k;
  if ( !list )
    return;
  for ( k = 0; list[k]; ++k )
    visit(list[k]);
}

int test_main(int argc, const char **argv, const char **envp) __asm__("FUN_00418282");
int test_main(int argc, const char **argv, const char **envp)
{
  int op, k;
  compiler_init(argv[1]);
  for ( op = 0; op < 98; ++op )
    if ( rules_by_opcode[op] )
    {
      lib_printf("opcode list %d = L%d\n", op, list_id(rules_by_opcode[op]));
      visit_list(rules_by_opcode[op]);
    }
  for ( k = 0; k < list_ids; ++k )
  {
    int n;
    lib_printf("list L%d:", k);
    for ( n = 0; lists[k][n]; ++n )
      lib_printf(" %08x", (unsigned int)lists[k][n]);
    lib_printf("\n");
  }
  lib_printf("%d rules, %d lists\n", seen_count, list_ids);
  return 0;
}
