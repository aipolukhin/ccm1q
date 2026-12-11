/* 0047d09b put_type_record_reference (READ: a type record's reference printed: "0" for none or one flagged 8, else its number (the record emitted first when it has none)) */
#include "ccm1q_raw.h"
extern int __cdecl lib_flsbuf(int Ch, FILE *File) __asm__("__flsbuf");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern int __cdecl check_output_stream(int) __asm__("FUN_0048f3d0");
extern int ccm_new_internal_name_id() __asm__("FUN_004058a7");
extern int __cdecl put_stmt_label(unsigned int a1) __asm__("FUN_00454ca9");
extern int __cdecl put_internal_label(unsigned int a1) __asm__("FUN_00454c89");
int __cdecl put_type_record_reference(int record_address) __asm__("FUN_0047d09b");

int __cdecl put_type_record_reference(int record_address)
{
  int label_record; // [esp+Ch] [ebp-4h]

  if ( !record_address || (label_record = record_address, (*(_BYTE *)(record_address + 8) & 8) != 0) )
  {
    if ( --asm_output->_cnt < 0 )
      lib_flsbuf(48, asm_output);
    else
      *asm_output->_ptr++ = 48;
    check_output_stream((int)asm_output);
    return 0;
  }
  else
  {
    if ( !*(_DWORD *)(record_address + 12) )
    {
      label_record = record_address;
      *(_DWORD *)(record_address + 12) = ccm_new_internal_name_id();
      *(_DWORD *)(record_address + 8) |= 4u;
    }
    if ( (*(_BYTE *)(label_record + 8) & 4) != 0 )
      put_stmt_label(*(_DWORD *)(label_record + 12));
    else
      put_internal_label(*(_DWORD *)(label_record + 12));
    return 1;
  }
}
