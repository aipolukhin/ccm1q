/* 004612a9 cxx_begin_function_descriptor (READ: IDA creates class 114 then writes the selected calling mode OR 1 to offset 4 and returns the descriptor.) */
#include "ccm1q_raw.h"
extern int *__cdecl ccm_create_internal_symbol(int *, char *, char, int) __asm__("FUN_004291f5");
extern int stack_top_mode(void) __asm__("FUN_004549f5");
extern char opt_3b __asm__("DAT_004be67b");
SdsFunctionDescriptorCandidate *__cdecl cxx_begin_function_descriptor(int use_scope_mode) __asm__("FUN_004612a9");

SdsFunctionDescriptorCandidate *__cdecl cxx_begin_function_descriptor(int use_scope_mode)
{
  int descriptor_address;
  ccm_create_internal_symbol(&descriptor_address, nullptr, 114, 0);
  int mode = use_scope_mode ? stack_top_mode() : opt_3b ? 2 : 0;
  SdsFunctionDescriptorCandidate *descriptor = (SdsFunctionDescriptorCandidate *)descriptor_address;
  descriptor->flags_and_argument_count_04 = mode | 1;
  return descriptor;
}
