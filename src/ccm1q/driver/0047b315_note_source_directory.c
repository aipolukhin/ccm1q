/* 0047b315 note_source_directory (READ: under opt_32 an internal symbol of class 101 named the source path's directory part (absolute, or joined to srcpath_directory), for an offset of 1..199) */
#include "ccm1q_raw.h"
extern char opt_32 __asm__("DAT_004be672");
extern char *__cdecl lib_strncpy(char *Destination, const char *Source, size_t Count) __asm__("_strncpy");
extern int __cdecl basename_offset(char *Str) __asm__("FUN_00490767");
extern char srcpath_directory[1028] __asm__("DAT_004a3640");
extern char *__cdecl join_path(char *Str, char *Source) __asm__("FUN_00490dbe");
extern BOOL __cdecl is_absolute_path(char *Str) __asm__("FUN_00490b1b");
extern int *__cdecl ccm_create_internal_symbol(int *, char *Source, char, int) __asm__("FUN_004291f5");
int __cdecl note_source_directory(char *source) __asm__("FUN_0047b315");

int __cdecl note_source_directory(char *source)
{
  int result; // eax
  char path[1026]; // [esp+Ch] [ebp-410h] BYREF
  char *directory; // [esp+410h] [ebp-Ch]
  int base_offset; // [esp+414h] [ebp-8h]
  int symbol; // [esp+418h] [ebp-4h] BYREF

  result = opt_32;
  if ( opt_32 )
  {
    if ( is_absolute_path(source) )
    {
      lib_strncpy(path, source, 0x402u);
      path[1025] = 0;
      directory = path;
      result = basename_offset(path);
      base_offset = result;
    }
    else
    {
      result = srcpath_directory[0];
      if ( srcpath_directory[0] )
      {
        directory = join_path(srcpath_directory, source);
        lib_strncpy(path, directory, 0x402u);
        directory = path;
        path[1025] = 0;
        result = basename_offset(path);
        base_offset = result;
      }
      else
      {
        base_offset = 0;
      }
    }
    if ( base_offset )
    {
      if ( base_offset < 200 )
      {
        directory[base_offset] = 0;
        return (int)ccm_create_internal_symbol(&symbol, directory, 101, 0);
      }
    }
  }
  return result;
}
