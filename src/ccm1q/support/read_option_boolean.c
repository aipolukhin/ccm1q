#include "compiler_abi.h"
extern char *option_true_spellings[];
extern char *option_false_spellings[];
extern int __cdecl compare_folded(unsigned char *, char *);
extern char __cdecl report_fatal_with_two_values(char *, int, int);
extern char str_requires_a_boolean_val[];
int __cdecl read_option_boolean(char *value, int letter, const char *name);

int __cdecl read_option_boolean(char *value, int letter, const char *name)
{
  if (!value || !*value || (value[0] == '1' && !value[1]))
    return 1;
  if (value[0] == '0' && !value[1])
    return 0;
  for (char **spelling = option_true_spellings; *spelling; ++spelling)
    if (!compare_folded((unsigned char *)*spelling, value))
      return 1;
  for (char **spelling = option_false_spellings; *spelling; ++spelling)
    if (!compare_folded((unsigned char *)*spelling, value))
      return 0;
  return report_fatal_with_two_values(str_requires_a_boolean_val, letter, (int)name);
}
