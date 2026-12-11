/* 0044a659 initialize_array (READ: an array's initializer ('initary'): a string for a char array (emit_string_data, padded or truncated), else the elements in braces (layout_initializer_type each, padded; an open bound completed by set_derivation); 1 when the bound was open) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_initary[] __asm__("s_initary_004a73a4");
extern _DWORD __cdecl type_base_code_is_768(SdsTypeHeaderCandidate *) __asm__("FUN_00485d3e");
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern int __cdecl backend_type_size_bytes(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004866cd");
extern unsigned int __cdecl ccm_header_mode_word(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857d4");
extern _DWORD __cdecl copy_type_derivations(SdsTypeHeaderCandidate *type_header, _DWORD *, _DWORD) __asm__("FUN_00487b7f");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern int accept_left_brace(void) __asm__("FUN_0044a954");
extern unsigned int __cdecl emit_string_data(int a1, int a2, int a3, unsigned int a4) __asm__("FUN_00409c39");
extern int initializer_space_kind __asm__("DAT_004bd638");
extern int __cdecl set_derivation(int, int, int, int) __asm__("FUN_004858ba");
extern _DWORD __cdecl add_data_pad(int, unsigned int) __asm__("FUN_0040a059");
extern int __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_string_too_large_for_array[] __asm__("s_string_too_large_for_array_004a73ac");
extern int __cdecl report_message_0x12(char *Source) __asm__("FUN_0048f580");
extern char str_array_initializer_truncated[] __asm__("s_array_initializer_truncated_004a73c8");
extern char opt_50_dialect __asm__("DAT_004be690");
extern int unget_token() __asm__("FUN_0041a869");
extern char str_unknown_lower_dimension_of_array[] __asm__("s_unknown_lower_dimension_of_array_004a7318");
extern int __cdecl layout_initializer_type(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00449dc1");
extern int peek_token() __asm__("FUN_0041a8b7");
extern _DWORD __cdecl expect_token(int) __asm__("FUN_0045519a");
extern char str_missing_around_array_initiali[] __asm__("s_missing_{}_around_array_initiali_004a73e4");
extern void __cdecl cxx_default_construct_array_tail(SdsTypeHeaderCandidate *element_type, unsigned int remaining_bytes) __asm__("FUN_00426409");
extern int __cdecl cxx_is_constructed_aggregate(SdsTypeHeaderCandidate *) __asm__("FUN_0042f697");
extern _DWORD __cdecl cxx_is_array_of_constructed_type(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042f7f2");
extern int next_token() __asm__("FUN_0041a750");
extern int __cdecl type_base_code(_BYTE *) __asm__("FUN_0048593d");
extern _DWORD __cdecl close_initializer_braces(int) __asm__("FUN_0044a983");
int __cdecl initialize_array(SdsTypeHeaderCandidate *array_type) __asm__("FUN_0044a659");

int __cdecl initialize_array(SdsTypeHeaderCandidate *array_type)
{
  unsigned int bound; // eax
  unsigned int string_bytes; // [esp+Ch] [ebp-24h]
  int braced; // [esp+10h] [ebp-20h]
  unsigned int remaining; // [esp+14h] [ebp-1Ch]
  unsigned int string_length; // [esp+14h] [ebp-1Ch]
  int total_bytes; // [esp+14h] [ebp-1Ch]
  SdsTypeHeaderCandidate element_type; // [esp+18h] [ebp-18h] BYREF
  _DWORD derivations[2]; // [esp+20h] [ebp-10h] BYREF
  int open_bound; // [esp+28h] [ebp-8h]
  int element_bytes; // [esp+2Ch] [ebp-4h]

  open_bound = 0;
  if ( !type_base_code_is_768(array_type) )
    ccm_template_error(str_initary);
  ccm_header_base_step(array_type, &element_type);
  element_bytes = backend_type_size_bytes(&element_type);
  remaining = ccm_header_mode_word(array_type);
  if ( !remaining )
  {
    open_bound = 1;
    copy_type_derivations(array_type, derivations, 0);
    copy_words8(array_type, derivations);
  }
  braced = accept_left_brace();
  if ( next_token() == 58 && type_base_code(&element_type) == 2 )
  {
    if ( open_bound )
    {
      string_length = emit_string_data(initializer_space_kind, 0, 0, 0);
      set_derivation((int)array_type, 0, 3, string_length);
    }
    else
    {
      bound = ccm_header_mode_word(array_type);
      string_bytes = emit_string_data(initializer_space_kind, 0, 0, bound);
      if ( string_bytes <= remaining )
      {
        add_data_pad(initializer_space_kind, remaining - string_bytes);
      }
      else if ( opt_50_dialect )
      {
        ccm_raw_template_message(str_string_too_large_for_array);
      }
      else
      {
        report_message_0x12(str_array_initializer_truncated);
      }
    }
  }
  else
  {
    unget_token();
    if ( open_bound )
    {
      if ( braced )
      {
        total_bytes = 0;
        while ( peek_token() != 40 )
        {
          if ( layout_initializer_type(&element_type) )
            ccm_raw_template_message(str_unknown_lower_dimension_of_array);
          total_bytes += element_bytes;
          if ( peek_token() == 40 )
            break;
          expect_token(44);
        }
        set_derivation((int)array_type, 0, 3, total_bytes);
      }
      else
      {
        ccm_raw_template_message(str_missing_around_array_initiali);
      }
    }
    else
    {
      while ( remaining )
      {
        if ( layout_initializer_type(&element_type) )
          ccm_raw_template_message(str_unknown_lower_dimension_of_array);
        remaining -= element_bytes;
        if ( !remaining )
          break;
        if ( peek_token() == 40 )
        {
          if ( opt_50_dialect && (cxx_is_constructed_aggregate(&element_type) || cxx_is_array_of_constructed_type(&element_type)) )
            cxx_default_construct_array_tail(&element_type, remaining);
          else
            add_data_pad(initializer_space_kind, remaining);
          remaining = 0;
        }
        else
        {
          expect_token(44);
        }
      }
    }
  }
  close_initializer_braces(braced);
  return open_bound;
}
