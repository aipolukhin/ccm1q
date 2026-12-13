/* Creates a named synthesized method thunk and appends its descriptor to the associated class group. */
#include "compiler_abi.h"
#include "nominal_record_fields.h"
#include "cxx_parse_state.h"
extern void __cdecl ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *type_header);
extern char __cdecl ccm_template_error(char *message) __attribute__((noreturn));
extern char str_mkvcthk[];
extern int *__cdecl ccm_create_internal_symbol(int *, char *Source, char, int);
extern char *const cxx_virtual_cast_thunk_name_table[5];
extern unsigned int __cdecl copy_words8(unsigned int *, const unsigned int *);
extern int ccm_new_internal_name_id();
extern int __cdecl get_compiler_list_entry(const SdsNameListBlock *block, int index, int count, int forward);
extern SdsNameListBlock *cxx_virtual_cast_thunk_groups;
extern int cxx_virtual_cast_group_count;
extern int *__cdecl allocate_derivation_table(int *, short);
extern SdsNameListBlock *__cdecl append_symbol_to_block_list(SdsSymbol *symbol, SdsNameListBlock **head);
extern SdsNameListBlock *cxx_static_objects;
extern SdsNameListBlock *cxx_static_initializers;
extern char str_mkvcthk_2[];
SdsSymbol *__cdecl cxx_create_virtual_cast_thunk(SdsTypeHeader *source, int thunk_kind, SdsSymbol *method_to_call);

SdsSymbol *__cdecl cxx_create_virtual_cast_thunk(SdsTypeHeader *source, int thunk_kind, SdsSymbol *method_to_call)
{
  SdsTypeHeader class_type;
  ccm_header_base_step(source, &class_type);
  SdsSymbol *class_record = (SdsSymbol *)struct_descriptor(&class_type);
  if ( thunk_kind <= 0 || thunk_kind > 4 )
    ccm_template_error(str_mkvcthk);

  SdsSymbol *definition;
  ccm_create_internal_symbol((int *)&definition, cxx_virtual_cast_thunk_name_table[thunk_kind], 82, 0);
  copy_words8((unsigned int *)&definition->type_header, (const unsigned int *)&class_type);
  *nominal_record_label_slot(definition) = ccm_new_internal_name_id();
  definition->flags |= 1u;

  SdsVirtualCastThunkGroup *group;
  unsigned short group_index = class_record->virtual_cast_group;
  if ( group_index )
  {
    group = (SdsVirtualCastThunkGroup *)get_compiler_list_entry(
      cxx_virtual_cast_thunk_groups, group_index - 1, cxx_virtual_cast_group_count, 0);
  }
  else
  {
    /* The original allocates eight 8-byte units and clears all 64 bytes. */
    allocate_derivation_table((int *)&group, 8);
    *group = (SdsVirtualCastThunkGroup){0};
    if ( cxx_symbol_scope_id(class_record) )
      append_symbol_to_block_list(class_record, &cxx_static_objects);
    else
      append_symbol_to_block_list(class_record, &cxx_static_initializers);
    append_symbol_to_block_list((SdsSymbol *)group, &cxx_virtual_cast_thunk_groups);
    class_record->virtual_cast_group = ++cxx_virtual_cast_group_count;
  }
  for (int index = 0; index < 4; ++index)
  {
    SdsVirtualCastThunk *entry = &group->entries[index];
    if ( !entry->kind )
    {
      entry->kind = thunk_kind;
      entry->definition = definition;
      entry->original_method = method_to_call;
      return definition;
    }
  }
  ccm_template_error(str_mkvcthk_2);
}
