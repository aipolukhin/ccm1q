#include "compiler_abi.h"
#include "symbol_kinds.h"
extern int *__cdecl ccm_create_internal_symbol(int *, char *, char, int);
extern void __cdecl ccm_set_descriptor_count(SdsFunctionDescriptor *, int, const char *, int)
;
extern char cxx_descriptor_size_context[];
void __cdecl cxx_end_function_descriptor(SdsFunctionDescriptor *, int);

void __cdecl cxx_end_function_descriptor(SdsFunctionDescriptor *descriptor, int argument_bytes)
{
  int end_address;
  ccm_create_internal_symbol(&end_address, 0, SDS_SYMBOL_FORMAL_END, 0);
  ccm_set_descriptor_count(descriptor, argument_bytes, cxx_descriptor_size_context, 0);
}
