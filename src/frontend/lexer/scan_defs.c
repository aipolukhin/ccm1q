

#include "compiler_abi.h"
#include "flow_lists.h"

SdsBitmapChunk *bv_new(unsigned int bit_extent, int fill_ones);
extern unsigned int definition_set_bits;
void bv_cpy(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
void bv_and(unsigned int *, int *);
int bv_next_set(unsigned int *, int);
int free_bitmap(SdsBitmapChunk *bitmap);
SdsSourceRelatedRecord *get_def_handle(unsigned int event_index);
int ccm_template_error(char *Source);
extern char str_scan_defs[];
extern SdsLoopRecord *current_invariant_loop;
extern char str_scan_defs_2[];
int scan_defs(int item, int owner)
{
  SdsSourceRelatedRecord *definition;
  int classification;
  int outside_definitions;
  int inside_definitions;
  SdsBitmapChunk *reaching_definitions;
  unsigned int definition_index;

  if ( !((const SdsSourceScopeOwner *)owner)->related_record_mask )
    return 3;
  classification = 2;
  outside_definitions = 0;
  inside_definitions = 0;
  reaching_definitions = bv_new(definition_set_bits, 0);
  bv_cpy(reaching_definitions, ((const SdsSourceScopeOwner *)owner)->related_record_mask);
  bv_and(reaching_definitions, (int *)((const SdsSourceStatement *)item)->reaching_definitions_in);
  definition_index = -1;
  while ( 1 )
  {
    do
    {
next_reaching_definition:
      definition_index = bv_next_set(reaching_definitions, definition_index + 1);
      if ( definition_index == -1 )
      {
        free_bitmap(reaching_definitions);
        return classification;
      }
      definition = get_def_handle(definition_index);
      if ( !definition )
        ccm_template_error(str_scan_defs);
    }
    while ( definition->is_free );
    if ( list_contains(current_invariant_loop, (const SdsSourceFlowBlock *)definition->saved_context_value) )
      break;
    ++outside_definitions;
    if ( inside_definitions )
      return 3;
  }
  if ( ++inside_definitions <= 1 && !outside_definitions )
  {
    switch ( *((unsigned char *)definition->current_context + 72) )
    {
      case 0:
        ccm_template_error(str_scan_defs_2);
        goto record_conservative_classification;
      case 1:
record_conservative_classification:
        classification = 1;
        goto next_reaching_definition;
      case 3:
        return 3;
      default:
        goto next_reaching_definition;
    }
  }
  return 3;
}
