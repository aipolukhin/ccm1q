/* 004085a6 bb_aopen (BINARY_TAG: string bb_aopen) */
#include "ccm1q_raw.h"
extern size_t __cdecl lib_strlen(const char *Str) __asm__("_strlen");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_bb_aopen[] __asm__("s_bb_aopen_004a187c");
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern SdsCompilerActionCandidate **__cdecl alloc_action(SdsCompilerActionCandidate **output) __asm__("FUN_0042991e");
extern _DWORD __cdecl allocate_action_bytes(unsigned int *, signed int) __asm__("FUN_00429a96");
extern int __cdecl insert_action_before_tail(_DWORD *, int, unsigned __int16) __asm__("FUN_0040878c");
extern int current_block __asm__("DAT_004bd66c");
SdsCompilerActionCandidate *__cdecl bb_aopen(char *text) __asm__("FUN_004085a6");

SdsCompilerActionCandidate *__cdecl bb_aopen(char *text)
{
  SdsCompilerActionCandidate *action; // [esp+Ch] [ebp-410h]
  signed int text_size; // [esp+10h] [ebp-40Ch]
  SdsCompilerActionCandidate *output; // [esp+14h] [ebp-408h] BYREF
  char text_copy[1028]; // [esp+18h] [ebp-404h] BYREF

  text_size = lib_strlen(text) + 1;
  if ( text_size > 1026 )
    ccm_template_error(str_bb_aopen);
  lib_strcpy(text_copy, text);
  alloc_action(&output);
  action = output;
  output->kind_15 = 6;
  allocate_action_bytes(&action->polymorphic_payload_18, text_size);
  lib_strcpy((char *)action->polymorphic_payload_18, text_copy);
  insert_action_before_tail((_DWORD *)current_block, (int)output, 0);
  return output;
}
