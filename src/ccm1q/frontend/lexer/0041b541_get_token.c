/* 0041b541 get_token (READ: the token buffers exchanged; a saved token given back, else tokens scanned with #pragma / #line directives handled, short identifiers looked up as keywords) */
#include "ccm1q_raw.h"
extern int scanned_token __asm__("DAT_004a2e1c");
extern int spare_token __asm__("DAT_004b7428");
extern char position_saved __asm__("DAT_004be4d2");
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern char saved_presumed_name[1026] __asm__("DAT_004be0d0");
extern char presumed_file_name __asm__("DAT_004a2e30");
extern char saved_source_file_name[1040] __asm__("DAT_004bdcc0");
extern char source_file_name[1032] __asm__("DAT_004a3238");
extern char names_to_save __asm__("DAT_004a2e18");
extern int diagnostic_position_alternate __asm__("DAT_004bdcb0");
extern int diagnostic_position __asm__("DAT_004bdcac");
extern char saved_name_known __asm__("DAT_004bdcb4");
extern char presumed_name_known __asm__("DAT_004bdcb5");
extern __int16 __cdecl ccm_scan_token(_DWORD *, int) __asm__("FUN_0046c252");
extern int ccm_process_pragma() __asm__("FUN_0041b753");
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2) __asm__("_strcmp");
extern char ccm1q_ref_004a3f1c[] __asm__("DAT_004a3f1c");
extern char *line_directive() __asm__("FUN_0041b7fe");
extern char str_pragma[] __asm__("s_pragma_004a3f14");
extern _DWORD __cdecl token_message_text(int) __asm__("FUN_00481bd5");
extern int __cdecl report_error_with_text(char *Format, int) __asm__("FUN_0048e270");
extern char str_invalid_directive[] __asm__("s_invalid_#%s_directive_004a0018");
extern __int16 __cdecl find_hashed_name(char *Str2) __asm__("FUN_0041b997");
__int16 get_token() __asm__("FUN_0041b541");

__int16 get_token()
{
  __int16 first_code; // ax
  __int16 directive_code; // ax
  int directive_name; // eax
  int previous_token; // [esp+Ch] [ebp-Ch]
  __int16 keyword_code; // [esp+10h] [ebp-8h]
  __int16 token_code; // [esp+14h] [ebp-4h]
  __int16 directive_kind; // [esp+14h] [ebp-4h]

  previous_token = scanned_token;
  scanned_token = spare_token;
  spare_token = previous_token;
  if ( position_saved )
  {
    position_saved = 0;
    return *(_WORD *)scanned_token;
  }
  if ( names_to_save )
  {
    lib_strcpy(saved_presumed_name, &presumed_file_name);
    lib_strcpy(saved_source_file_name, source_file_name);
    names_to_save = 0;
  }
  diagnostic_position_alternate = diagnostic_position;
  saved_name_known = presumed_name_known;
  while ( 1 )
  {
    first_code = ccm_scan_token((_DWORD *)scanned_token, 1);
    token_code = first_code;
    if ( first_code != 47 || (*(_WORD *)(scanned_token + 8) & 1) == 0 )
      break;
    directive_code = ccm_scan_token((_DWORD *)scanned_token, 2);
    directive_kind = directive_code;
    if ( directive_code != 55 )
    {
      if ( directive_code == 57 )
      {
        if ( !lib_strcmp((const char *)(scanned_token + 16), str_pragma) )
        {
          ccm_process_pragma();
        }
        else
        {
          if ( lib_strcmp((const char *)(scanned_token + 16), ccm1q_ref_004a3f1c) )
            goto LABEL_14;
          line_directive();
        }
      }
      else
      {
LABEL_14:
        directive_name = token_message_text(scanned_token);
        report_error_with_text(str_invalid_directive, directive_name);
        while ( directive_kind != 55 )
          directive_kind = ccm_scan_token((_DWORD *)scanned_token, 2);
      }
    }
  }
  if ( first_code == 57 && *(unsigned __int16 *)(scanned_token + 2) <= 9u )
  {
    keyword_code = find_hashed_name((char *)(scanned_token + 16));
    if ( keyword_code )
    {
      token_code = keyword_code;
      *(_WORD *)scanned_token = keyword_code;
    }
  }
  return token_code;
}
