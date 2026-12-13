#include "compiler_abi.h"
#include "symbol_kinds.h"
extern SdsSymbol *cxx_current_class;
extern void *cxx_pending_names;
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *);
extern char *__cdecl lib_strcpy(char *, const char *);
extern char identifier_text;
extern SdsSymbol *__cdecl find_identifier_in_record_list(const void *);
extern char __cdecl report_error_with_text(char *, int);
extern char str_redefined_after_use_in_clas[];
void __cdecl cxx_declare_nested_type(SdsTypeHeader *, int);

static int conflicts_with_pending_nested_name(const SdsSymbol *);

void __cdecl cxx_declare_nested_type(SdsTypeHeader *type_header, int declaration_mode)
{
  if (!cxx_current_class)
    return;

  if (!declaration_mode)
  {
    SdsSymbol *tag = (SdsSymbol *)struct_descriptor(type_header);
    lib_strcpy(&identifier_text, tag->name);
  }
  SdsSymbol *previous = find_identifier_in_record_list(cxx_pending_names);
  if (previous && (declaration_mode != 1 || conflicts_with_pending_nested_name(previous)))
    goto conflict;

  if (!declaration_mode && (type_header->kind_qualifiers & CCM1Q_TYPE_BASE_MASK) == CCM1Q_TYPE_KIND_ENUM)
  {
    SdsSymbol *tag = (SdsSymbol *)struct_descriptor(type_header);
    for (SdsSymbol *member = tag->next; member && member->record_class != SDS_SYMBOL_ENUM_END;
         member = member->next)
    {
      lib_strcpy(&identifier_text, member->name);
      previous = find_identifier_in_record_list(cxx_pending_names);
      if (previous && conflicts_with_pending_nested_name(previous))
        goto conflict;
    }
  }
  return;

conflict:
  report_error_with_text(str_redefined_after_use_in_clas, (int)&identifier_text);
}

static int conflicts_with_pending_nested_name(const SdsSymbol *record)
{
  unsigned int kind = record->type_header.kind_qualifiers & CCM1Q_TYPE_BASE_MASK;
  return record->record_class == SDS_SYMBOL_TYPEDEF || record->record_class == SDS_SYMBOL_INTEGRAL_CONSTANT
         || (record->record_class == SDS_SYMBOL_MEMBER && (record->flags & 0x400u))
         || (!record->type_header.derivation_count && (kind == 10 || kind == 12 || kind == 9));
}
