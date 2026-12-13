#include "compiler_abi.h"
extern int __cdecl ccm_template_error(char *Source);
extern char str_get_local_data[];
void __cdecl get_local_data(SdsSourceVariableAnalysis *source_analysis, unsigned int event_index, signed char *location_class, unsigned int *location_value);

void __cdecl get_local_data(
        SdsSourceVariableAnalysis *source_analysis,
        unsigned int event_index,
        signed char *location_class,
        unsigned int *location_value)
{
  int location_kind;
  unsigned int *record;

  *location_class = 0;
  for ( record = source_analysis->location_records;
        record && *((unsigned char *)record + 20) == 81 && record[11] <= event_index;
        record = (unsigned int *)*record )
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
