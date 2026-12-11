/* 00434dc5 declare_implicit_symbol (READ: an identifier's symbol declared at its use: an earlier file-level function of that type checked (types_assignable, linkage), else a new one) */
#include "ccm1q_raw.h"
extern SdsNominalRecordCandidate *__cdecl find_symbol_of_type(unsigned int flags, _DWORD *a2) __asm__("FUN_004307e1");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern char __cdecl cxx_report_overload_mismatch(SdsTypeHeaderCandidate *, SdsTypeHeaderCandidate *) __asm__("FUN_0042bce0");
extern int __cdecl report_error_with_text(char *Format, int) __asm__("FUN_0048e270");
extern char str_type_mismatch_on[] __asm__("s_type_mismatch_on_'%s'_004a5bd0");
extern char identifier_text __asm__("DAT_004be4e0");
extern int __cdecl report_format_0x12(char *Format, int) __asm__("FUN_0048f7f0");
extern int __cdecl isfcncd(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c6a");
extern char opt_50_dialect __asm__("DAT_004be690");
extern _DWORD __cdecl types_assignable(SdsTypeHeaderCandidate *, SdsTypeHeaderCandidate *, bool) __asm__("FUN_004871ea");
extern char str_inconsistent_linkage_for[] __asm__("s_inconsistent_linkage_for_'%s'_004a5b48");
extern BOOL __cdecl cxx_linkage_differs(SdsNominalRecordCandidate *) __asm__("FUN_0042a033");
extern char current_storage_class __asm__("DAT_004bdc14");
extern int scope_stack_top __asm__("DAT_004bcc24");
extern _DWORD __cdecl fcnargtyp(SdsTypeHeaderCandidate *type_header, SdsTypeHeaderCandidate *) __asm__("FUN_00435539");
extern int __cdecl ccm_derivation_kind(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004856d0");
extern char str_identifier_redefined[] __asm__("s_identifier_'%s'_redefined_004a5b28");
extern char str_using_previous_type_for[] __asm__("s_using_previous_type_for_'%s'_004a5ce0");
extern _DWORD *__cdecl ccm_create_internal_symbol(_DWORD *, char *Source, char, int) __asm__("FUN_004291f5");
extern int ccm_new_internal_name_id() __asm__("FUN_004058a7");
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c39");
extern int __cdecl ccm_install_internal_symbol(int, int) __asm__("FUN_00445390");
int __cdecl declare_implicit_symbol(SdsTypeHeaderCandidate *type_header, int allow_local_redeclaration, int assign_internal_name) __asm__("FUN_00434dc5");

int __cdecl declare_implicit_symbol(SdsTypeHeaderCandidate *type_header, int allow_local_redeclaration, int assign_internal_name)
{
  BOOL local_binding; // [esp+1Ch] [ebp-1Ch]
  SdsTypeHeaderCandidate previous_type; // [esp+20h] [ebp-18h] BYREF
  int previous_local_symbol; // [esp+28h] [ebp-10h]
  int record_address; // [esp+2Ch] [ebp-Ch]
  int internal_name; // [esp+30h] [ebp-8h]
  int symbol_address; // [esp+34h] [ebp-4h] BYREF

  internal_name = 0;
  symbol_address = (int)find_symbol_of_type(4u, type_header);
  if ( symbol_address )
  {
    record_address = symbol_address;
    if ( !*(_WORD *)scope_stack_top && (*(_BYTE *)(record_address + 20) == 8 || *(_BYTE *)(record_address + 20) == 16) )
    {
      copy_words8(&previous_type, (_DWORD *)(record_address + 24));
      if ( !types_assignable(type_header, &previous_type, opt_50_dialect != 0) )
      {
        if ( opt_50_dialect )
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
      if ( opt_50_dialect )
      {
        if ( cxx_linkage_differs((SdsNominalRecordCandidate *)symbol_address) )
          report_error_with_text(str_inconsistent_linkage_for, (int)&identifier_text);
        if ( current_storage_class != 1 )
          *(_BYTE *)(symbol_address + 21) = current_storage_class;
      }
      return symbol_address;
    }
    if ( *(_BYTE *)(record_address + 20) == 1 || *(_BYTE *)(record_address + 20) == 100 )
    {
      if ( !*(_WORD *)scope_stack_top )
        *(_DWORD *)(symbol_address + 8) &= ~0x20u;
      copy_words8(&previous_type, (_DWORD *)(record_address + 24));
      if ( !types_assignable(type_header, &previous_type, opt_50_dialect != 0) )
      {
        if ( opt_50_dialect )
          cxx_report_overload_mismatch(type_header, &previous_type);
        else
          report_format_0x12(str_type_mismatch_on, (int)&identifier_text);
      }
      if ( opt_50_dialect )
      {
        if ( cxx_linkage_differs((SdsNominalRecordCandidate *)symbol_address) )
          report_error_with_text(str_inconsistent_linkage_for, (int)&identifier_text);
        if ( current_storage_class != 1 )
          *(_BYTE *)(symbol_address + 21) = current_storage_class;
      }
      if ( ccm_derivation_kind(type_header) == 2 && ccm_derivation_kind(&previous_type) == 2 )
      {
        type_header = (SdsTypeHeaderCandidate *)fcnargtyp(&previous_type, type_header);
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
  if ( *(_WORD *)scope_stack_top )
  {
    symbol_address = (int)find_symbol_of_type(0x10u, type_header);
    if ( symbol_address )
    {
      record_address = symbol_address;
      if ( *(_BYTE *)(symbol_address + 20) == 1 || *(_BYTE *)(record_address + 20) == 8 || *(_BYTE *)(record_address + 20) == 16 )
      {
        copy_words8(&previous_type, (_DWORD *)(record_address + 24));
        if ( !types_assignable(type_header, &previous_type, opt_50_dialect != 0) )
        {
          if ( opt_50_dialect )
            cxx_report_overload_mismatch(type_header, &previous_type);
          if ( type_header->derivation_count == 1
            && ccm_derivation_kind(type_header) == 2
            && (type_header->kind_qualifiers & 0xF) == 4
            && (record_address = symbol_address, (*(_BYTE *)(symbol_address + 8) & 0x20) != 0)
            && *(unsigned __int16 *)scope_stack_top != *(_DWORD *)(record_address + 4) )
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
          type_header = (SdsTypeHeaderCandidate *)fcnargtyp(&previous_type, type_header);
          if ( *(_BYTE *)(record_address + 20) == 1 )
          {
            record_address = symbol_address;
            copy_words8((_DWORD *)(symbol_address + 24), type_header);
          }
        }
      }
      else if ( opt_50_dialect && *(_BYTE *)(record_address + 20) == 99 )
      {
        symbol_address = 0;
      }
      else
      {
        report_error_with_text(str_identifier_redefined, (int)&identifier_text);
      }
    }
  }
  local_binding = *(_WORD *)scope_stack_top && !assign_internal_name;
  if ( local_binding && !symbol_address )
  {
    ccm_create_internal_symbol(&symbol_address, &identifier_text, 1, 1);
    record_address = symbol_address;
    copy_words8((_DWORD *)(symbol_address + 24), type_header);
    *(_DWORD *)(record_address + 8) |= 0x20u;
    *(_WORD *)(record_address + 16) = 0;
    *(_DWORD *)(record_address + 4) = *(unsigned __int16 *)scope_stack_top;
    if ( opt_50_dialect && current_storage_class && header_is_function(type_header) )
    {
      internal_name = ccm_new_internal_name_id();
      *(_DWORD *)(record_address + 12) = internal_name;
    }
    ccm_install_internal_symbol(symbol_address, 1);
  }
  if ( local_binding && previous_local_symbol && *(_BYTE *)(previous_local_symbol + 20) == 100 && *(unsigned __int16 *)(previous_local_symbol + 16) == *(unsigned __int16 *)scope_stack_top )
    return previous_local_symbol;
  if ( !symbol_address || local_binding && (allow_local_redeclaration || find_symbol_of_type(8u, type_header)) )
  {
    ccm_create_internal_symbol(&symbol_address, &identifier_text, !local_binding ? 1 : 100, 1);
    if ( internal_name )
      *(_DWORD *)(symbol_address + 12) = internal_name;
    if ( assign_internal_name )
    {
      record_address = symbol_address;
      *(_DWORD *)(record_address + 12) = ccm_new_internal_name_id();
      if ( *(_WORD *)scope_stack_top )
      {
        *(_WORD *)(record_address + 16) = 0;
        ccm_install_internal_symbol(symbol_address, 1);
      }
    }
  }
  record_address = symbol_address;
  copy_words8((_DWORD *)(symbol_address + 24), type_header);
  if ( opt_50_dialect && !*(_DWORD *)(record_address + 12) && header_is_function(type_header) && *(_BYTE *)(record_address + 21) )
    *(_DWORD *)(record_address + 12) = ccm_new_internal_name_id();
  return symbol_address;
}
