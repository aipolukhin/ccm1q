/* 0040632d genasm_put_raw (READ: "!" line prefix and "=" terminator for inline asm text) */
#include "ccm1q_raw.h"
extern int __cdecl lib_flsbuf(int Ch, FILE *File) __asm__("__flsbuf");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream) __asm__("_fputs");
extern char ccm1q_ref_004a16ec[] __asm__("DAT_004a16ec");
int __cdecl genasm_put_raw(char *raw_text, _BYTE *any_written, _BYTE *line_begun, char raw_mode) __asm__("FUN_0040632d");

int __cdecl genasm_put_raw(char *raw_text, _BYTE *any_written, _BYTE *line_begun, char raw_mode)
{
  int result; // eax
  char raw_char; // [esp+Ch] [ebp-4h]

  while ( 1 )
  {
    raw_char = *raw_text++;
    result = raw_char;
    if ( !raw_char )
      break;
    *any_written = 1;
    if ( raw_mode && !*line_begun )
    {
      if ( --asm_output->_cnt < 0 )
        lib_flsbuf(33, asm_output);
      else
        *asm_output->_ptr++ = 33;
    }
    if ( --asm_output->_cnt < 0 )
      lib_flsbuf(raw_char, asm_output);
    else
      *asm_output->_ptr++ = raw_char;
    *line_begun = 1;
    if ( raw_char == 10 )
    {
      *line_begun = 0;
      if ( raw_mode )
      {
        lib_fputs(ccm1q_ref_004a16ec, asm_output);
        *any_written = 0;
      }
    }
  }
  return result;
}
