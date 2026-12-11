/* 00455ff1 uses_def_class (READ: a statement's uses classified 1/2/3 by their counted owners and scan_defs) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl scan_defs(int, int) __asm__("FUN_0045615e");
int __cdecl uses_def_class(int statement_record, int *use_list) __asm__("FUN_00455ff1");

int __cdecl uses_def_class(int statement_record, int *use_list)
{
  int scan_value; // [esp+Ch] [ebp-14h]
  int counted; // [esp+14h] [ebp-Ch]
  int def_class; // [esp+18h] [ebp-8h]

  counted = 0;
  def_class = 2;
  if ( !use_list )
    def_class = 3;
  if ( !*(_DWORD *)(statement_record + 4) && *(_BYTE *)(*(_DWORD *)(statement_record + 12) + 36) == 7 )
    return 3;
  while ( use_list )
  {
    if ( use_list[3] )
      return 3;
    if ( use_list[4] )
    {
      counted += *((unsigned __int8 *)use_list + 33);
      if ( counted > 1 || *((_BYTE *)use_list + 33) && *((_BYTE *)use_list + 32) )
        return 3;
      if ( *((_BYTE *)use_list + 32) )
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
