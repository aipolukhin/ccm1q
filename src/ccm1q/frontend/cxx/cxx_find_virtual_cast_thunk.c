/* Looks up a synthesized constructor, destructor or copy thunk by kind in its class group. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
extern int __cdecl get_compiler_list_entry(const SdsNameListBlock *block, int index, int count, int forward);
extern SdsNameListBlock *cxx_virtual_cast_thunk_groups;
extern int cxx_virtual_cast_group_count;
SdsSymbol *__cdecl cxx_find_virtual_cast_thunk(SdsSymbol *class_record, int thunk_kind);

SdsSymbol *__cdecl cxx_find_virtual_cast_thunk(SdsSymbol *class_record, int thunk_kind)
{
  unsigned short group_index = class_record->virtual_cast_group;
  if ( !group_index )
    return 0;
  SdsVirtualCastThunkGroup *group = (SdsVirtualCastThunkGroup *)get_compiler_list_entry(
    cxx_virtual_cast_thunk_groups, group_index - 1, cxx_virtual_cast_group_count, 0);
  for (int index = 0; index < 4; ++index)
    if ( group->entries[index].kind == thunk_kind )
      return group->entries[index].definition;
  return 0;
}
