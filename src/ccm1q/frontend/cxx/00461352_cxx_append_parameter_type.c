/* 00461352 cxx_append_parameter_type (READ: IDA creates the class 96 formal parameter, copies its header and returns the updated argument size.) */
#include "ccm1q_raw.h"
extern int *__cdecl ccm_create_internal_symbol(int *, char *, char, int) __asm__("FUN_004291f5");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern int __cdecl allocate_member_offset(int *, SdsTypeHeaderCandidate *, int, void **) __asm__("FUN_004345e8");
int __cdecl cxx_append_parameter_type(SdsTypeHeaderCandidate *, char *, int) __asm__("FUN_00461352");

int __cdecl cxx_append_parameter_type(SdsTypeHeaderCandidate *parameter_type, char *name, int argument_bytes)
{
  int parameter_address;
  SdsNominalRecordCandidate *parameter = (SdsNominalRecordCandidate *)
      *ccm_create_internal_symbol(&parameter_address, name, 96, 0);
  copy_words8((_DWORD *)&parameter->type_header_18, (_DWORD *)parameter_type);
  allocate_member_offset(&argument_bytes, parameter_type, 3, nullptr);
  return argument_bytes;
}
