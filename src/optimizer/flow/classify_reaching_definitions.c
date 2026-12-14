

#include "compiler_abi.h"
#include "driver_diagnostics.h"
#include "bitmap.h"
#include "flow_lists.h"

SdsBitmapChunk *bv_new(unsigned int bit_extent, int fill_ones);
extern unsigned int definition_set_bits;
void bv_cpy(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
void free_bitmap(SdsBitmapChunk *bitmap);
SdsSourceRelatedRecord *get_def_handle(unsigned int event_index);
extern char str_scan_defs[];
extern SdsLoopRecord *current_invariant_loop;
extern char str_scan_defs_2[];
enum SdsInvariantState classify_reaching_definitions(const SdsSourceStatement *statement,
                                                       const SdsSourceScopeOwner *owner)
{
  SdsSourceRelatedRecord *definition;
  enum SdsInvariantState classification;
  int outside_definitions;
  int inside_definitions;
  SdsBitmapChunk *reaching_definitions;
  unsigned int definition_index;

  if ( !owner->related_record_mask )
    return SDS_INVARIANT_FIXED;
  classification = SDS_INVARIANT_CANDIDATE;
  outside_definitions = 0;
  inside_definitions = 0;
  reaching_definitions = bv_new(definition_set_bits, 0);
  bv_cpy(reaching_definitions, owner->related_record_mask);
  bv_and(reaching_definitions, statement->reaching_definitions_in);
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
        report_internal_error(str_scan_defs);
    }
    while ( definition->is_free );
    if ( list_contains(current_invariant_loop, definition->definition_block) )
      break;
    ++outside_definitions;
    if ( inside_definitions )
      return SDS_INVARIANT_FIXED;
  }
  if ( ++inside_definitions <= 1 && !outside_definitions )
  {
    switch ( ((const SdsInvariantWorkItem *)definition->definition_statement)->state )
    {
      case SDS_INVARIANT_UNCLASSIFIED:
        report_internal_error(str_scan_defs_2);
        goto record_conservative_classification;
      case SDS_INVARIANT_WAITING:
record_conservative_classification:
        classification = SDS_INVARIANT_WAITING;
        goto next_reaching_definition;
      case SDS_INVARIANT_FIXED:
        return SDS_INVARIANT_FIXED;
      default:
        goto next_reaching_definition;
    }
  }
  return SDS_INVARIANT_FIXED;
}
