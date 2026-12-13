/* Map a type header and its derivation to the selector used by backend rules. */
#include "compiler_abi.h"
#include "instruction_rules.h"
extern unsigned int __cdecl backend_type_size_bytes(int);
extern unsigned int __cdecl type_alignment(int);
int __cdecl backend_query_type_selector(int selector_type);

int __cdecl backend_query_type_selector(int selector_type)
{
  int selector_size;

  selector_size = backend_type_size_bytes(selector_type);
  if ( type_alignment(selector_type) == 1 || (selector_size & 1) != 0 )
  {
    switch ( selector_size )
    {
      case 1:
        return OPERAND_SIZE_BYTE;
      case 2:
        return OPERAND_SIZE_BYTE_ALIGNED_WORD;
      case 3:
        return OPERAND_SIZE_THREE_BYTES;
      case 4:
        return OPERAND_SIZE_BYTE_ALIGNED_LONG;
      default:
        if ( selector_size > 0x10000 )
          return OPERAND_SIZE_LARGE_BYTE_ALIGNED_BLOCK;
        else
          return OPERAND_SIZE_BYTE_ALIGNED_BLOCK;
    }
  }
  else
  {
    switch ( selector_size )
    {
      case 2:
        return OPERAND_SIZE_WORD;
      case 4:
        return OPERAND_SIZE_LONG;
      case 6:
        return OPERAND_SIZE_THREE_WORDS;
      case 8:
        return OPERAND_SIZE_TWO_LONGS;
      case 10:
        return OPERAND_SIZE_FIVE_WORDS;
      case 12:
        return OPERAND_SIZE_THREE_LONGS;
      case 16:
        return OPERAND_SIZE_FOUR_LONGS;
      default:
        if ( (selector_size & 3) != 0 )
        {
          if ( selector_size > 262146 )
            return OPERAND_SIZE_LARGE_WORD_ALIGNED_BLOCK;
          else
            return OPERAND_SIZE_WORD_ALIGNED_BLOCK;
        }
        else if ( selector_size > 0x40000 )
        {
          return OPERAND_SIZE_LARGE_LONG_ALIGNED_BLOCK;
        }
        else
        {
          return OPERAND_SIZE_LONG_ALIGNED_BLOCK;
        }
    }
  }
}
