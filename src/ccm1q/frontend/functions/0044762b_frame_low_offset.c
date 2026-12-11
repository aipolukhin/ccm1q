/* 0044762b frame_low_offset (READ: lowest frame offset of a local (class 96) or of its frame pieces (class 102, kind 2)) */
#include "ccm1q_raw.h"
signed int __cdecl frame_low_offset(int **symbol_record, signed int lowest_offset) __asm__("FUN_0044762b");

signed int __cdecl frame_low_offset(int **symbol_record, signed int lowest_offset)
{
  const ccm1q_source_symbol_candidate *symbol = (const ccm1q_source_symbol_candidate *)symbol_record;
  const ccm1q_source_symbol_candidate *piece;

  if ( symbol->record_class_14 == 96 )
  {
    if ( (int)symbol->payload_04 < lowest_offset )
      return (int)symbol->payload_04;
  }
  else if ( symbol->record_class_14 == 102 )
  {
    for ( piece = symbol->next_00; piece && piece->record_class_14 == 81; piece = piece->next_00 )
    {
      unsigned int tagged_offset = piece->payload_04;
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
