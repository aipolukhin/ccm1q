#include "compiler_abi.h"
#include "symbol_kinds.h"
extern int cxx_deferred_access_member;
extern int cxx_deferred_qualified_lookup;
extern int cxx_deferred_declaring_class;
extern int cxx_deferred_base_path;
extern int cxx_deferred_inherited_access;
extern int cxx_deferred_receiver_type;
extern SdsExpression *__cdecl backend_copy_expression_node(const void *);
extern int cxx_deferred_static_context;
extern int cxx_replaying_access_check;
extern int __cdecl header_is_function(SdsTypeHeader *type_header);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern void __cdecl ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *type_header);
extern int __cdecl cxx_has_direct_base_record(SdsSymbol *, SdsSymbol *);
extern int __cdecl cxx_indirect_base_access(int, SdsSymbol *);
extern int __cdecl cxx_has_friend_function(SdsSymbol *cursor, SdsSymbol *);
extern int current_function_symbol;
extern char __cdecl report_error_with_text(char *Format, int);
extern char str_is_not_accessible[];
extern SdsSymbol *cxx_current_class;
extern int __cdecl cxx_class_base_relationship(int, SdsSymbol *);
extern int cxx_function_record;
extern int __cdecl cxx_class_declares_member(SdsSymbol *, SdsSymbol *);
extern char in_parameter_list;
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
extern char *__cdecl lib_strncat(char *Destination, const char *Source, size_t Count);
extern char *__cdecl cxx_class_name_text(SdsSymbol *);
extern char __cdecl report_warning_with_two_texts(char *Format, int, int);
extern char str_is_not_accessible_3[];
extern char __cdecl report_error_with_two_texts(char *Format, int, int);
extern int __cdecl cxx_has_friend_class(SdsTypeDescriptor *, SdsSymbol *);
char __cdecl cxx_check_member_access(SdsSymbol *member_record, int qualified_lookup, SdsSymbol *declaring_class, SdsTypeHeader *base_path, int inherited_access, SdsTypeHeader *receiver_type, int check_static_context);

char __cdecl cxx_check_member_access(
        SdsSymbol *member_record,
        int qualified_lookup,
        SdsSymbol *declaring_class,
        SdsTypeHeader *base_path,
        int inherited_access,
        SdsTypeHeader *receiver_type,
        int check_static_context)
{
  char access_result;
  char *owner_name;
  int declared_access;
  char diagnose_inaccessible_non_member;
  SdsTypeHeader adjusted_receiver_type;
  int effective_access;
  SdsSymbol *member_owner;
  SdsSymbol *receiver_class;
  SdsTypeDescriptor *receiver_descriptor;
  char member_name[256];

  diagnose_inaccessible_non_member = 0;
  if ( !cxx_replaying_access_check && member_record->record_class == SDS_SYMBOL_MEMBER && header_is_function(&member_record->type_header) )
  {
    cxx_deferred_access_member = (int)member_record;
    cxx_deferred_qualified_lookup = qualified_lookup;
    cxx_deferred_declaring_class = (int)declaring_class;
    cxx_deferred_base_path = (int)base_path;
    cxx_deferred_inherited_access = inherited_access;
    if ( receiver_type )
      cxx_deferred_receiver_type = (int)backend_copy_expression_node(receiver_type);
    else
      cxx_deferred_receiver_type = 0;
    cxx_deferred_static_context = check_static_context;
    access_result = check_static_context;
    return access_result;
  }
  effective_access = 0;
  if ( (member_record->flags & 0x1800) != 0 )
  {
    if ( (member_record->flags & 0x800) != 0 )
      effective_access = -1;
    else
      effective_access = 1;
  }
  if ( check_static_context && qualified_lookup && member_record->record_class == SDS_SYMBOL_MEMBER && (member_record->flags & 0x02000000) != 0 && base_path && (SdsSymbol *)ccm_function_descriptor(base_path + 3) == declaring_class )
  {
    receiver_type = 0;
    inherited_access = 0;
  }
  access_result = effective_access;
  declared_access = effective_access;
  if ( inherited_access && effective_access != -1 )
  {
    access_result = inherited_access;
    effective_access = inherited_access;
  }
  if ( effective_access )
  {
    if ( receiver_type )
    {
      ccm_header_base_step(receiver_type, &adjusted_receiver_type);
      receiver_descriptor = struct_descriptor(&adjusted_receiver_type);
      receiver_class = (SdsSymbol *)receiver_descriptor;
    }
    else
    {
      receiver_class = declaring_class;
    }
    if ( base_path )
    {
      member_owner = (SdsSymbol *)ccm_function_descriptor(base_path + 3);
      if ( effective_access && !cxx_has_direct_base_record((SdsSymbol *)base_path, receiver_class) && cxx_indirect_base_access((int)base_path, receiver_class) )
        declared_access = effective_access;
    }
    else
    {
      member_owner = receiver_class;
    }
    access_result = (char)(unsigned int)member_owner;
    if ( cxx_current_class != member_owner )
    {
      if ( declared_access == -1 || (access_result = (char)(unsigned int)receiver_class, cxx_current_class != receiver_class) )
      {
        if ( !cxx_current_class || (access_result = cxx_has_friend_class((SdsTypeDescriptor *)cxx_current_class, member_owner)) == 0 && (declared_access == -1 || (access_result = cxx_has_friend_class((SdsTypeDescriptor *)cxx_current_class, receiver_class)) == 0) )
        {
          if ( current_function_symbol )
          {
            access_result = cxx_has_friend_function((SdsSymbol *)current_function_symbol, member_owner);
            if ( access_result )
              return access_result;
            if ( declared_access != -1 )
            {
              access_result = cxx_has_friend_function((SdsSymbol *)current_function_symbol, receiver_class);
              if ( access_result )
                return access_result;
            }
            if ( effective_access == 1 || declared_access == 1 )
            {
              if ( !receiver_type )
              {
                if ( !cxx_current_class )
                {
                  access_result = report_error_with_text(str_is_not_accessible, (int)member_record->name);
                  return access_result;
                }
                receiver_class = cxx_current_class;
              }
              if ( cxx_function_record && cxx_class_declares_member((SdsSymbol *)cxx_function_record, receiver_class)
                || cxx_has_friend_function((SdsSymbol *)current_function_symbol, receiver_class) )
              {
                access_result = cxx_class_base_relationship((int)member_owner, receiver_class);
                if ( access_result )
                  return access_result;
                access_result = member_record->record_class;
                if ( access_result != 98 )
                  return access_result;
                access_result = (char)(unsigned int)member_record;
                if ( (member_record->flags & 0x401) != 0 )
                  return access_result;
              }
            }
          }
          else if ( !in_parameter_list && effective_access && !cxx_current_class )
          {
            access_result = member_record->record_class;
            if ( access_result == 116 )
              return access_result;
            if ( member_record->record_class != SDS_SYMBOL_MEMBER )
              diagnose_inaccessible_non_member = 1;
          }
          lib_strcpy(member_name, member_record->name);
          if ( !member_name[0] || member_name[0] == 126 && !member_name[1] )
            lib_strncat(member_name, member_owner->name, 0xFEu);
          owner_name = cxx_class_name_text(member_owner);
          if ( diagnose_inaccessible_non_member )
            access_result = report_warning_with_two_texts(str_is_not_accessible_3, (int)owner_name, (int)member_name);
          else
            access_result = report_error_with_two_texts(str_is_not_accessible_3, (int)owner_name, (int)member_name);
        }
      }
    }
  }
  return access_result;
}
