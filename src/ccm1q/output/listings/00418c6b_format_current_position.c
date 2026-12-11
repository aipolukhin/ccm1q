/* 00418c6b format_current_position (READ: format_source_position of the saved or current source file, presumed name and position) */
#include "ccm1q_raw.h"
extern char saved_name_known __asm__("DAT_004bdcb4");
extern char saved_presumed_name[1026] __asm__("DAT_004be0d0");
extern char saved_source_file_name[1040] __asm__("DAT_004bdcc0");
extern int diagnostic_position_alternate __asm__("DAT_004bdcb0");
extern char presumed_name_known __asm__("DAT_004bdcb5");
extern char presumed_file_name __asm__("DAT_004a2e30");
extern char source_file_name __asm__("DAT_004a3238");
extern int diagnostic_position __asm__("DAT_004bdcac");
extern char position_saved __asm__("DAT_004be4d2");
extern _DWORD __cdecl format_source_position(char *, _DWORD, int, int) __asm__("FUN_004927b0");
int format_current_position() __asm__("FUN_00418c6b");

int format_current_position()
{
  char *file_name; // [esp+Ch] [ebp-10h]
  int name_known; // [esp+10h] [ebp-Ch]
  int line; // [esp+14h] [ebp-8h]
  char *presumed_name; // [esp+18h] [ebp-4h]

  if ( position_saved )
  {
    name_known = saved_name_known;
    presumed_name = saved_presumed_name;
    file_name = saved_source_file_name;
    line = diagnostic_position_alternate;
  }
  else
  {
    name_known = presumed_name_known;
    presumed_name = &presumed_file_name;
    file_name = &source_file_name;
    line = diagnostic_position;
  }
  if ( name_known )
    return format_source_position(file_name, presumed_name, line, -1);
  else
    return format_source_position(presumed_name, 0, line, -1);
}
