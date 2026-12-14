#include "compiler_abi.h"
#include "flow_lists.h"

int set_tagged_word(int event_address, char location_kind, int location_value)
{
  int result;

  result = (unsigned int)location_value & SDS_LOCATION_VALUE_MASK |
           ((unsigned int)location_kind & SDS_LOCATION_KIND_MASK) << SDS_LOCATION_KIND_SHIFT;
  ((SdsSourceLocationRecord *)event_address)->packed_location = result;
  return result;
}
