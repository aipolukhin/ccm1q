/* 00401411 cxx_check_member_access (READ: IDA. Combines declaration and inherited access bits, then tests class and function friendship and protected access. Defers checks for function members through the slots replayed by 0040195d.) */
#include "ccm1q_raw.h"
extern int cxx_deferred_access_member __asm__("DAT_004b7078");
extern int cxx_deferred_qualified_lookup __asm__("DAT_004b7070");
extern int cxx_deferred_declaring_class __asm__("DAT_004b7084");
extern int cxx_deferred_base_path __asm__("DAT_004b708c");
extern int cxx_deferred_inherited_access __asm__("DAT_004b7088");
extern int cxx_deferred_receiver_type __asm__("DAT_004b7074");
extern SdsNodeCandidate *__cdecl backend_copy_expression_node(const void *) __asm__("FUN_00455323");
extern int cxx_deferred_static_context __asm__("DAT_004b707c");
extern int cxx_replaying_access_check __asm__("DAT_004b7080");
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c39");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
extern int __cdecl cxx_has_direct_base_record(SdsNominalRecordCandidate *, SdsNominalRecordCandidate *) __asm__("FUN_0042fb44");
extern int __cdecl cxx_indirect_base_access(int, SdsNominalRecordCandidate *) __asm__("FUN_0042fbb0");
extern int __cdecl cxx_has_friend_function(SdsNominalRecordCandidate *cursor, SdsNominalRecordCandidate *) __asm__("FUN_00401afe");
extern int current_function_symbol __asm__("DAT_004bd6a8");
extern char __cdecl report_error_with_text(char *Format, int) __asm__("FUN_0048e270");
extern char str_is_not_accessible_004a1030[] __asm__("s_'%s'_is_not_accessible_004a1030");
extern SdsNominalRecordCandidate *cxx_current_class __asm__("DAT_004bcc74");
extern int __cdecl cxx_class_base_relationship(int, SdsNominalRecordCandidate *) __asm__("FUN_0042fa85");
extern int cxx_function_record __asm__("DAT_004bdc18");
extern int __cdecl cxx_class_declares_member(SdsNominalRecordCandidate *, SdsNominalRecordCandidate *) __asm__("FUN_00401c2d");
extern char in_parameter_list __asm__("DAT_004bd24c");
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern char *__cdecl lib_strncat(char *Destination, const char *Source, size_t Count) __asm__("_strncat");
extern char *__cdecl cxx_class_name_text(SdsNominalRecordCandidate *) __asm__("FUN_0042f43f");
extern char __cdecl report_warning_with_two_texts(char *Format, int, int) __asm__("FUN_0048e330");
extern char str_is_not_accessible_004a1048[] __asm__("s_'%s::%s'_is_not_accessible_004a1048");
extern char __cdecl report_error_with_two_texts(char *Format, int, int) __asm__("FUN_0048e2d0");
extern int __cdecl cxx_has_friend_class(SdsTypeDescriptorCandidate *, SdsNominalRecordCandidate *) __asm__("FUN_00401a86");
char __cdecl cxx_check_member_access(SdsNominalRecordCandidate *member_record, int qualified_lookup, SdsNominalRecordCandidate *declaring_class, SdsTypeHeaderCandidate *base_path, int inherited_access, SdsTypeHeaderCandidate *receiver_type, int check_static_context) __asm__("FUN_00401411");

char __cdecl cxx_check_member_access(
        SdsNominalRecordCandidate *member_record,
        int qualified_lookup,
        SdsNominalRecordCandidate *declaring_class,
        SdsTypeHeaderCandidate *base_path,
        int inherited_access,
        SdsTypeHeaderCandidate *receiver_type,
        int check_static_context)
{
  char access_result;
  char *owner_name;
  int declared_access;
  char diagnose_inaccessible_non_member;
  SdsTypeHeaderCandidate adjusted_receiver_type;
  int effective_access;
  SdsNominalRecordCandidate *member_owner;
  SdsNominalRecordCandidate *receiver_class;
  SdsTypeDescriptorCandidate *receiver_descriptor;
  char member_name[256];

  diagnose_inaccessible_non_member = 0;
  if ( !cxx_replaying_access_check && member_record->record_class_14 == 98 && header_is_function(&member_record->type_header_18) )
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
  if ( (member_record->flags_08 & 0x1800) != 0 )
  {
    if ( (member_record->flags_08 & 0x800) != 0 )
      effective_access = -1;
    else
      effective_access = 1;
  }
  if ( check_static_context && qualified_lookup && member_record->record_class_14 == 98 && (member_record->flags_08 & 0x02000000) != 0 && base_path && (SdsNominalRecordCandidate *)ccm_function_descriptor(base_path + 3) == declaring_class )
  {
    receiver_type = nullptr;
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
      receiver_class = (SdsNominalRecordCandidate *)receiver_descriptor;
    }
    else
    {
      receiver_class = declaring_class;
    }
    if ( base_path )
    {
      member_owner = (SdsNominalRecordCandidate *)ccm_function_descriptor(base_path + 3);
      if ( effective_access && !cxx_has_direct_base_record((SdsNominalRecordCandidate *)base_path, receiver_class) && cxx_indirect_base_access((int)base_path, receiver_class) )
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
        if ( !cxx_current_class || (access_result = cxx_has_friend_class((SdsTypeDescriptorCandidate *)cxx_current_class, member_owner)) == 0 && (declared_access == -1 || (access_result = cxx_has_friend_class((SdsTypeDescriptorCandidate *)cxx_current_class, receiver_class)) == 0) )
        {
          if ( current_function_symbol )
          {
            access_result = cxx_has_friend_function((SdsNominalRecordCandidate *)current_function_symbol, member_owner);
            if ( access_result )
              return access_result;
            if ( declared_access != -1 )
            {
              access_result = cxx_has_friend_function((SdsNominalRecordCandidate *)current_function_symbol, receiver_class);
              if ( access_result )
                return access_result;
            }
            if ( effective_access == 1 || declared_access == 1 )
            {
              if ( !receiver_type )
              {
                if ( !cxx_current_class )
                {
                  access_result = report_error_with_text(str_is_not_accessible_004a1030, (int)member_record->name_prefix_30);
                  return access_result;
                }
                receiver_class = cxx_current_class;
              }
              if ( cxx_function_record && cxx_class_declares_member((SdsNominalRecordCandidate *)cxx_function_record, receiver_class)
                || cxx_has_friend_function((SdsNominalRecordCandidate *)current_function_symbol, receiver_class) )
              {
                access_result = cxx_class_base_relationship((int)member_owner, receiver_class);
                if ( access_result )
                  return access_result;
                access_result = member_record->record_class_14;
                if ( access_result != 98 )
                  return access_result;
                access_result = (char)(unsigned int)member_record;
                if ( (member_record->flags_08 & 0x401) != 0 )
                  return access_result;
              }
            }
          }
          else if ( !in_parameter_list && effective_access && !cxx_current_class )
          {
            access_result = member_record->record_class_14;
            if ( access_result == 116 )
              return access_result;
            if ( member_record->record_class_14 != 98 )
              diagnose_inaccessible_non_member = 1;
          }
          lib_strcpy(member_name, member_record->name_prefix_30);
          if ( !member_name[0] || member_name[0] == 126 && !member_name[1] )
            lib_strncat(member_name, member_owner->name_prefix_30, 0xFEu);
          owner_name = cxx_class_name_text(member_owner);
          if ( diagnose_inaccessible_non_member )
            access_result = report_warning_with_two_texts(str_is_not_accessible_004a1048, (int)owner_name, (int)member_name);
          else
            access_result = report_error_with_two_texts(str_is_not_accessible_004a1048, (int)owner_name, (int)member_name);
        }
      }
    }
  }
  return access_result;
}
