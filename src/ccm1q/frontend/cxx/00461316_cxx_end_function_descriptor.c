/* 00461316 cxx_end_function_descriptor (READ: IDA creates the class 115 terminator before updating the function descriptor argument bytes.) */
#include "ccm1q_raw.h"
extern int *__cdecl ccm_create_internal_symbol(int *, char *, char, int) __asm__("FUN_004291f5");
extern void __cdecl ccm_set_descriptor_count(SdsFunctionDescriptorCandidate *, int, const char *, int)
    __asm__("FUN_004884d7");
extern char cxx_descriptor_size_context[] __asm__("DAT_004a86d8");
void __cdecl cxx_end_function_descriptor(SdsFunctionDescriptorCandidate *, int) __asm__("FUN_00461316");

void __cdecl cxx_end_function_descriptor(SdsFunctionDescriptorCandidate *descriptor, int argument_bytes)
{
  int end_address;
  ccm_create_internal_symbol(&end_address, nullptr, 115, 0);
  ccm_set_descriptor_count(descriptor, argument_bytes, cxx_descriptor_size_context, 0);
}
