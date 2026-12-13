#include "compiler_abi.h"
extern int lib_sprintf(char *const Buffer, const char *const Format, ...);
extern char str_vfree_not_a_virtual_in_sp[];
extern char diagnostic_message;
extern char str_empty_36[];
extern char *__cdecl lib_strchr(const char *Str, int Val);
extern char pool_release_context;
extern char vfree_trace_end[];
extern char __cdecl report_virtual_memory_failure(void);
int __cdecl vfree(char *space, unsigned int address);

int __cdecl vfree(char *space, unsigned int address)
{
  char *tag_end;
  char *message_end;
  int result;
  char message_text[60];
  int page_bytes;
  int cursor_page_offset;
  int cursor_unit;
  int cursor_slot;
  int page_table;
  int page;
  int unit_bytes;
  int page_count;
  unsigned int page_base;

  if ( address )
  {
    unit_bytes = (unsigned char)space[8];
    page_bytes = unit_bytes * *((unsigned short *)space + 6);
    page_count = *((unsigned short *)space + 5);
    page_table = *((unsigned int *)space + 8);
    for ( page = 0; page_count > page; ++page )
    {
      page_base = **(unsigned int **)(page_table + 4 * page);
      if ( page_base <= address && page_base + page_bytes > address )
        break;
    }
    if ( page_count <= page )
    {
      lib_sprintf(message_text, str_vfree_not_a_virtual_in_sp, address, space);
      lib_sprintf(&diagnostic_message, str_empty_36, *space);
      tag_end = lib_strchr(&diagnostic_message, 0);
      lib_sprintf(tag_end, message_text, &pool_release_context);
      message_end = lib_strchr(&diagnostic_message, 0);
      lib_sprintf(message_end, vfree_trace_end);
      report_virtual_memory_failure();
    }
    else
    {
      CCM1Q_LOW_U16(cursor_page_offset) = page;
      CCM1Q_LOW_U8(cursor_unit) = (int)(address - page_base) >> space[2];
      CCM1Q_HIGH_U16(cursor_page_offset) = (address - page_base) & *((unsigned short *)space + 3);
      cursor_slot = *(unsigned int *)(page_table + 4 * page) + 4 * (unsigned char)cursor_unit;
    }
  }
  else
  {
    CCM1Q_LOW_U16(cursor_unit) = 0;
    cursor_page_offset = 0;
    cursor_slot = **((unsigned int **)space + 8);
  }
  CCM1Q_BYTE_1(cursor_unit) = 0;
  *((unsigned int *)space + 5) = cursor_page_offset;
  *((unsigned int *)space + 6) = cursor_unit;
  result = cursor_slot;
  *((unsigned int *)space + 7) = cursor_slot;
  return result;
}
