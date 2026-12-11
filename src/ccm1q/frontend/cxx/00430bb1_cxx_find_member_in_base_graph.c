/* 00430bb1 cxx_find_member_in_base_graph (READ: IDA. Searches the class and its bases, recording the member, base path, effective access and virtual owner. Returns -1 for no match, 0 for a unique match and 1 for ambiguity.) */
#include "ccm1q_raw.h"
extern SdsNominalRecordCandidate *__cdecl cxx_find_nested_tag(SdsNominalRecordCandidate *cursor, char lookup_mode) __asm__("FUN_004308cc");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern SdsNominalRecordCandidate *__cdecl next_base_class_record(SdsNominalRecordCandidate *record) __asm__("FUN_00430057");
extern int __cdecl cxx_class_base_relationship(int a1, SdsNominalRecordCandidate *a2) __asm__("FUN_0042fa85");
extern int cxx_conflicting_base_path __asm__("DAT_004bdc30");
struct CxxLookupPath
{
  const struct CxxLookupPath *parent;
  SdsNominalRecordCandidate *scope;
  int virtual_edge;
};

int __cdecl cxx_find_member_in_base_graph(SdsNominalRecordCandidate *scope_class, int is_virtual_edge, SdsNominalRecordCandidate **member_out, SdsTypeHeaderCandidate **path_out, int *access_out, char lookup_mode, const struct CxxLookupPath *parent_path, _DWORD *virtual_owner_out) __asm__("FUN_00430bb1");

static int __cdecl find_member_in_base_graph(
        SdsNominalRecordCandidate *scope_class,
        int is_virtual_edge,
        SdsNominalRecordCandidate **member_out,
        SdsTypeHeaderCandidate **path_out,
        int *access_out,
        char lookup_mode,
        const struct CxxLookupPath *parent_path,
        _DWORD *virtual_owner_out,
        int initial_access);

int __cdecl cxx_find_member_in_base_graph(
        SdsNominalRecordCandidate *scope_class,
        int is_virtual_edge,
        SdsNominalRecordCandidate **member_out,
        SdsTypeHeaderCandidate **path_out,
        int *access_out,
        char lookup_mode,
        const struct CxxLookupPath *parent_path,
        _DWORD *virtual_owner_out)
{
  return find_member_in_base_graph(scope_class, is_virtual_edge, member_out, path_out, access_out,
                              lookup_mode, parent_path, virtual_owner_out, 0);
}

int __cdecl cxx_lookup_unqualified_member(
    SdsNominalRecordCandidate *scope_class, SdsNominalRecordCandidate **member_out,
    SdsTypeHeaderCandidate **path_out, int *access_out, char lookup_mode, int next_token_code)
{
  _DWORD virtual_owner;
  return find_member_in_base_graph(scope_class, 0, member_out, path_out, access_out,
                                  lookup_mode, nullptr, &virtual_owner, next_token_code);
}

static int __cdecl find_member_in_base_graph(
        SdsNominalRecordCandidate *scope_class,
        int is_virtual_edge,
        SdsNominalRecordCandidate **member_out,
        SdsTypeHeaderCandidate **path_out,
        int *access_out,
        char lookup_mode,
        const struct CxxLookupPath *parent_path,
        _DWORD *virtual_owner_out,
        int initial_access)
{
  SdsNominalRecordCandidate *alias_scope;
  SdsNominalRecordCandidate *base_class;
  unsigned int is_virtual_base;
  const struct CxxLookupPath *inherited_path;
  int is_ambiguous;
  SdsNominalRecordCandidate *selected_base;
  struct CxxLookupPath scope_path = {parent_path, scope_class, is_virtual_edge};
  int child_status;
  /* In the unqualified member lookup, the original 00430fc5 can inherit
     the earlier peek_token result in [ebp-0x38]. A selected base writes
     over this value with its own access before returning. */
  int selected_access = initial_access;
  SdsNominalRecordCandidate *candidate_base;
  int propagated_ambiguity;
  int child_access;
  SdsTypeHeaderCandidate *selected_path_view;
  int selected_virtual_owner;
  SdsNominalRecordCandidate *record_view;
  SdsNominalRecordCandidate *selected_member;
  int child_virtual_owner;
  SdsNominalRecordCandidate *child_member;
  SdsNominalRecordCandidate *base_record;
  SdsTypeHeaderCandidate *selected_path;
  SdsNominalRecordCandidate *child_path;

  selected_virtual_owner = 0;
  *member_out = nullptr;
  *path_out = nullptr;
  *access_out = 0;
  *virtual_owner_out = 0;
  base_record = cxx_find_nested_tag(scope_class, lookup_mode);
  if ( base_record )
  {
    record_view = base_record;
    if ( base_record->record_class_14 == 98 && (record_view->flags_08 & 0x2000) != 0 )
    {
      *path_out = (SdsTypeHeaderCandidate *)ccm_function_descriptor(&record_view->type_header_18);
      alias_scope = (SdsNominalRecordCandidate *)ccm_function_descriptor(*path_out + 3);
      base_record = cxx_find_nested_tag(alias_scope, lookup_mode);
    }
    if ( base_record )
    {
      *member_out = base_record;
      for ( inherited_path = &scope_path; inherited_path && !inherited_path->virtual_edge; inherited_path = inherited_path->parent )
        ;
      if ( inherited_path )
        *virtual_owner_out = (_DWORD)inherited_path->scope;
      return 0;
    }
    *path_out = nullptr;
  }
  selected_path = nullptr;
  selected_member = nullptr;
  is_ambiguous = 0;
  propagated_ambiguity = 0;
  base_record = scope_class;
  while ( 1 )
  {
    base_record = next_base_class_record(base_record);
    if ( !base_record )
      break;
    is_virtual_base = (base_record->flags_08 & 0x2000000) >> 25;
    base_class = (SdsNominalRecordCandidate *)ccm_function_descriptor(&base_record->type_header_18);
    child_status = find_member_in_base_graph(base_class, is_virtual_base, &child_member, &child_path, &child_access, lookup_mode, &scope_path, &child_virtual_owner, 0);
    if ( child_status >= 0 )
    {
      if ( child_access != -1 && (base_record->flags_08 & 0x1800) != 0 )
      {
        if ( (base_record->flags_08 & 0x800) != 0 )
          child_access = -1;
        else
          child_access = 1;
      }
      if ( !child_path )
        child_path = base_record;
      if ( child_status == 1 )
      {
        is_ambiguous = 1;
        if ( !selected_member )
        {
          selected_member = child_member;
          selected_path = (SdsTypeHeaderCandidate *)child_path;
          selected_virtual_owner = child_virtual_owner;
          propagated_ambiguity = 1;
        }
        break;
      }
      if ( selected_member )
      {
        record_view = child_path;
        selected_path_view = selected_path;
        candidate_base = (SdsNominalRecordCandidate *)ccm_function_descriptor(&child_path->type_header_18);
        selected_base = (SdsNominalRecordCandidate *)ccm_function_descriptor(selected_path_view + 3);
        if ( selected_base == candidate_base )
        {
          if ( child_virtual_owner && selected_virtual_owner )
          {
            if ( selected_virtual_owner != child_virtual_owner )
            {
              is_ambiguous = 1;
              break;
            }
          }
          else
          {
            record_view = child_member;
            if ( child_member->record_class_14 == 98 && (record_view->flags_08 & 0x2000400) == 0 )
            {
              is_ambiguous = 1;
              break;
            }
          }
          if ( selected_access && child_access != -1 )
            selected_access = child_access;
        }
        else
        {
          if ( !child_virtual_owner && !selected_virtual_owner )
          {
            is_ambiguous = 1;
            break;
          }
          if ( !child_virtual_owner || !cxx_class_base_relationship(child_virtual_owner, selected_base) )
          {
            if ( !selected_virtual_owner || !cxx_class_base_relationship(selected_virtual_owner, candidate_base) )
            {
              is_ambiguous = 1;
              break;
            }
            /* Keep the dominated candidate for reporting if another base conflicts. */
            SdsTypeHeaderCandidate *previous_path = selected_path;
            SdsNominalRecordCandidate *previous_member = selected_member;
            selected_path = (SdsTypeHeaderCandidate *)child_path;
            child_path = (SdsNominalRecordCandidate *)previous_path;
            selected_member = child_member;
            child_member = previous_member;
            selected_virtual_owner = child_virtual_owner;
            selected_access = child_access;
          }
        }
      }
      else
      {
        selected_member = child_member;
        selected_path = (SdsTypeHeaderCandidate *)child_path;
        selected_access = child_access;
        selected_virtual_owner = child_virtual_owner;
      }
    }
  }
  if ( !selected_member )
    return -1;
  *member_out = selected_member;
  *path_out = selected_path;
  *access_out = selected_access;
  *virtual_owner_out = selected_virtual_owner;
  if ( is_ambiguous && !propagated_ambiguity && child_member )
    cxx_conflicting_base_path = (int)child_path;
  return is_ambiguous;
}
