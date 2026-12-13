#include "compiler_abi.h"
extern SdsBitmapChunk *__cdecl bv_new(unsigned int bit_extent, int fill_ones);
extern unsigned int definition_set_bits;
extern void __cdecl bv_cpy(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
extern void __cdecl bv_sub(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
extern void __cdecl bv_or(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
unsigned int __cdecl records_forward(SdsSourceFlowBlock *block);

unsigned int __cdecl records_forward(SdsSourceFlowBlock *block)
{
  unsigned int result;
  SdsSourceStatement *statement;
  SdsSourceStatement *current_statement;
  int first_statement;

  first_statement = 1;
  result = (unsigned int)block->first_statement;
  for ( current_statement = (SdsSourceStatement *)result; current_statement; current_statement = (SdsSourceStatement *)result )
  {
    statement = current_statement;
    if ( !current_statement->reaching_definitions_out )
    {
      statement = current_statement;
      current_statement->reaching_definitions_in = bv_new(definition_set_bits, 0);
      current_statement->reaching_definitions_out = bv_new(definition_set_bits, 0);
    }
    if ( first_statement )
      bv_cpy(statement->reaching_definitions_in, block->reaching_definitions_in);
    else
      bv_cpy(statement->reaching_definitions_in, statement->previous->reaching_definitions_out);
    first_statement = 0;
    bv_cpy(statement->reaching_definitions_out, statement->reaching_definitions_in);
    bv_sub(statement->reaching_definitions_out, statement->killed_definitions);
    bv_or(statement->reaching_definitions_out, statement->generated_definitions);
    result = (unsigned int)current_statement->next;
  }
  return result;
}
