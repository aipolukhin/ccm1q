/* 004197dc source_getc (READ: the next source character: the pushback stack (DAT_004b71c8, count DAT_004a29c4) or the source file DAT_004b71c0, backslash-newline pairs skipped (lines DAT_004a29c8), the character's line DAT_004a29cc, the newline flag DAT_004a29d0; at the end a missing final newline warned and supplied) */
#include "ccm1q_raw.h"
extern int ccm1q_ref_004b71c8[] __asm__("DAT_004b71c8");
extern int ccm1q_ref_004a29c4 __asm__("DAT_004a29c4");
extern int ccm1q_ref_004a29cc __asm__("DAT_004a29cc");
extern int ccm1q_ref_004a29c8 __asm__("DAT_004a29c8");
extern int __cdecl lib_filbuf(FILE *File) __asm__("__filbuf");
extern FILE *ccm1q_ref_004b71c0 __asm__("DAT_004b71c0");
extern int ccm1q_ref_004a29d0 __asm__("DAT_004a29d0");
extern int __cdecl lib_ungetc(int Character, FILE *Stream) __asm__("FID_conflict:_ungetc");
extern int __cdecl ccm_pragma_warning(char *Source) __asm__("FUN_00490030");
extern char ccm1q_ref_004a0100[] __asm__("DAT_004a0100");
extern int __cdecl src_push(int) __asm__("FUN_00419975");
int source_getc() __asm__("FUN_004197dc");

int source_getc()
{
  int character; // [esp+10h] [ebp-8h]
  int following; // [esp+14h] [ebp-4h]

  if ( ccm1q_ref_004a29c4 )
  {
    return ccm1q_ref_004b71c8[--ccm1q_ref_004a29c4];
  }
  else
  {
    while ( 1 )
    {
      ccm1q_ref_004a29cc = ccm1q_ref_004a29c8;
      if ( --ccm1q_ref_004b71c0->_cnt < 0 )
        character = lib_filbuf(ccm1q_ref_004b71c0);
      else
        character = *(unsigned __int8 *)ccm1q_ref_004b71c0->_ptr++;
      if ( character == -1 )
        break;
      if ( character == 10 )
      {
        ++ccm1q_ref_004a29c8;
        ccm1q_ref_004a29d0 = 1;
        return character;
      }
      if ( character != 92 )
      {
        ccm1q_ref_004a29d0 = 0;
        return character;
      }
      if ( --ccm1q_ref_004b71c0->_cnt < 0 )
        following = lib_filbuf(ccm1q_ref_004b71c0);
      else
        following = *(unsigned __int8 *)ccm1q_ref_004b71c0->_ptr++;
      if ( following != 10 )
      {
        lib_ungetc(following, ccm1q_ref_004b71c0);
        ccm1q_ref_004a29d0 = 0;
        return character;
      }
      ++ccm1q_ref_004a29c8;
    }
    if ( !ccm1q_ref_004a29d0 )
    {
      ccm_pragma_warning(ccm1q_ref_004a0100);
      src_push(-1);
      character = 10;
      ++ccm1q_ref_004a29c8;
      ++ccm1q_ref_004a29cc;
    }
    return character;
  }
}
