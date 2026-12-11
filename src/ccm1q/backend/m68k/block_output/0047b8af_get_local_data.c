/* 0047b8af get_local_data (BINARY_TAG: string get_local_data) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_get_local_data[] __asm__("s_get_local_data_004ae490");
void __cdecl get_local_data(SdsSourceVariableAnalysisCandidate *source_analysis, unsigned int event_index, signed __int8 *location_class, unsigned int *location_value) __asm__("FUN_0047b8af");

void __cdecl get_local_data(
        SdsSourceVariableAnalysisCandidate *source_analysis,
        unsigned int event_index,
        signed __int8 *location_class,
        unsigned int *location_value)
{
  int location_kind; // [esp+Ch] [ebp-8h]
  _DWORD *record; // [esp+10h] [ebp-4h]

  *location_class = 0;
  for ( record = source_analysis->location_records_or_unknown_00;
        record && *((_BYTE *)record + 20) == 81 && record[11] <= event_index;
        record = (_DWORD *)*record )
  {
    location_kind = (record[1] >> 28) & 7;
    if ( location_kind )
    {
      if ( location_kind == 1 )
      {
        *location_class = 97;
        *location_value = record[1] & 0xFFFFFFF | ((record[1] & 0x8000000) == 0 ? 0 : 0xF0000000);
      }
      else if ( location_kind == 2 )
      {
        *location_class = 96;
        *location_value = record[1] & 0xFFFFFFF | ((record[1] & 0x8000000) == 0 ? 0 : 0xF0000000);
      }
      else
      {
        ccm_template_error(str_get_local_data);
      }
    }
    else
    {
      *location_class = 0;
    }
  }
}
