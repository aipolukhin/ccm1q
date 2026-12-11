/* 0047f2d6 cxx_find_virtual_cast_thunk (READ: IDA. Looks up a synthesized constructor, destructor or copy thunk by kind in its class group.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern int __cdecl get_compiler_list_entry(const SdsNameListBlock *block, int index, int count, int forward) __asm__("FUN_004320d0");
extern SdsNameListBlock *cxx_virtual_cast_thunk_groups __asm__("DAT_004b9d10");
extern int cxx_virtual_cast_group_count __asm__("DAT_004b9cec");
SdsNominalRecordCandidate *__cdecl cxx_find_virtual_cast_thunk(SdsNominalRecordCandidate *class_record, int thunk_kind) __asm__("FUN_0047f2d6");

SdsNominalRecordCandidate *__cdecl cxx_find_virtual_cast_thunk(SdsNominalRecordCandidate *class_record, int thunk_kind)
{
  unsigned short group_index = class_record->virtual_cast_group_12;
  if ( !group_index )
    return nullptr;
  SdsVirtualCastThunkGroup *group = (SdsVirtualCastThunkGroup *)get_compiler_list_entry(
    cxx_virtual_cast_thunk_groups, group_index - 1, cxx_virtual_cast_group_count, 0);
  for (int index = 0; index < 4; ++index)
    if ( group->entries[index].kind == thunk_kind )
      return group->entries[index].definition;
  return nullptr;
}
