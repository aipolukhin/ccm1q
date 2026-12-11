/* 00468a95 adjust_parameter_type (READ: a parameter type: void the error and int (kind 4), a function made a pointer to it (make_pointer_type), an array its derivation 0 made a pointer (set_derivation 4); C++ (opt_50) the abstract class check 0042fda1) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_invalid_void_parameter[] __asm__("s_invalid_void_parameter_004ac758");
extern BOOL __cdecl header_is_void(_BYTE *) __asm__("FUN_00485a2e");
extern int __cdecl ccm_derivation_kind(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004856d0");
extern void __cdecl make_pointer_type(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486adc");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern _DWORD __cdecl copy_type_derivations(SdsTypeHeaderCandidate *type_header, SdsTypeHeaderCandidate *, _DWORD) __asm__("FUN_00487b7f");
extern int __cdecl set_derivation(int, int, int, int) __asm__("FUN_004858ba");
extern char opt_50_dialect __asm__("DAT_004be690");
extern BOOL __cdecl cxx_is_abstract_class(SdsTypeHeaderCandidate *, int) __asm__("FUN_0042fda1");
extern char str_cannot_instantiate_abstract_clas[] __asm__("s_cannot_instantiate_abstract_clas_004a52c8");
int __cdecl adjust_parameter_type(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00468a95");

int __cdecl adjust_parameter_type(SdsTypeHeaderCandidate *type_header)
{
  int result; // eax
  int parameter_derivation; // [esp+Ch] [ebp-Ch]
  SdsTypeHeaderCandidate destination; // [esp+10h] [ebp-8h] BYREF

  if ( header_is_void(type_header) )
  {
    ccm_raw_template_message(str_invalid_void_parameter);
    type_header->kind_qualifiers = 4;
    type_header->derivation_count = 0;
  }
  parameter_derivation = ccm_derivation_kind(type_header);
  if ( parameter_derivation == 2 )
  {
    make_pointer_type(type_header, &destination);
    copy_words8(type_header, &destination);
  }
  else if ( parameter_derivation == 3 )
  {
    copy_words8(&destination, type_header);
    copy_type_derivations(&destination, type_header, 0);
    set_derivation((int)type_header, 0, 4, 0);
  }
  result = opt_50_dialect;
  if ( opt_50_dialect )
  {
    result = cxx_is_abstract_class(type_header, 0);
    if ( result )
      return ccm_raw_template_message(str_cannot_instantiate_abstract_clas);
  }
  return result;
}
