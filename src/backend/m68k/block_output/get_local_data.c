#include "compiler_abi.h"
#include "flow_lists.h"
#include "ir_action_codes.h"
#include "symbol_kinds.h"

int ccm_template_error(char *source);
extern char str_get_local_data[];

void get_local_data(SdsSourceVariableAnalysis *source_analysis, unsigned int event_index,
                    signed char *location_class, unsigned int *location_value)
{
  *location_class = 0;
  for (const SdsSourceLocationRecord *record = source_analysis->location_records;
       record && record->record_class == SDS_SYMBOL_OBJECT_PIECE && record->event_position <= event_index;
       record = record->next) {
    switch (sds_location_kind(record->packed_location)) {
      case SDS_LOCATION_NO_HOME:
        *location_class = 0;
        break;
      case SDS_HOME_REGISTER:
        *location_class = SDS_SYMBOL_REGISTER_OBJECT;
        *location_value = sds_location_value(record->packed_location);
        break;
      case SDS_HOME_FRAME:
        *location_class = SDS_SYMBOL_FRAME_OBJECT;
        *location_value = sds_location_value(record->packed_location);
        break;
      default:
        ccm_template_error(str_get_local_data);
        break;
    }
  }
}
