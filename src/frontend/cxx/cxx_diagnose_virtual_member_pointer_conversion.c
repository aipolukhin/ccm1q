/* Constructs the helper declaration if needed, emits the original unsupported conversion diagnostic and returns a zero node. Both callers supply four stack slots that the original does not read. */
#include "compiler_abi.h"
#include "symbol_kinds.h"
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
extern char identifier_text;
extern char str_cast_mptr[];
extern int __cdecl ccm_find_internal_symbol(char);
extern short push_numbered_scope();
extern int *__cdecl ccm_create_internal_symbol(int *, char *Source, char, int);
extern char member_pointer_destination_argument_name[4];
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern int __cdecl allocate_member_offset(int *byte_count, SdsTypeHeader *type_header, int allocation_mode, void **diagnostic_context);
extern char member_pointer_source_argument_name[4];
extern char member_pointer_adjustment_argument_name[4];
extern void advance_counter();
extern int __cdecl cxx_encode_formal_byte_count(int byte_count);
extern int *__cdecl allocate_derivation_table(int *, short);
extern int __cdecl set_derivation_at(int, int, int, int);
extern SdsTypeHeader member_pointer_helper_function_type;
extern int __cdecl declare_implicit_with_storage(SdsTypeHeader *type_header, int allow_local_redeclaration, int assign_internal_name, char storage_class);
extern char __cdecl ccm_raw_template_message(char *Source);
extern char str_member_pointer_conversion_not_im[];
extern SdsExpression *__cdecl make_int_constant(unsigned int);
SdsExpression *__cdecl cxx_diagnose_virtual_member_pointer_conversion(SdsExpression *temporary, SdsSymbol *source_class, SdsSymbol *target_class, SdsTypeHeader *storage_type);

SdsExpression *__cdecl cxx_diagnose_virtual_member_pointer_conversion(SdsExpression *temporary, SdsSymbol *source_class, SdsSymbol *target_class, SdsTypeHeader *storage_type)
{

  /* The caller passes the conversion context in four slots. The original
     builds the helper declaration and reports the diagnostic without reading them. */
  (void)temporary;
  (void)source_class;
  (void)target_class;
  (void)storage_type;

  int record_size;
  int byte_count;
  SdsTypeHeader helper_type;
  int field_record;
  int record_type;
  int helper_symbol;

  lib_strcpy(&identifier_text, str_cast_mptr);
  helper_symbol = ccm_find_internal_symbol(0);
  if ( !helper_symbol )
  {
    if ( !member_pointer_helper_function_type.kind_qualifiers )
    {
      byte_count = 0;
      push_numbered_scope();
      ccm_create_internal_symbol(&record_type, 0, SDS_SYMBOL_FORMAL_LIST, 0);
      field_record = *ccm_create_internal_symbol(&helper_symbol, member_pointer_destination_argument_name, SDS_SYMBOL_FRAME_OBJECT, 0);
      helper_type.kind_qualifiers = CCM1Q_TYPE_KIND_VOID;
      helper_type.derivation_count = 1;
      helper_type.derivation_index = -4;
      copy_words8((unsigned int *)(field_record + 24), &helper_type);
      allocate_member_offset(&byte_count, &helper_type, 3, 0);
      field_record = *ccm_create_internal_symbol(&helper_symbol, member_pointer_source_argument_name, SDS_SYMBOL_FRAME_OBJECT, 0);
      copy_words8((unsigned int *)(field_record + 24), &helper_type);
      allocate_member_offset(&byte_count, &helper_type, 3, 0);
      field_record = *ccm_create_internal_symbol(&helper_symbol, member_pointer_adjustment_argument_name, SDS_SYMBOL_FRAME_OBJECT, 0);
      helper_type.kind_qualifiers = CCM1Q_TYPE_KIND_INT;
      helper_type.derivation_count = 0;
      copy_words8((unsigned int *)(field_record + 24), &helper_type);
      allocate_member_offset(&byte_count, &helper_type, 3, 0);
      ccm_create_internal_symbol(&helper_symbol, 0, SDS_SYMBOL_FORMAL_END, 0);
      advance_counter();
      record_size = cxx_encode_formal_byte_count(byte_count);
      *(unsigned int *)(record_type + 4) = record_size;
      helper_type.kind_qualifiers = CCM1Q_TYPE_KIND_VOID;
      helper_type.derivation_count = 1;
      helper_type.derivation_index = 0;
      allocate_derivation_table((int *)&helper_type.derivation_table, 1);
      set_derivation_at((int)&helper_type, 0, 2, record_type);
      copy_words8(&member_pointer_helper_function_type, &helper_type);
    }
    helper_symbol = declare_implicit_with_storage(&member_pointer_helper_function_type, 0, 1, 1);
  }
  copy_words8(&helper_type, (unsigned int *)(helper_symbol + 24));
  ccm_raw_template_message(str_member_pointer_conversion_not_im);
  return make_int_constant(0);
}
