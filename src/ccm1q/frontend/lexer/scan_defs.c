 

#include "compiler_abi.h"
extern SdsBitmapChunk *__cdecl bv_new(unsigned int bit_extent, int fill_ones);
extern unsigned int definition_set_bits;
extern void __cdecl bv_cpy(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
extern void __cdecl bv_and(unsigned int *, int *);
extern int __cdecl bv_next_set(unsigned int *, int);
extern int __cdecl free_bitmap(SdsBitmapChunk *bitmap);
extern SdsSourceRelatedRecord *__cdecl get_def_handle(unsigned int event_index);
extern int __cdecl ccm_template_error(char *Source);
extern char str_scan_defs[];
extern int __cdecl list_contains(unsigned int *, int);
extern int ccm1q_ref_membership;
extern char str_scan_defs_2[];
int __cdecl scan_defs(int item, int owner);

int __cdecl scan_defs(int item, int owner)
{
  SdsSourceRelatedRecord *definition;
  int classification;
  int outside_definitions;
  int inside_definitions;
  SdsBitmapChunk *reaching_definitions;
  unsigned int definition_index;

  if ( !*(unsigned int *)(owner + 84) )
    return 3;
  classification = 2;
  outside_definitions = 0;
  inside_definitions = 0;
  reaching_definitions = bv_new(definition_set_bits, 0);
  bv_cpy(reaching_definitions, *(const SdsBitmapChunk **)(owner + 84));
  bv_and(reaching_definitions, *(int **)(item + 32));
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
    if ( list_contains((unsigned int *)ccm1q_ref_membership, (int)definition->saved_context_value) )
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
