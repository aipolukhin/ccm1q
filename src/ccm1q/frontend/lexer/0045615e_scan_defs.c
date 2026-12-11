/* 0045615e scan_defs (BINARY_TAG: string scan_defs) */
/* IDA 0045615e. The definition scan repeats while the low byte of the event handle word at +0x14 is set. */
#include "ccm1q_raw.h"
extern SdsBitmapChunkCandidate *__cdecl bv_new(unsigned int bit_extent, int fill_ones) __asm__("FUN_00410af0");
extern unsigned int definition_set_bits __asm__("DAT_004bd664");
extern void __cdecl bv_cpy(SdsBitmapChunkCandidate *destination, const SdsBitmapChunkCandidate *source) __asm__("FUN_004113a6");
extern void __cdecl bv_and(_DWORD *, int *) __asm__("FUN_00410eb7");
extern int __cdecl bv_next_set(_DWORD *, int) __asm__("FUN_00411653");
extern int __cdecl free_bitmap(SdsBitmapChunkCandidate *bitmap) __asm__("FUN_00411636");
extern SdsEventHandleRecordCandidate *__cdecl get_def_handle(unsigned int event_index) __asm__("FUN_0044982a");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_scan_defs[] __asm__("s_scan_defs_004a7c4c");
extern int __cdecl list_contains(_DWORD *, int) __asm__("FUN_00453dc3");
extern int ccm1q_ref_004b86a8 __asm__("DAT_004b86a8");
extern char str_scan_defs_2[] __asm__("s_scan_defs-2_004a7c58");
int __cdecl scan_defs(int item, int owner) __asm__("FUN_0045615e");

int __cdecl scan_defs(int item, int owner)
{
  SdsEventHandleRecordCandidate *definition; // [esp+10h] [ebp-1Ch]
  int classification; // [esp+14h] [ebp-18h]
  int outside_definitions; // [esp+18h] [ebp-14h]
  int inside_definitions; // [esp+1Ch] [ebp-10h]
  SdsBitmapChunkCandidate *reaching_definitions; // [esp+20h] [ebp-Ch]
  unsigned int definition_index; // [esp+24h] [ebp-8h]

  if ( !*(_DWORD *)(owner + 84) )
    return 3;
  classification = 2;
  outside_definitions = 0;
  inside_definitions = 0;
  reaching_definitions = bv_new(definition_set_bits, 0);
  bv_cpy(reaching_definitions, *(const SdsBitmapChunkCandidate **)(owner + 84));
  bv_and(reaching_definitions, *(int **)(item + 32));
  definition_index = -1;
  while ( 1 )
  {
    do
    {
LABEL_3:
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
    while ( LOBYTE(definition->unknown_14) );
    if ( list_contains((_DWORD *)ccm1q_ref_004b86a8, (int)definition->owner_0c) )
      break;
    ++outside_definitions;
    if ( inside_definitions )
      return 3;
  }
  if ( ++inside_definitions <= 1 && !outside_definitions )
  {
    switch ( *((_BYTE *)definition->action_boundary_slot_10 + 72) )
    {
      case 0:
        ccm_template_error(str_scan_defs_2);
        goto LABEL_13;
      case 1:
LABEL_13:
        classification = 1;
        goto LABEL_3;
      case 3:
        return 3;
      default:
        goto LABEL_3;
    }
  }
  return 3;
}
