/* 0045e03f cxx_diagnose_virtual_member_pointer_conversion (READ: IDA. Constructs the helper declaration if needed, emits the original unsupported conversion diagnostic and returns a zero node. Both callers supply four stack slots that the original does not read.) */
#include "ccm1q_raw.h"
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern char identifier_text __asm__("DAT_004be4e0");
extern char str_cast_mptr[] __asm__("s__cast_mptr_004a8400");
extern int __cdecl ccm_find_internal_symbol(char) __asm__("FUN_0047b644");
extern __int16 push_numbered_scope() __asm__("FUN_0047b2a5");
extern int *__cdecl ccm_create_internal_symbol(int *, char *Source, char, int) __asm__("FUN_004291f5");
extern char ccm1q_ref_004a840c[4] __asm__("DAT_004a840c");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern int __cdecl allocate_member_offset(int *byte_count, SdsTypeHeaderCandidate *type_header, int allocation_mode, void **diagnostic_context) __asm__("FUN_004345e8");
extern char ccm1q_ref_004a8410[4] __asm__("DAT_004a8410");
extern char ccm1q_ref_004a8414[4] __asm__("DAT_004a8414");
extern void advance_counter() __asm__("FUN_0047b2c6");
extern int __cdecl cxx_encode_formal_byte_count(int byte_count) __asm__("FUN_004885fc");
extern int *__cdecl allocate_derivation_table(int *, __int16) __asm__("FUN_004297e0");
extern int __cdecl set_derivation_at(int, int, int, int) __asm__("FUN_0048587c");
extern SdsTypeHeaderCandidate ccm1q_ref_004b8750 __asm__("DAT_004b8750");
extern int __cdecl declare_implicit_with_storage(SdsTypeHeaderCandidate *type_header, int allow_local_redeclaration, int assign_internal_name, char storage_class) __asm__("FUN_00434d80");
extern char __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_member_pointer_conversion_not_im[] __asm__("s_member_pointer_conversion_not_im_004a8418");
extern SdsNodeCandidate *__cdecl make_int_constant(unsigned int) __asm__("FUN_0045535c");
SdsNodeCandidate *__cdecl cxx_diagnose_virtual_member_pointer_conversion(SdsNodeCandidate *temporary, SdsNominalRecordCandidate *source_class, SdsNominalRecordCandidate *target_class, SdsTypeHeaderCandidate *storage_type) __asm__("FUN_0045e03f");

SdsNodeCandidate *__cdecl cxx_diagnose_virtual_member_pointer_conversion(SdsNodeCandidate *temporary, SdsNominalRecordCandidate *source_class, SdsNominalRecordCandidate *target_class, SdsTypeHeaderCandidate *storage_type)
{

  /* The caller passes the conversion context in four slots. The original
     builds the helper declaration and reports the diagnostic without reading them. */
  (void)temporary;
  (void)source_class;
  (void)target_class;
  (void)storage_type;

  int record_size;
  int byte_count;
  SdsTypeHeaderCandidate helper_type;
  int field_record;
  int record_type;
  int helper_symbol;

  lib_strcpy(&identifier_text, str_cast_mptr);
  helper_symbol = ccm_find_internal_symbol(0);
  if ( !helper_symbol )
  {
    if ( !ccm1q_ref_004b8750.kind_qualifiers )
    {
      byte_count = 0;
      push_numbered_scope();
      ccm_create_internal_symbol(&record_type, nullptr, 114, 0);
      field_record = *ccm_create_internal_symbol(&helper_symbol, ccm1q_ref_004a840c, 96, 0);
      helper_type.kind_qualifiers = 1;
      helper_type.derivation_count = 1;
      helper_type.derivation_index = -4;
      copy_words8((_DWORD *)(field_record + 24), &helper_type);
      allocate_member_offset(&byte_count, &helper_type, 3, nullptr);
      field_record = *ccm_create_internal_symbol(&helper_symbol, ccm1q_ref_004a8410, 96, 0);
      copy_words8((_DWORD *)(field_record + 24), &helper_type);
      allocate_member_offset(&byte_count, &helper_type, 3, nullptr);
      field_record = *ccm_create_internal_symbol(&helper_symbol, ccm1q_ref_004a8414, 96, 0);
      helper_type.kind_qualifiers = 4;
      helper_type.derivation_count = 0;
      copy_words8((_DWORD *)(field_record + 24), &helper_type);
      allocate_member_offset(&byte_count, &helper_type, 3, nullptr);
      ccm_create_internal_symbol(&helper_symbol, nullptr, 115, 0);
      advance_counter();
      record_size = cxx_encode_formal_byte_count(byte_count);
      *(_DWORD *)(record_type + 4) = record_size;
      helper_type.kind_qualifiers = 1;
      helper_type.derivation_count = 1;
      helper_type.derivation_index = 0;
      allocate_derivation_table((int *)&helper_type.derivation_table, 1);
      set_derivation_at((int)&helper_type, 0, 2, record_type);
      copy_words8(&ccm1q_ref_004b8750, &helper_type);
    }
    helper_symbol = declare_implicit_with_storage(&ccm1q_ref_004b8750, 0, 1, 1);
  }
  copy_words8(&helper_type, (_DWORD *)(helper_symbol + 24));
  ccm_raw_template_message(str_member_pointer_conversion_not_im);
  return make_int_constant(0);
}
