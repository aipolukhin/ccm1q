#include "compiler_abi.h"
#include "options_file.h"
extern SdsSymbol *__cdecl find_symbol_of_type(unsigned int flags, unsigned int *);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern char __cdecl cxx_report_overload_mismatch(SdsTypeHeader *, SdsTypeHeader *);
extern int __cdecl report_error_with_text(char *Format, int);
extern char str_type_mismatch_on[];
extern char identifier_text;
extern int __cdecl report_format_0x12(char *Format, int);
extern int __cdecl isfcncd(SdsTypeHeader *type_header);
extern unsigned int __cdecl types_assignable(SdsTypeHeader *, SdsTypeHeader *, bool);
extern char str_inconsistent_linkage_for[];
extern int __cdecl cxx_linkage_differs(SdsSymbol *);
extern char current_storage_class;
extern int scope_stack_top;
extern unsigned int __cdecl fcnargtyp(SdsTypeHeader *type_header, SdsTypeHeader *);
extern int __cdecl ccm_derivation_kind(SdsTypeHeader *type_header);
extern char str_identifier_redefined[];
extern char str_using_previous_type_for[];
extern unsigned int *__cdecl ccm_create_internal_symbol(unsigned int *, char *Source, char, int);
extern int ccm_new_internal_name_id();
extern int __cdecl header_is_function(SdsTypeHeader *type_header);
extern int __cdecl ccm_install_internal_symbol(int, int);
int __cdecl declare_implicit_symbol(SdsTypeHeader *type_header, int allow_local_redeclaration, int assign_internal_name);

int __cdecl declare_implicit_symbol(SdsTypeHeader *type_header, int allow_local_redeclaration, int assign_internal_name)
{
  int local_binding;
  SdsTypeHeader previous_type;
  int previous_local_symbol;
  int record_address;
  int internal_name;
  int symbol_address;

  internal_name = 0;
  symbol_address = (int)find_symbol_of_type(4u, type_header);
  if ( symbol_address )
  {
    record_address = symbol_address;
    if ( !*(unsigned short *)scope_stack_top && (*(unsigned char *)(record_address + 20) == 8 || *(unsigned char *)(record_address + 20) == 16) )
    {
      copy_words8(&previous_type, (unsigned int *)(record_address + 24));
      if ( !types_assignable(type_header, &previous_type, compiler_options.dialect != 0) )
      {
        if ( compiler_options.dialect )
        {
          cxx_report_overload_mismatch(type_header, &previous_type);
        }
        else if ( isfcncd(type_header) || isfcncd(&previous_type) )
        {
          report_error_with_text(str_type_mismatch_on, (int)&identifier_text);
        }
        else
        {
          report_format_0x12(str_type_mismatch_on, (int)&identifier_text);
        }
      }
      if ( compiler_options.dialect )
      {
        if ( cxx_linkage_differs((SdsSymbol *)symbol_address) )
          report_error_with_text(str_inconsistent_linkage_for, (int)&identifier_text);
        if ( current_storage_class != 1 )
          *(unsigned char *)(symbol_address + 21) = current_storage_class;
      }
      return symbol_address;
    }
    if ( *(unsigned char *)(record_address + 20) == 1 || *(unsigned char *)(record_address + 20) == 100 )
    {
      if ( !*(unsigned short *)scope_stack_top )
        *(unsigned int *)(symbol_address + 8) &= ~0x20u;
      copy_words8(&previous_type, (unsigned int *)(record_address + 24));
      if ( !types_assignable(type_header, &previous_type, compiler_options.dialect != 0) )
      {
        if ( compiler_options.dialect )
          cxx_report_overload_mismatch(type_header, &previous_type);
        else
          report_format_0x12(str_type_mismatch_on, (int)&identifier_text);
      }
      if ( compiler_options.dialect )
      {
        if ( cxx_linkage_differs((SdsSymbol *)symbol_address) )
          report_error_with_text(str_inconsistent_linkage_for, (int)&identifier_text);
        if ( current_storage_class != 1 )
          *(unsigned char *)(symbol_address + 21) = current_storage_class;
      }
      if ( ccm_derivation_kind(type_header) == 2 && ccm_derivation_kind(&previous_type) == 2 )
      {
        type_header = (SdsTypeHeader *)fcnargtyp(&previous_type, type_header);
      }
      else if ( ccm_derivation_kind(type_header) != 2 )
      {
        type_header = &previous_type;
      }
    }
    else
    {
      report_error_with_text(str_identifier_redefined, (int)&identifier_text);
    }
  }
  previous_local_symbol = symbol_address;
  if ( *(unsigned short *)scope_stack_top )
  {
    symbol_address = (int)find_symbol_of_type(0x10u, type_header);
    if ( symbol_address )
    {
      record_address = symbol_address;
      if ( *(unsigned char *)(symbol_address + 20) == 1 || *(unsigned char *)(record_address + 20) == 8 || *(unsigned char *)(record_address + 20) == 16 )
      {
        copy_words8(&previous_type, (unsigned int *)(record_address + 24));
        if ( !types_assignable(type_header, &previous_type, compiler_options.dialect != 0) )
        {
          if ( compiler_options.dialect )
            cxx_report_overload_mismatch(type_header, &previous_type);
          if ( type_header->derivation_count == 1
            && ccm_derivation_kind(type_header) == 2
            && (type_header->kind_qualifiers & CCM1Q_TYPE_BASE_MASK) == CCM1Q_TYPE_KIND_INT
            && (record_address = symbol_address, (*(unsigned char *)(symbol_address + 8) & 0x20) != 0)
            && *(unsigned short *)scope_stack_top != *(unsigned int *)(record_address + 4) )
          {
            report_format_0x12(str_using_previous_type_for, (int)&identifier_text);
            type_header = &previous_type;
          }
          else
          {
            report_format_0x12(str_type_mismatch_on, (int)&identifier_text);
          }
        }
        if ( ccm_derivation_kind(type_header) == 2 && ccm_derivation_kind(&previous_type) == 2 )
        {
          type_header = (SdsTypeHeader *)fcnargtyp(&previous_type, type_header);
          if ( *(unsigned char *)(record_address + 20) == 1 )
          {
            record_address = symbol_address;
            copy_words8((unsigned int *)(symbol_address + 24), type_header);
          }
        }
      }
      else if ( compiler_options.dialect && *(unsigned char *)(record_address + 20) == 99 )
      {
        symbol_address = 0;
      }
      else
      {
        report_error_with_text(str_identifier_redefined, (int)&identifier_text);
      }
    }
  }
  local_binding = *(unsigned short *)scope_stack_top && !assign_internal_name;
  if ( local_binding && !symbol_address )
  {
    ccm_create_internal_symbol(&symbol_address, &identifier_text, 1, 1);
    record_address = symbol_address;
    copy_words8((unsigned int *)(symbol_address + 24), type_header);
    *(unsigned int *)(record_address + 8) |= 0x20u;
    *(unsigned short *)(record_address + 16) = 0;
    *(unsigned int *)(record_address + 4) = *(unsigned short *)scope_stack_top;
    if ( compiler_options.dialect && current_storage_class && header_is_function(type_header) )
    {
      internal_name = ccm_new_internal_name_id();
      *(unsigned int *)(record_address + 12) = internal_name;
    }
    ccm_install_internal_symbol(symbol_address, 1);
  }
  if ( local_binding && previous_local_symbol && *(unsigned char *)(previous_local_symbol + 20) == 100 && *(unsigned short *)(previous_local_symbol + 16) == *(unsigned short *)scope_stack_top )
    return previous_local_symbol;
  if ( !symbol_address || local_binding && (allow_local_redeclaration || find_symbol_of_type(8u, type_header)) )
  {
    ccm_create_internal_symbol(&symbol_address, &identifier_text, !local_binding ? 1 : 100, 1);
    if ( internal_name )
      *(unsigned int *)(symbol_address + 12) = internal_name;
    if ( assign_internal_name )
    {
      record_address = symbol_address;
      *(unsigned int *)(record_address + 12) = ccm_new_internal_name_id();
      if ( *(unsigned short *)scope_stack_top )
      {
        *(unsigned short *)(record_address + 16) = 0;
        ccm_install_internal_symbol(symbol_address, 1);
      }
    }
  }
  record_address = symbol_address;
  copy_words8((unsigned int *)(symbol_address + 24), type_header);
  if ( compiler_options.dialect && !*(unsigned int *)(record_address + 12) && header_is_function(type_header) && *(unsigned char *)(record_address + 21) )
    *(unsigned int *)(record_address + 12) = ccm_new_internal_name_id();
  return symbol_address;
}
