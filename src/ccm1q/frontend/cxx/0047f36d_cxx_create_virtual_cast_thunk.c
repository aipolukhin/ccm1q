/* 0047f36d cxx_create_virtual_cast_thunk (READ: IDA. Creates a named synthesized method thunk and appends its descriptor to the associated class group.) */
#include "ccm1q_raw.h"
#include "nominal_record_fields.h"
#include "cxx_parse_state.h"
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
extern char __cdecl ccm_template_error(char *message) __asm__("FUN_0048e300") __attribute__((noreturn));
extern char str_mkvcthk[] __asm__("s_mkvcthk_004ae920");
extern int *__cdecl ccm_create_internal_symbol(int *, char *Source, char, int) __asm__("FUN_004291f5");
extern char *const cxx_virtual_cast_thunk_name_table[5] __asm__("DAT_004ae8ec");
extern _DWORD __cdecl copy_words8(_DWORD *, const _DWORD *) __asm__("FUN_004291da");
extern int ccm_new_internal_name_id() __asm__("FUN_004058a7");
extern int __cdecl get_compiler_list_entry(const SdsNameListBlock *block, int index, int count, int forward) __asm__("FUN_004320d0");
extern SdsNameListBlock *cxx_virtual_cast_thunk_groups __asm__("DAT_004b9d10");
extern int cxx_virtual_cast_group_count __asm__("DAT_004b9cec");
extern int *__cdecl allocate_derivation_table(int *, __int16) __asm__("FUN_004297e0");
extern SdsNameListBlock *__cdecl append_symbol_to_block_list(SdsNominalRecordCandidate *symbol, SdsNameListBlock **head) __asm__("FUN_00431f0b");
extern SdsNameListBlock *cxx_static_objects __asm__("DAT_004bd6a4");
extern SdsNameListBlock *cxx_static_initializers __asm__("DAT_004bc474");
extern char str_mkvcthk_004ae928[] __asm__("s_mkvcthk_004ae928");
SdsNominalRecordCandidate *__cdecl cxx_create_virtual_cast_thunk(SdsTypeHeaderCandidate *source, int thunk_kind, SdsNominalRecordCandidate *method_to_call) __asm__("FUN_0047f36d");

SdsNominalRecordCandidate *__cdecl cxx_create_virtual_cast_thunk(SdsTypeHeaderCandidate *source, int thunk_kind, SdsNominalRecordCandidate *method_to_call)
{
  SdsTypeHeaderCandidate class_type;
  ccm_header_base_step(source, &class_type);
  SdsNominalRecordCandidate *class_record = (SdsNominalRecordCandidate *)struct_descriptor(&class_type);
  if ( thunk_kind <= 0 || thunk_kind > 4 )
    ccm_template_error(str_mkvcthk);

  SdsNominalRecordCandidate *definition;
  ccm_create_internal_symbol((int *)&definition, cxx_virtual_cast_thunk_name_table[thunk_kind], 82, 0);
  copy_words8((_DWORD *)&definition->type_header_18, (const _DWORD *)&class_type);
  *nominal_record_label_slot(definition) = ccm_new_internal_name_id();
  definition->flags_08 |= 1u;

  SdsVirtualCastThunkGroup *group;
  unsigned short group_index = class_record->virtual_cast_group_12;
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
    append_symbol_to_block_list((SdsNominalRecordCandidate *)group, &cxx_virtual_cast_thunk_groups);
    class_record->virtual_cast_group_12 = ++cxx_virtual_cast_group_count;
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
  ccm_template_error(str_mkvcthk_004ae928);
}
