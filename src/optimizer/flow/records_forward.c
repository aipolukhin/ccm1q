#include "compiler_abi.h"
#include "flow_lists.h"

SdsBitmapChunk *bv_new(unsigned int bit_extent, int fill_ones);
extern unsigned int definition_set_bits;
void bv_cpy(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
void bv_sub(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
void bv_or(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
void records_forward(SdsSourceFlowBlock *block)
{
  const SdsBitmapChunk *definitions = block->reaching_definitions_in;
  SdsSourceStatement *statement;

  for (statement = block->first_statement; statement; statement = statement->next) {
    if (!statement->reaching_definitions_out) {
      statement->reaching_definitions_in = bv_new(definition_set_bits, 0);
      statement->reaching_definitions_out = bv_new(definition_set_bits, 0);
    }
    bv_cpy(statement->reaching_definitions_in, definitions);
    bv_cpy(statement->reaching_definitions_out, statement->reaching_definitions_in);
    bv_sub(statement->reaching_definitions_out, statement->killed_definitions);
    bv_or(statement->reaching_definitions_out, statement->generated_definitions);
    definitions = statement->reaching_definitions_out;
  }
}
