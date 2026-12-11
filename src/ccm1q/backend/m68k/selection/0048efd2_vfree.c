/* 0048efd2 vfree (BINARY_PREFIX: strings vfree - ...) */
#include "ccm1q_raw.h"
extern int lib_sprintf(char *const Buffer, const char *const Format, ...) __asm__("_sprintf");
extern char str_vfree_not_a_virtual_in_sp[] __asm__("s_vfree:_(%lX)_not_a_virtual_in_sp_004b5434");
extern char diagnostic_message __asm__("DAT_004beaa0");
extern char str_empty_004b5460[] __asm__("s_(%c)_004b5460");
extern char *__cdecl lib_strchr(const char *Str, int Val) __asm__("_strchr");
extern _UNKNOWN ccm1q_ref_004b5468 __asm__("DAT_004b5468");
extern char ccm1q_ref_004b546c[] __asm__("DAT_004b546c");
extern char __cdecl report_virtual_memory_failure(void) __asm__("FUN_00418e6f");
int __cdecl vfree(char *space, unsigned int address) __asm__("FUN_0048efd2");

int __cdecl vfree(char *space, unsigned int address)
{
  char *tag_end; // eax
  char *message_end; // eax
  int result; // eax
  char message_text[60]; // [esp+Ch] [ebp-60h] BYREF
  int page_bytes; // [esp+48h] [ebp-24h]
  int cursor_page_offset; // [esp+4Ch] [ebp-20h]
  int cursor_unit; // [esp+50h] [ebp-1Ch]
  int cursor_slot; // [esp+54h] [ebp-18h]
  int page_table; // [esp+58h] [ebp-14h]
  int page; // [esp+5Ch] [ebp-10h]
  int unit_bytes; // [esp+60h] [ebp-Ch]
  int page_count; // [esp+64h] [ebp-8h]
  unsigned int page_base; // [esp+68h] [ebp-4h]

  if ( address )
  {
    unit_bytes = (unsigned __int8)space[8];
    page_bytes = unit_bytes * *((unsigned __int16 *)space + 6);
    page_count = *((unsigned __int16 *)space + 5);
    page_table = *((_DWORD *)space + 8);
    for ( page = 0; page_count > page; ++page )
    {
      page_base = **(_DWORD **)(page_table + 4 * page);
      if ( page_base <= address && page_base + page_bytes > address )
        break;
    }
    if ( page_count <= page )
    {
      lib_sprintf(message_text, str_vfree_not_a_virtual_in_sp, address, space);
      lib_sprintf(&diagnostic_message, str_empty_004b5460, *space);
      tag_end = lib_strchr(&diagnostic_message, 0);
      lib_sprintf(tag_end, message_text, &ccm1q_ref_004b5468);
      message_end = lib_strchr(&diagnostic_message, 0);
      lib_sprintf(message_end, ccm1q_ref_004b546c);
      report_virtual_memory_failure();
    }
    else
    {
      LOWORD(cursor_page_offset) = page;
      LOBYTE(cursor_unit) = (int)(address - page_base) >> space[2];
      HIWORD(cursor_page_offset) = (address - page_base) & *((_WORD *)space + 3);
      cursor_slot = *(_DWORD *)(page_table + 4 * page) + 4 * (unsigned __int8)cursor_unit;
    }
  }
  else
  {
    LOWORD(cursor_unit) = 0;
    cursor_page_offset = 0;
    cursor_slot = **((_DWORD **)space + 8);
  }
  BYTE1(cursor_unit) = 0;
  *((_DWORD *)space + 5) = cursor_page_offset;
  *((_DWORD *)space + 6) = cursor_unit;
  result = cursor_slot;
  *((_DWORD *)space + 7) = cursor_slot;
  return result;
}
