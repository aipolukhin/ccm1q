/* Reports undefined static functions and emits pending virtual tables, adjustment thunks, and module initialization and destruction routines. */
#include "compiler_abi.h"
#include "ir_data_actions.h"
#include "nominal_record_fields.h"
#include "cxx_parse_state.h"
#include "symbol_kinds.h"
extern SdsNameListBlock *cxx_referenced_static_functions;
extern char __cdecl report_error_with_text(char *Format, int);
extern char str_static_function_not_defined[];
extern char saved_warning_suppression;
extern char suppress_warnings;
extern char saved_info_suppression;
extern char suppress_info;
extern SdsNameListBlock *cxx_deferred_definitions;
extern void __cdecl cxx_finalize_virtual_tables(SdsSymbol *, int);
extern SdsNameListBlock *cxx_deferred_virtual_thunks;
extern int __cdecl cxx_emit_this_adjustment_thunk(SdsSymbol *);
extern SdsNameListBlock *__cdecl reverse_symbol_list_blocks(SdsNameListBlock *head);
extern SdsNameListBlock *cxx_virtual_call_classes;
extern int cxx_virtual_call_thunk_class;
extern int __cdecl make_tagged_type(int, int);
extern SdsSymbol **__cdecl next_member_record(SdsSymbol **cursor, SdsSymbol **start);
extern int cxx_virtual_call_thunk_member;
extern SdsDerivationEntry *__cdecl cxx_make_thunk_parameter_table(SdsTypeHeader *, int, short);
extern int __cdecl get_compiler_list_entry(const SdsNameListBlock *block, int index, int count, int forward);
extern SdsNameListBlock *cxx_virtual_call_symbols;
extern int cxx_virtual_call_thunk_count;
extern char __cdecl cxx_compile_synthesized_function(int, int, SdsSymbol *, SdsDerivationEntry *, int (__cdecl *)(int));
extern int __cdecl cxx_emit_virtual_call_thunk(int);
extern int __cdecl header_is_function(SdsTypeHeader *type_header);
extern SdsNameListBlock *cxx_static_constructor_list;
extern int *__cdecl ccm_create_internal_symbol(int *, char *Source, char, int);
extern char str_init[];
extern int ccm_new_internal_name_id();
extern SdsDerivationEntry *__cdecl cxx_default_function_derivation_table();
extern int __cdecl backend_type_size_bytes(SdsTypeHeader *type_header);
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
extern char str_module_initializer_prefix[];
extern unsigned char *__cdecl ccm_symbol_text(int);
extern char *__cdecl lib_strcat(char *Destination, const char *Source);
extern int __cdecl backend_type_class(SdsTypeHeader *type_header);
extern int __cdecl cxx_emit_module_initializers(int);
extern char str_exit[];
extern char str_module_destructor_prefix[];
extern int __cdecl cxx_emit_module_destructors(int);
extern SdsNameListBlock *cxx_static_destructor_list;
extern SdsNameListBlock *__cdecl cxx_emit_pending_static_objects(SdsNameListBlock **head);
extern SdsNameListBlock *cxx_static_initializers;
extern int error_count;
void __cdecl cxx_finalize_translation_unit(void);

void __cdecl cxx_finalize_translation_unit(void)
{
  SdsSymbol *compiler_list_entry;
  const char *initializer_link_name;
  int initializer_type_code;
  SdsDerivationEntry *initializer_formals;
  const char *destructor_link_name;
  int destructor_type_code;
  SdsDerivationEntry *destructor_formals;
  SdsDerivationEntry *thunk_formals;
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
  SdsTypeHeader type_header;
  SdsSymbol *member_view;
  char emitted_name[260];
  SdsSymbol *cursor;

  if ( cxx_referenced_static_functions )
  {
    static_function_block = cxx_referenced_static_functions;
    do
    {
      previous_block = static_function_block;
      for ( i = 0; static_function_block->count > i; ++i )
      {
        cursor = static_function_block->records[i];
        if ( cursor->record_class == 1 )
          report_error_with_text(str_static_function_not_defined, (int)cursor->name);
      }
      static_function_block = static_function_block->next;
    }
    while ( previous_block->next );
  }
  if ( !error_count )
  {
    saved_warning_suppression = suppress_warnings;
    saved_info_suppression = suppress_info;
    suppress_info = 1;
    suppress_warnings = 1;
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
          cursor = (SdsSymbol *)cxx_virtual_call_thunk_class;
          while ( 1 )
          {
            next_member_record(&cursor, &cursor);
            if ( !cursor )
              break;
            member_view = cursor;
            if ( cursor->record_class != SDS_SYMBOL_MEMBER )
              break;
            if ( header_is_function(&member_view->type_header) && (member_view->member_function_flags & 1) != 0 && member_view->virtual_method_index )
            {
              cxx_virtual_call_thunk_member = (int)cursor;
              thunk_formals = cxx_make_thunk_parameter_table(&type_header, 1, 1);
              compiler_list_entry = (SdsSymbol *)get_compiler_list_entry(
                                      cxx_virtual_call_symbols,
                                      cursor->virtual_method_index - 1,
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
      member_view->flags |= 1u;
      type_header.kind_qualifiers = CCM1Q_TYPE_KIND_VOID;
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
      member_view->flags |= 1u;
      type_header.kind_qualifiers = CCM1Q_TYPE_KIND_VOID;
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
    suppress_warnings = saved_warning_suppression;
    suppress_info = saved_info_suppression;
  }
}
