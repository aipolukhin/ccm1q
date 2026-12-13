#include "compiler_abi.h"
#include "options_file.h"
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2);
extern char ccm1q_ref_text_main_4[];
int __cdecl symbol_debug_flags(int symbol, int kind, int check_name);

int __cdecl symbol_debug_flags(int symbol, int kind, int check_name)
{
  int flags;

  flags = 0;
  if ( (*(unsigned char *)(symbol + 9) & 0x20) != 0 )
    flags = 16;
  if ( *(unsigned char *)(symbol + 21) && (check_name && lib_strcmp((const char *)(symbol + 48), ccm1q_ref_text_main_4) || kind == 116) )
    flags |= 8u;
  if ( (*(unsigned char *)(symbol + 8) & 0x10) != 0 || kind == 16 && (*(unsigned char *)(symbol + 8) & 1) != 0 )
    flags |= 8u;
  if ( kind == 116 || kind == 118 )
  {
    if ( (*(unsigned char *)(symbol + 11) & 2) != 0 )
    {
      flags |= 0x10u;
    }
    else if ( (*(unsigned char *)(symbol + 11) & 4) != 0 )
    {
      flags |= 0x20u;
    }
  }
  if ( kind == 104 || kind == 98 )
  {
    if ( (*(unsigned char *)(symbol + 9) & 8) != 0 )
    {
      flags |= 8u;
    }
    else if ( (*(unsigned char *)(symbol + 9) & 0x10) != 0 )
    {
      flags |= 0x10u;
    }
  }
  if ( kind == 112 && compiler_options.dialect )
    flags |= 8u;
  if ( kind == 104 && (*(unsigned char *)(symbol + 11) & 2) != 0 )
    flags |= 0x20u;
  if ( kind == 98 && (*(unsigned char *)(symbol + 11) & 2) != 0 )
    return flags | 0x20;
  return flags;
}
