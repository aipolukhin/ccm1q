/* 0041ceb1 cxx_declare_nested_type (READ: IDA checks pending class references for redefinitions of a nested type or member. Enum declarations check each enumerator up to class 121.) */
#include "ccm1q_raw.h"
extern SdsNominalRecordCandidate *cxx_current_class __asm__("DAT_004bcc74");
extern void *cxx_pending_names __asm__("DAT_004bcc88");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *) __asm__("FUN_00486495");
extern char *__cdecl lib_strcpy(char *, const char *) __asm__("FUN_00496ee0");
extern char identifier_text __asm__("DAT_004be4e0");
extern SdsNominalRecordCandidate *__cdecl find_identifier_in_record_list(const void *) __asm__("FUN_00431e23");
extern char __cdecl report_error_with_text(char *, int) __asm__("FUN_0048e270");
extern char str_redefined_after_use_in_clas[] __asm__("s_'%s'_redefined_after_use_in_clas_004a40b8");
void __cdecl cxx_declare_nested_type(SdsTypeHeaderCandidate *, int) __asm__("FUN_0041ceb1");

static int conflicts_with_pending_nested_name(const SdsNominalRecordCandidate *);

void __cdecl cxx_declare_nested_type(SdsTypeHeaderCandidate *type_header, int declaration_mode)
{
  if (!cxx_current_class)
    return;

  if (!declaration_mode)
  {
    SdsNominalRecordCandidate *tag = (SdsNominalRecordCandidate *)struct_descriptor(type_header);
    lib_strcpy(&identifier_text, tag->name_prefix_30);
  }
  SdsNominalRecordCandidate *previous = find_identifier_in_record_list(cxx_pending_names);
  if (previous && (declaration_mode != 1 || conflicts_with_pending_nested_name(previous)))
    goto conflict;

  if (!declaration_mode && (type_header->kind_qualifiers & 0xf) == 9)
  {
    SdsNominalRecordCandidate *tag = (SdsNominalRecordCandidate *)struct_descriptor(type_header);
    for (SdsNominalRecordCandidate *member = tag->next; member && member->record_class_14 != 'y';
         member = member->next)
    {
      lib_strcpy(&identifier_text, member->name_prefix_30);
      previous = find_identifier_in_record_list(cxx_pending_names);
      if (previous && conflicts_with_pending_nested_name(previous))
        goto conflict;
    }
  }
  return;

conflict:
  report_error_with_text(str_redefined_after_use_in_clas, (int)&identifier_text);
}

static int conflicts_with_pending_nested_name(const SdsNominalRecordCandidate *record)
{
  unsigned int kind = record->type_header_18.kind_qualifiers & 0xf;
  return record->record_class_14 == 'c' || record->record_class_14 == 'g'
         || (record->record_class_14 == 'b' && (record->flags_08 & 0x400u))
         || (!record->type_header_18.derivation_count && (kind == 10 || kind == 12 || kind == 9));
}
