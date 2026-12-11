/* 0043779a parse_enum_body (READ: an enum's enumerator list: each name and optional value declared as a constant, the enum's size the option's (opt_42)) */
#include "ccm1q_raw.h"
extern int allocation_size __asm__("DAT_004bdc20");
extern char opt_42 __asm__("DAT_004be682");
extern int __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_invalid_enum_list[] __asm__("s_invalid_enum_list_004a5fd8");
extern int peek_token() __asm__("FUN_0041a8b7");
extern char opt_50_dialect __asm__("DAT_004be690");
extern int __cdecl make_tagged_type(int, int) __asm__("FUN_0045528d");
extern char *copy_token_name() __asm__("FUN_0041a8da");
extern char *__cdecl backend_save_operand_text(char *Source) __asm__("FUN_0041a62d");
extern char identifier_text __asm__("DAT_004be4e0");
extern SdsNodeCandidate *__cdecl parse_nested(int, int) __asm__("FUN_00440ca1");
extern SdsNodeCandidate *__cdecl decay_operand(SdsNodeCandidate *source) __asm__("FUN_004899a0");
extern char str_invalid_enum_value[] __asm__("s_invalid_enum_value_004a5d88");
extern int __cdecl ccm_header_is_integer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485a6d");
extern void __cdecl ccm_restore_diagnostic_text(char *Destination, char *Source) __asm__("FUN_0041a722");
extern char str_enum_values_overflowed[] __asm__("s_enum_values_overflowed_004a5fec");
extern BOOL __cdecl fits_signed(int, int) __asm__("FUN_0048f5e1");
extern int unget_token() __asm__("FUN_0041a869");
extern int next_token() __asm__("FUN_0041a750");
extern __int16 int_type_width __asm__("DAT_004bdb88");
extern SdsNominalRecordCandidate *__cdecl cxx_find_nested_tag(SdsNominalRecordCandidate *cursor, char) __asm__("FUN_004308cc");
extern SdsNominalRecordCandidate *cxx_current_class __asm__("DAT_004bcc74");
extern int __cdecl ccm_find_internal_symbol(char) __asm__("FUN_0047b644");
extern int __cdecl report_error_with_text(char *Format, int) __asm__("FUN_0048e270");
extern char str_identifier_redefined[] __asm__("s_identifier_'%s'_redefined_004a5b28");
extern int __cdecl listing_note_label(char *Buffer, int) __asm__("FUN_004199b0");
extern char listing_open __asm__("DAT_004a26b0");
extern int *__cdecl ccm_create_internal_symbol(int *, char *Source, char, int) __asm__("FUN_004291f5");
extern int member_access_current __asm__("DAT_004bcc7c");
extern int *__cdecl new_scoped_symbol(int *, char *Source, char) __asm__("FUN_00429400");
extern BOOL nominal_record_unflagged() __asm__("FUN_0042a0a9");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern char opt_18 __asm__("DAT_004be658");
extern char str_missing_enum_member_after_comma[] __asm__("s_missing_enum_member_after_comma_004a6004");
int __cdecl parse_enum_body(int tag_record) __asm__("FUN_0043779a");

int __cdecl parse_enum_body(int tag_record)
{
  SdsNodeCandidate *value_expression; // eax
  int result; // eax
  char *saved_text; // [esp+Ch] [ebp-24h]
  int after_member; // [esp+10h] [ebp-20h]
  int lookup; // [esp+14h] [ebp-1Ch] BYREF
  SdsTypeHeaderCandidate *enum_type[2]; // [esp+18h] [ebp-18h] BYREF
  SdsTypeHeaderCandidate *value_node; // [esp+20h] [ebp-10h]
  _DWORD *symbol; // [esp+24h] [ebp-Ch]
  SdsDerivationEntryCandidate *member_value; // [esp+28h] [ebp-8h]
  SdsDerivationEntryCandidate *next_value; // [esp+2Ch] [ebp-4h]

  next_value = nullptr;
  allocation_size = (unsigned __int8)opt_42;
  if ( peek_token() == 40 && !opt_50_dialect )
    ccm_raw_template_message(str_invalid_enum_list);
  make_tagged_type((int)enum_type, tag_record);
  after_member = 1;
  while ( next_token() == 57 )
  {
    copy_token_name();
    if ( next_token() == 11 )
    {
      saved_text = backend_save_operand_text(&identifier_text);
      value_expression = parse_nested(2, 0);
      lookup = (int)decay_operand(value_expression);
      value_node = (SdsTypeHeaderCandidate *)lookup;
      if ( *(_BYTE *)(lookup + 10) == 8 && ccm_header_is_integer(value_node) )
        next_value = value_node[3].derivation_table;
      else
        ccm_raw_template_message(str_invalid_enum_value);
      ccm_restore_diagnostic_text(&identifier_text, saved_text);
    }
    else
    {
      if ( !fits_signed((int)next_value, 32)
        || (int)((char *)&next_value[-1].polymorphic_payload + 3) >= (int)next_value )
      {
        ccm_raw_template_message(str_enum_values_overflowed);
      }
      unget_token();
    }
    member_value = next_value;
    next_value = (SdsDerivationEntryCandidate *)((char *)next_value + 1);
    if ( !fits_signed((int)member_value, 8 * int_type_width) )
    {
      ccm_raw_template_message(str_invalid_enum_value);
      member_value = nullptr;
    }
    if ( !fits_signed((int)member_value, 8) )
    {
      if ( fits_signed((int)member_value, 16) )
      {
        if ( allocation_size < 2 )
          allocation_size = 2;
      }
      else if ( allocation_size < 4 )
      {
        allocation_size = 4;
      }
    }
    if ( cxx_current_class )
      lookup = (int)cxx_find_nested_tag(cxx_current_class, 0);
    else
      lookup = ccm_find_internal_symbol(4);
    if ( lookup )
      report_error_with_text(str_identifier_redefined, (int)&identifier_text);
    if ( listing_open )
      listing_note_label(&identifier_text, 1);
    if ( nominal_record_unflagged() )
    {
      symbol = (_DWORD *)*ccm_create_internal_symbol(&lookup, &identifier_text, 98, 0);
      if ( member_access_current )
        symbol[2] |= member_access_current;
    }
    else
    {
      symbol = (_DWORD *)*new_scoped_symbol(&lookup, &identifier_text, 98);
    }
    symbol[1] = member_value;
    symbol[2] |= 0x400u;
    copy_words8(symbol + 6, enum_type);
    if ( next_token() != 44 )
    {
      after_member = 1;
      break;
    }
    after_member = 0;
  }
  unget_token();
  result = opt_18;
  if ( opt_18 )
  {
    if ( !after_member )
      return ccm_raw_template_message(str_missing_enum_member_after_comma);
  }
  return result;
}
