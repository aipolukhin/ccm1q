#include "compiler_abi.h"
#include "symbol_kinds.h"
#include "flow_lists.h"
#include "ir_action_codes.h"

int frame_low_offset(const SdsSymbol *symbol, int lowest_offset)
{
  const SdsSymbol *piece;

  if ( symbol->record_class == SDS_SYMBOL_FRAME_OBJECT )
  {
    if ( (int)symbol->payload < lowest_offset )
      return (int)symbol->payload;
  }
  else if ( symbol->record_class == SDS_SYMBOL_SPLIT_OBJECT )
  {
    for ( piece = symbol->next; piece && piece->record_class == SDS_SYMBOL_OBJECT_PIECE; piece = piece->next )
    {
      unsigned int tagged_offset = piece->payload;
      if (sds_location_kind(tagged_offset) == SDS_HOME_FRAME)
      {
        int offset = (int)sds_location_value(tagged_offset);
        if ( offset < lowest_offset )
          lowest_offset = offset;
      }
    }
  }
  return lowest_offset;
}
