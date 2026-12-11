/* 0045fa70 cxx_declare_builtin_operator_new (READ: IDA 0045fa70–0045fb41 creates a function descriptor with the sizeof result type as its sole argument and registers operator new.) */
#include "ccm1q_raw.h"
extern __int16 push_numbered_scope(void) __asm__("FUN_0047b2a5");
extern SdsFunctionDescriptorCandidate *__cdecl cxx_begin_function_descriptor(int) __asm__("FUN_004612a9");
extern int __cdecl cxx_append_parameter_type(SdsTypeHeaderCandidate *, char *, int) __asm__("FUN_00461352");
extern SdsTypeHeaderCandidate *sizeof_result_type __asm__("DAT_004bd6f4");
extern char cxx_operator_new_parameter_name[] __asm__("DAT_004a8540");
extern void __cdecl cxx_end_function_descriptor(SdsFunctionDescriptorCandidate *, int) __asm__("FUN_00461316");
extern void advance_counter(void) __asm__("FUN_0047b2c6");
extern int *__cdecl allocate_derivation_table(int *, __int16) __asm__("FUN_004297e0");
extern int __cdecl set_derivation_at(int, int, int, int) __asm__("FUN_0048587c");
extern int __cdecl set_derivation(int, int, int, int) __asm__("FUN_004858ba");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern SdsTypeHeaderCandidate cxx_operator_new_type __asm__("DAT_004b8780");
extern unsigned int __cdecl mark_parameters(SdsTypeHeaderCandidate *) __asm__("FUN_0043581d");
extern char *__cdecl lib_strcpy(char *, const char *) __asm__("FUN_00496ee0");
extern char identifier_text __asm__("DAT_004be4e0");
extern char str_operator_new_004a8520[] __asm__("s_operator_new_004a8520");
extern int __cdecl declare_implicit_with_storage(SdsTypeHeaderCandidate *, int, int, char) __asm__("FUN_00434d80");
int __cdecl cxx_declare_builtin_operator_new(void) __asm__("FUN_0045fa70");

int __cdecl cxx_declare_builtin_operator_new(void)
{
  push_numbered_scope();
  SdsFunctionDescriptorCandidate *descriptor = cxx_begin_function_descriptor(0);
  int argument_bytes = cxx_append_parameter_type(sizeof_result_type, cxx_operator_new_parameter_name, 0);
  cxx_end_function_descriptor(descriptor, argument_bytes);
  advance_counter();

  SdsTypeHeaderCandidate operator_type = {1, 2, 0, nullptr};
  allocate_derivation_table((int *)&operator_type.derivation_table, 2);
  set_derivation_at((int)&operator_type, 0, 2, (int)descriptor);
  set_derivation((int)&operator_type, 1, 4, 0);
  copy_words8((_DWORD *)&cxx_operator_new_type, (_DWORD *)&operator_type);
  mark_parameters(&cxx_operator_new_type);
  lib_strcpy(&identifier_text, str_operator_new_004a8520);
  return declare_implicit_with_storage(&cxx_operator_new_type, 0, 1, 2);
}
