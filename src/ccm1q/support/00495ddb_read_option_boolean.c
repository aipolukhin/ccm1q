/* 00495ddb read_option_boolean (READ: IDA 00495e1a and 00495e90 return 1, 00495e42 and 00495ee1 return 0. The caller stores the entire EAX at 00495a9a.) */
#include "ccm1q_raw.h"
extern char *option_true_spellings[] __asm__("PTR_DAT_004b6010");
extern char *option_false_spellings[] __asm__("PTR_DAT_004b6028");
extern int __cdecl compare_folded(_BYTE *, char *) __asm__("FUN_00492602");
extern char __cdecl report_fatal_with_two_values(char *, int, int) __asm__("FUN_00492590");
extern char str_requires_a_boolean_val[] __asm__("s_-%c:_'%s'_requires_a_boolean_val_004b5fe8");
int __cdecl read_option_boolean(char *value, int letter, const char *name) __asm__("FUN_00495ddb");

int __cdecl read_option_boolean(char *value, int letter, const char *name)
{
  if (!value || !*value || (value[0] == '1' && !value[1]))
    return 1;
  if (value[0] == '0' && !value[1])
    return 0;
  for (char **spelling = option_true_spellings; *spelling; ++spelling)
    if (!compare_folded((_BYTE *)*spelling, value))
      return 1;
  for (char **spelling = option_false_spellings; *spelling; ++spelling)
    if (!compare_folded((_BYTE *)*spelling, value))
      return 0;
  return report_fatal_with_two_values(str_requires_a_boolean_val, letter, (int)name);
}
