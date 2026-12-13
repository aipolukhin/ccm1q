#include "compiler_abi.h"
#include "symbol_kinds.h"
signed int __cdecl frame_low_offset(int **symbol_record, signed int lowest_offset);

signed int __cdecl frame_low_offset(int **symbol_record, signed int lowest_offset)
{
  const ccm1q_symbol_view *symbol = (const ccm1q_symbol_view *)symbol_record;
  const ccm1q_symbol_view *piece;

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
      if ( ((tagged_offset >> 28) & 7) == 2 )
      {
        /* The signed 28-bit frame displacement sits below the piece tag. */
        int offset = (int)(tagged_offset & 0x0fffffffu);
        if ( tagged_offset & 0x08000000u )
          offset -= 0x10000000;
        if ( offset < lowest_offset )
          lowest_offset = offset;
      }
    }
  }
  return lowest_offset;
}
