/* 004881c7 function_pointer_conversion_check (READ: backend_convert_expression_type: function-type derivations compared; argument counts merged or a conversion warning (3)) */
#include "ccm1q_raw.h"
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern int __cdecl ccm_derivation_kind(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004856d0");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern unsigned int __cdecl descriptor_argument_count(const SdsFunctionDescriptorCandidate *descriptor) __asm__("FUN_004884b0");
extern int __cdecl isfcncd(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c6a");
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern _UNKNOWN ccm1q_ref_004b4c20 __asm__("DAT_004b4c20");
extern char ccm1q_ref_004b4ab8 __asm__("DAT_004b4ab8");
extern void __cdecl ccm_set_descriptor_count(SdsFunctionDescriptorCandidate *descriptor, int requested_count, const char *diagnostic_context, int diagnostic_mode) __asm__("FUN_004884d7");
extern char ccm1q_ref_004b4c40[4] __asm__("DAT_004b4c40");
extern char ccm1q_ref_004b4c44[4] __asm__("DAT_004b4c44");
extern _UNKNOWN ccm1q_ref_004b4c48 __asm__("DAT_004b4c48");
extern char ccm1q_ref_004b4c6c[4] __asm__("DAT_004b4c6c");
extern char ccm1q_ref_004b4c70[8] __asm__("DAT_004b4c70");
int __cdecl function_pointer_conversion_check(_DWORD *target_header, _DWORD *source_header, _DWORD *warning_out) __asm__("FUN_004881c7");

int __cdecl function_pointer_conversion_check(_DWORD *target_header, _DWORD *source_header, _DWORD *warning_out)
{
  const SdsFunctionDescriptorCandidate *target_signature; // eax
  const SdsFunctionDescriptorCandidate *source_signature; // eax
  int source_has_prototype; // ebx
  SdsFunctionDescriptorCandidate *source_to_complete; // eax
  SdsFunctionDescriptorCandidate *target_to_complete; // eax
  SdsFunctionDescriptorCandidate *target_empty_signature; // eax
  SdsFunctionDescriptorCandidate *source_empty_signature; // eax
  unsigned int target_count; // [esp+14h] [ebp-28h]
  int source_kind; // [esp+18h] [ebp-24h]
  int target_kind; // [esp+1Ch] [ebp-20h]
  unsigned int source_count; // [esp+20h] [ebp-1Ch]
  int pointer_levels; // [esp+24h] [ebp-18h]
  int prototypes; // [esp+28h] [ebp-14h]
  SdsTypeHeaderCandidate target_step; // [esp+2Ch] [ebp-10h] BYREF
  SdsTypeHeaderCandidate source_step; // [esp+34h] [ebp-8h] BYREF

  copy_words8(&target_step, target_header);
  copy_words8(&source_step, source_header);
  pointer_levels = 2;
  while ( 1 )
  {
    if ( !target_step.derivation_count )
      return 0;
    target_kind = ccm_derivation_kind(&target_step);
    source_kind = ccm_derivation_kind(&source_step);
    if ( target_kind != source_kind && ((target_kind & 4) == 0 || (source_kind & 4) == 0) )
      return 0;
    if ( target_kind != 2 )
    {
      if ( target_kind == 3 )
        return 0;
      if ( pointer_levels )
        --pointer_levels;
      goto LABEL_42;
    }
    target_signature = (const SdsFunctionDescriptorCandidate *)ccm_function_descriptor(&target_step);
    target_count = descriptor_argument_count(target_signature);
    source_signature = (const SdsFunctionDescriptorCandidate *)ccm_function_descriptor(&source_step);
    source_count = descriptor_argument_count(source_signature);
    source_has_prototype = isfcncd(&source_step);
    prototypes = isfcncd(&target_step) + source_has_prototype;
    if ( !prototypes )
      return 0;
    if ( prototypes == 1 )
      break;
    if ( prototypes == 2 )
      goto LABEL_18;
LABEL_42:
    ccm_header_base_step(&target_step, &target_step);
    ccm_header_base_step(&source_step, &source_step);
  }
  if ( source_count || target_count )
  {
    if ( !pointer_levels )
      return 0;
    *warning_out = &ccm1q_ref_004b4c20;
    return 3;
  }
LABEL_18:
  if ( target_count && source_count )
  {
    if ( !pointer_levels || source_count == target_count )
    {
      return 0;
    }
    else
    {
      *warning_out = &ccm1q_ref_004b4ab8;
      return 3;
    }
  }
  else
  {
    if ( target_count )
    {
      source_to_complete = (SdsFunctionDescriptorCandidate *)ccm_function_descriptor(&source_step);
      ccm_set_descriptor_count(source_to_complete, target_count, ccm1q_ref_004b4c40, 0);
    }
    else if ( source_count )
    {
      target_to_complete = (SdsFunctionDescriptorCandidate *)ccm_function_descriptor(&target_step);
      ccm_set_descriptor_count(target_to_complete, source_count, ccm1q_ref_004b4c44, 0);
    }
    else
    {
      if ( prototypes == 2 )
      {
        *warning_out = &ccm1q_ref_004b4c48;
        return 3;
      }
      if ( isfcncd(&target_step) )
      {
        target_empty_signature = (SdsFunctionDescriptorCandidate *)ccm_function_descriptor(&target_step);
        ccm_set_descriptor_count(target_empty_signature, 0, ccm1q_ref_004b4c6c, 0);
      }
      else
      {
        source_empty_signature = (SdsFunctionDescriptorCandidate *)ccm_function_descriptor(&source_step);
        ccm_set_descriptor_count(source_empty_signature, 0, ccm1q_ref_004b4c70, 0);
      }
    }
    return 0;
  }
}
