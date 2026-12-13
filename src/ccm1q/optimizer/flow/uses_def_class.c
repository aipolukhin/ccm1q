#include "compiler_abi.h"
extern unsigned int __cdecl scan_defs(int, int);
int __cdecl uses_def_class(int statement_record, int *use_list);

int __cdecl uses_def_class(int statement_record, int *use_list)
{
  int scan_value;
  int counted;
  int def_class;

  counted = 0;
  def_class = 2;
  if ( !use_list )
    def_class = 3;
  if ( !*(unsigned int *)(statement_record + 4) && *(unsigned char *)(*(unsigned int *)(statement_record + 12) + 36) == 7 )
    return 3;
  while ( use_list )
  {
    if ( use_list[3] )
      return 3;
    if ( use_list[4] )
    {
      counted += *((unsigned char *)use_list + 33);
      if ( counted > 1 || *((unsigned char *)use_list + 33) && *((unsigned char *)use_list + 32) )
        return 3;
      if ( *((unsigned char *)use_list + 32) )
      {
        scan_value = scan_defs(statement_record, use_list[4]);
        if ( scan_value == 1 )
        {
          def_class = 1;
        }
        else if ( scan_value == 3 )
        {
          return 3;
        }
      }
    }
    use_list = (int *)*use_list;
  }
  if ( counted )
    return def_class;
  else
    return 3;
}
