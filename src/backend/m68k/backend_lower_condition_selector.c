/* Map the condition selector to a target predicate and report any auxiliary
 * requirement through the output slot. */
#include "compiler_abi.h"
extern int __cdecl ccm1q_table_failure(char *Format, int);
extern char str_cmpcc[];
extern char float_rules_flag;
int __cdecl backend_lower_condition_selector(int condition_code, signed char type_class, int *auxiliary_output);

int __cdecl backend_lower_condition_selector(int condition_code, signed char type_class, int *auxiliary_output)
{
  int result;

  *auxiliary_output = 0;
  if ( float_rules_flag && ((1 << type_class) & 0x300) != 0 )
  {
    switch ( condition_code )
    {
      case 'V':
        result = 13;
        break;
      case 'W':
        result = 14;
        break;
      case 'X':
        result = 19;
        break;
      case 'Y':
        result = 15;
        break;
      case 'Z':
        result = 21;
        break;
      case '[':
        result = 17;
        break;
      default:
        goto report_invalid_condition;
    }
  }
  else
  {
    switch ( condition_code )
    {
      case 'V':
        result = 1;
        break;
      case 'W':
        result = 2;
        break;
      case 'X':
        if ( ((1 << type_class) & 0x300CA8) != 0 )
          result = 7;
        else
          result = 3;
        break;
      case 'Y':
        if ( ((1 << type_class) & 0x300CA8) != 0 )
          result = 9;
        else
          result = 5;
        break;
      case 'Z':
        if ( ((1 << type_class) & 0x300CA8) != 0 )
          result = 10;
        else
          result = 6;
        break;
      case '[':
        if ( ((1 << type_class) & 0x300CA8) != 0 )
          result = 8;
        else
          result = 4;
        break;
      default:
report_invalid_condition:
        result = ccm1q_table_failure(str_cmpcc, condition_code);
        break;
    }
  }
  return result;
}
