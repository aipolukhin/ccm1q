/* Probe: after compiler_init, list the rule lists by opcode and their templates. */
#include "ccm1q_raw.h"
#include "compiler_init.h"
typedef struct InvRuleRecord InvRuleRecord;
struct InvRuleRecord
{
  unsigned int type_class_mask_00;
  unsigned char type_selector_04;
  unsigned char node_opcode_05;
  unsigned char opcode_aux_06;
  unsigned char temporary_selector_07;
  InvRuleRecord **left_rules_08;
  InvRuleRecord **right_rules_0c;
  const char *template_10;
  unsigned int unknown_14;
};
extern InvRuleRecord **rules_by_opcode[] __asm__("DAT_004bd260");
extern int lib_printf(const char *format, ...) __asm__("FID_conflict:_wprintf");
extern char *__cdecl ccm_register_text(unsigned char) __asm__("FUN_00466793");

int test_main(int argc, const char **argv, const char **envp) __asm__("FUN_00418282");
int test_main(int argc, const char **argv, const char **envp)
{
  int op, n, total = 0, r;
  InvRuleRecord **list;
  compiler_init(argv[1]);
  for ( op = 0; op < 98; ++op )
  {
    list = rules_by_opcode[op];
    if ( !list )
      continue;
    for ( n = 0; list[n]; ++n )
      ;
    total += n;
    lib_printf("opcode %d: %d rules, first template [%s]\n", op, n, list[0] && list[0]->template_10 ? list[0]->template_10 : "(null)");
  }
  lib_printf("total %d\n", total);
  for ( r = 0; r < 24; ++r )
    lib_printf("register %d text [%s]\n", r, ccm_register_text((unsigned char)r));
  return 0;
}
