#include "compiler_abi.h"
#include "flow_lists.h"

void set_location_encoding(SdsSourceLocationRecord *record, char location_kind, int location_value)
{
  unsigned int encoded_location;

  encoded_location = (unsigned int)location_value & SDS_LOCATION_VALUE_MASK |
           ((unsigned int)location_kind & SDS_LOCATION_KIND_MASK) << SDS_LOCATION_KIND_SHIFT;
  record->packed_location = encoded_location;
}
