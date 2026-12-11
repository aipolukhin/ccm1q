/* 0047e883 cxx_finalize_translation_unit (READ: IDA. Reports undefined static functions and emits pending virtual tables, adjustment thunks, and module initialization and destruction routines.) */
#include "ccm1q_raw.h"
#include "ir_data_actions.h"
#include "nominal_record_fields.h"
#include "cxx_parse_state.h"
extern SdsNameListBlock *cxx_referenced_static_functions __asm__("DAT_004bc470");
extern char __cdecl report_error_with_text(char *Format, int) __asm__("FUN_0048e270");
extern char str_static_function_not_defined[] __asm__("s_static_function_'%s'_not_defined_004ae8b0");
extern char cxx_finalizer_saved_flag_58b4 __asm__("DAT_004b9cd8");
extern char opt_14_copy __asm__("DAT_004b58b4");
extern char cxx_finalizer_saved_flag_58b8 __asm__("DAT_004b9ce8");
extern char opt_15_copy __asm__("DAT_004b58b8");
extern SdsNameListBlock *cxx_deferred_definitions __asm__("DAT_004bc46c");
extern void __cdecl cxx_finalize_virtual_tables(SdsNominalRecordCandidate *, int) __asm__("FUN_0048ceee");
extern SdsNameListBlock *cxx_deferred_virtual_thunks __asm__("DAT_004bc478");
extern int __cdecl cxx_emit_this_adjustment_thunk(SdsNominalRecordCandidate *) __asm__("FUN_0048074c");
extern SdsNameListBlock *__cdecl reverse_symbol_list_blocks(SdsNameListBlock *head) __asm__("FUN_0043208d");
extern SdsNameListBlock *cxx_virtual_call_classes __asm__("DAT_004b9d04");
extern int cxx_virtual_call_thunk_class __asm__("DAT_004b9cdc");
extern int __cdecl make_tagged_type(int, int) __asm__("FUN_0045528d");
extern SdsNominalRecordCandidate **__cdecl next_member_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_00486f3a");
extern int cxx_virtual_call_thunk_member __asm__("DAT_004b9ce4");
extern SdsDerivationEntryCandidate *__cdecl cxx_make_thunk_parameter_table(SdsTypeHeaderCandidate *, int, short) __asm__("FUN_0047fa02");
extern int __cdecl get_compiler_list_entry(const SdsNameListBlock *block, int index, int count, int forward) __asm__("FUN_004320d0");
extern SdsNameListBlock *cxx_virtual_call_symbols __asm__("DAT_004b9d18");
extern int cxx_virtual_call_thunk_count __asm__("DAT_004b9d08");
extern char __cdecl cxx_compile_synthesized_function(int, int, SdsNominalRecordCandidate *, SdsDerivationEntryCandidate *, int (__cdecl *)(int)) __asm__("FUN_00480aa5");
extern int __cdecl cxx_emit_virtual_call_thunk(int) __asm__("FUN_00480267");
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c39");
extern SdsNameListBlock *cxx_static_constructor_list __asm__("DAT_004bc468");
extern int *__cdecl ccm_create_internal_symbol(int *, char *Source, char, int) __asm__("FUN_004291f5");
extern char str_init[] __asm__("s_:init_004ae8d4");
extern int ccm_new_internal_name_id() __asm__("FUN_004058a7");
extern SdsDerivationEntryCandidate *__cdecl cxx_default_function_derivation_table() __asm__("FUN_0047f742");
extern int __cdecl backend_type_size_bytes(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004866cd");
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern char str_module_initializer_prefix[] __asm__("DAT_004ae8dc");
extern _BYTE *__cdecl ccm_symbol_text(int) __asm__("FUN_00454d09");
extern char *__cdecl lib_strcat(char *Destination, const char *Source) __asm__("FUN_00496ef0");
extern int __cdecl backend_type_class(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486135");
extern int __cdecl cxx_emit_module_initializers(int) __asm__("FUN_0048008b");
extern char str_exit[] __asm__("s_:exit_004ae8e0");
extern char str_module_destructor_prefix[] __asm__("DAT_004ae8e8");
extern int __cdecl cxx_emit_module_destructors(int) __asm__("FUN_00480152");
extern SdsNameListBlock *cxx_static_destructor_list __asm__("DAT_004bc464");
extern SdsNameListBlock *__cdecl cxx_emit_pending_static_objects(SdsNameListBlock **head) __asm__("FUN_0047ee0e");
extern SdsNameListBlock *cxx_static_initializers __asm__("DAT_004bc474");
extern int error_count __asm__("DAT_004b58c4");
void __cdecl cxx_finalize_translation_unit(void) __asm__("FUN_0047e883");

void __cdecl cxx_finalize_translation_unit(void)
{
  SdsNominalRecordCandidate *compiler_list_entry;
  const char *initializer_link_name;
  int initializer_type_code;
  SdsDerivationEntryCandidate *initializer_formals;
  const char *destructor_link_name;
  int destructor_type_code;
  SdsDerivationEntryCandidate *destructor_formals;
  SdsDerivationEntryCandidate *thunk_formals;
  SdsNameListBlock *static_function_block;
  SdsNameListBlock *virtual_table_block;
  SdsNameListBlock *adjustment_thunk_block;
  SdsNameListBlock *virtual_thunk_class_block;
  int initializer_type_size;
  int destructor_type_size;
  int i;
  int j;
  int k;
  int m;
  SdsNameListBlock *previous_block;
  SdsTypeHeaderCandidate type_header;
  SdsNominalRecordCandidate *member_view;
  char emitted_name[260];
  SdsNominalRecordCandidate *cursor;

  if ( cxx_referenced_static_functions )
  {
    static_function_block = cxx_referenced_static_functions;
    do
    {
      previous_block = static_function_block;
      for ( i = 0; static_function_block->count > i; ++i )
      {
        cursor = static_function_block->records[i];
        if ( cursor->record_class_14 == 1 )
          report_error_with_text(str_static_function_not_defined, (int)cursor->name_prefix_30);
      }
      static_function_block = static_function_block->next;
    }
    while ( previous_block->next );
  }
  if ( !error_count )
  {
    cxx_finalizer_saved_flag_58b4 = opt_14_copy;
    cxx_finalizer_saved_flag_58b8 = opt_15_copy;
    opt_15_copy = 1;
    opt_14_copy = 1;
    if ( cxx_deferred_definitions )
    {
      virtual_table_block = cxx_deferred_definitions;
      do
      {
        for ( j = virtual_table_block->count - 1; j >= 0; --j )
          cxx_finalize_virtual_tables(virtual_table_block->records[j], 1);
        virtual_table_block = virtual_table_block->next;
      }
      while ( virtual_table_block );
    }
    if ( cxx_deferred_virtual_thunks )
    {
      adjustment_thunk_block = cxx_deferred_virtual_thunks;
      do
      {
        for ( k = adjustment_thunk_block->count - 1; k >= 0; --k )
          cxx_emit_this_adjustment_thunk(adjustment_thunk_block->records[k]);
        adjustment_thunk_block = adjustment_thunk_block->next;
      }
      while ( adjustment_thunk_block );
    }
    if ( cxx_virtual_call_classes )
    {
      virtual_thunk_class_block = reverse_symbol_list_blocks(cxx_virtual_call_classes);
      do
      {
        for ( m = 0; virtual_thunk_class_block->count > m; ++m )
        {
          cxx_virtual_call_thunk_class = (int)virtual_thunk_class_block->records[m];
          make_tagged_type((int)&type_header, cxx_virtual_call_thunk_class);
          cursor = (SdsNominalRecordCandidate *)cxx_virtual_call_thunk_class;
          while ( 1 )
          {
            next_member_record(&cursor, &cursor);
            if ( !cursor )
              break;
            member_view = cursor;
            if ( cursor->record_class_14 != 98 )
              break;
            if ( header_is_function(&member_view->type_header_18) && (member_view->flags_06 & 1) != 0 && member_view->virtual_method_index_12 )
            {
              cxx_virtual_call_thunk_member = (int)cursor;
              thunk_formals = cxx_make_thunk_parameter_table(&type_header, 1, 1);
              compiler_list_entry = (SdsNominalRecordCandidate *)get_compiler_list_entry(
                                      cxx_virtual_call_symbols,
                                      cursor->virtual_method_index_12 - 1,
                                      cxx_virtual_call_thunk_count,
                                      0);
              cxx_compile_synthesized_function(1, 1, compiler_list_entry, thunk_formals, cxx_emit_virtual_call_thunk);
            }
          }
        }
        virtual_thunk_class_block = virtual_thunk_class_block->next;
      }
      while ( virtual_thunk_class_block );
    }
    if ( cxx_static_constructor_list )
    {
      cxx_static_constructor_list = reverse_symbol_list_blocks(cxx_static_constructor_list);
      ccm_create_internal_symbol((int *)&cursor, str_init, 82, 0);
      member_view = cursor;
      *nominal_record_label_slot(member_view) = ccm_new_internal_name_id();
      member_view->flags_08 |= 1u;
      type_header.kind_qualifiers = 1;
      type_header.derivation_count = 2;
      type_header.derivation_table = cxx_default_function_derivation_table();
      type_header.derivation_index = -4;
      initializer_type_size = backend_type_size_bytes(&type_header);
      lib_strcpy(emitted_name, str_module_initializer_prefix);
      initializer_link_name = ccm_symbol_text((int)cursor);
      lib_strcat(emitted_name, initializer_link_name);
      initializer_type_code = backend_type_class(&type_header);
      add_data_address(5, initializer_type_size, initializer_type_code, emitted_name);
      initializer_formals = cxx_default_function_derivation_table();
      cxx_compile_synthesized_function(0, 0, cursor, initializer_formals, cxx_emit_module_initializers);
    }
    if ( cxx_static_destructor_list )
    {
      ccm_create_internal_symbol((int *)&cursor, str_exit, 82, 0);
      member_view = cursor;
      *nominal_record_label_slot(member_view) = ccm_new_internal_name_id();
      member_view->flags_08 |= 1u;
      type_header.kind_qualifiers = 1;
      type_header.derivation_count = 2;
      type_header.derivation_table = cxx_default_function_derivation_table();
      type_header.derivation_index = -4;
      destructor_type_size = backend_type_size_bytes(&type_header);
      lib_strcpy(emitted_name, str_module_destructor_prefix);
      destructor_link_name = ccm_symbol_text((int)cursor);
      lib_strcat(emitted_name, destructor_link_name);
      destructor_type_code = backend_type_class(&type_header);
      add_data_address(6, destructor_type_size, destructor_type_code, emitted_name);
      destructor_formals = cxx_default_function_derivation_table();
      cxx_compile_synthesized_function(0, 0, cursor, destructor_formals, cxx_emit_module_destructors);
    }
    if ( cxx_static_initializers )
      cxx_emit_pending_static_objects(&cxx_static_initializers);
    opt_14_copy = cxx_finalizer_saved_flag_58b4;
    opt_15_copy = cxx_finalizer_saved_flag_58b8;
  }
}
