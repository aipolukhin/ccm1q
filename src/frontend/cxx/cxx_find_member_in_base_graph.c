/* Searches the class and its bases, recording the member, base path, effective access and virtual owner. Returns -1 for no match, 0 for a unique match and 1 for ambiguity. */
#include "compiler_abi.h"
#include "symbol_kinds.h"
extern SdsSymbol *__cdecl cxx_find_nested_tag(SdsSymbol *cursor, char lookup_mode);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern SdsSymbol *__cdecl next_base_class_record(SdsSymbol *record);
extern int __cdecl cxx_class_base_relationship(int, SdsSymbol *);
extern int cxx_conflicting_base_path;
struct CxxLookupPath
{
  const struct CxxLookupPath *parent;
  SdsSymbol *scope;
  int virtual_edge;
};

int __cdecl cxx_find_member_in_base_graph(SdsSymbol *scope_class, int is_virtual_edge, SdsSymbol **member_out, SdsTypeHeader **path_out, int *access_out, char lookup_mode, const struct CxxLookupPath *parent_path, unsigned int *virtual_owner_out);

static int __cdecl find_member_in_base_graph(
        SdsSymbol *scope_class,
        int is_virtual_edge,
        SdsSymbol **member_out,
        SdsTypeHeader **path_out,
        int *access_out,
        char lookup_mode,
        const struct CxxLookupPath *parent_path,
        unsigned int *virtual_owner_out,
        int initial_access);

int __cdecl cxx_find_member_in_base_graph(
        SdsSymbol *scope_class,
        int is_virtual_edge,
        SdsSymbol **member_out,
        SdsTypeHeader **path_out,
        int *access_out,
        char lookup_mode,
        const struct CxxLookupPath *parent_path,
        unsigned int *virtual_owner_out)
{
  return find_member_in_base_graph(scope_class, is_virtual_edge, member_out, path_out, access_out,
                              lookup_mode, parent_path, virtual_owner_out, 0);
}

int __cdecl cxx_lookup_unqualified_member(
    SdsSymbol *scope_class, SdsSymbol **member_out,
    SdsTypeHeader **path_out, int *access_out, char lookup_mode, int next_token_code)
{
  unsigned int virtual_owner;
  return find_member_in_base_graph(scope_class, 0, member_out, path_out, access_out,
                                  lookup_mode, 0, &virtual_owner, next_token_code);
}

static int __cdecl find_member_in_base_graph(
        SdsSymbol *scope_class,
        int is_virtual_edge,
        SdsSymbol **member_out,
        SdsTypeHeader **path_out,
        int *access_out,
        char lookup_mode,
        const struct CxxLookupPath *parent_path,
        unsigned int *virtual_owner_out,
        int initial_access)
{
  SdsSymbol *alias_scope;
  SdsSymbol *base_class;
  unsigned int is_virtual_base;
  const struct CxxLookupPath *inherited_path;
  int is_ambiguous;
  SdsSymbol *selected_base;
  struct CxxLookupPath scope_path = {parent_path, scope_class, is_virtual_edge};
  int child_status;
   


  int selected_access = initial_access;
  SdsSymbol *candidate_base;
  int propagated_ambiguity;
  int child_access;
  SdsTypeHeader *selected_path_view;
  int selected_virtual_owner;
  SdsSymbol *record_view;
  SdsSymbol *selected_member;
  int child_virtual_owner;
  SdsSymbol *child_member;
  SdsSymbol *base_record;
  SdsTypeHeader *selected_path;
  SdsSymbol *child_path;

  selected_virtual_owner = 0;
  *member_out = 0;
  *path_out = 0;
  *access_out = 0;
  *virtual_owner_out = 0;
  base_record = cxx_find_nested_tag(scope_class, lookup_mode);
  if ( base_record )
  {
    record_view = base_record;
    if ( base_record->record_class == SDS_SYMBOL_MEMBER && (record_view->flags & 0x2000) != 0 )
    {
      *path_out = (SdsTypeHeader *)ccm_function_descriptor(&record_view->type_header);
      alias_scope = (SdsSymbol *)ccm_function_descriptor(*path_out + 3);
      base_record = cxx_find_nested_tag(alias_scope, lookup_mode);
    }
    if ( base_record )
    {
      *member_out = base_record;
      for ( inherited_path = &scope_path; inherited_path && !inherited_path->virtual_edge; inherited_path = inherited_path->parent )
        ;
      if ( inherited_path )
        *virtual_owner_out = (unsigned int)inherited_path->scope;
      return 0;
    }
    *path_out = 0;
  }
  selected_path = 0;
  selected_member = 0;
  is_ambiguous = 0;
  propagated_ambiguity = 0;
  base_record = scope_class;
  while ( 1 )
  {
    base_record = next_base_class_record(base_record);
    if ( !base_record )
      break;
    is_virtual_base = (base_record->flags & 0x2000000) >> 25;
    base_class = (SdsSymbol *)ccm_function_descriptor(&base_record->type_header);
    child_status = find_member_in_base_graph(base_class, is_virtual_base, &child_member, &child_path, &child_access, lookup_mode, &scope_path, &child_virtual_owner, 0);
    if ( child_status >= 0 )
    {
      if ( child_access != -1 && (base_record->flags & 0x1800) != 0 )
      {
        if ( (base_record->flags & 0x800) != 0 )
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
          selected_path = (SdsTypeHeader *)child_path;
          selected_virtual_owner = child_virtual_owner;
          propagated_ambiguity = 1;
        }
        break;
      }
      if ( selected_member )
      {
        record_view = child_path;
        selected_path_view = selected_path;
        candidate_base = (SdsSymbol *)ccm_function_descriptor(&child_path->type_header);
        selected_base = (SdsSymbol *)ccm_function_descriptor(selected_path_view + 3);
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
            if ( child_member->record_class == SDS_SYMBOL_MEMBER && (record_view->flags & 0x2000400) == 0 )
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
            SdsTypeHeader *previous_path = selected_path;
            SdsSymbol *previous_member = selected_member;
            selected_path = (SdsTypeHeader *)child_path;
            child_path = (SdsSymbol *)previous_path;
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
        selected_path = (SdsTypeHeader *)child_path;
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
