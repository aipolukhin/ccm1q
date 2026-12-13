#include "compiler_abi.h"
extern int __cdecl lib_flsbuf(int Ch, FILE *File);
extern FILE *asm_output;
extern int __cdecl check_output_stream(int);
extern int ccm_new_internal_name_id();
extern int __cdecl put_stmt_label(unsigned int);
extern int __cdecl put_internal_label(unsigned int);
int __cdecl put_type_record_reference(int record_address);

int __cdecl put_type_record_reference(int record_address)
{
  int label_record;

  if ( !record_address || (label_record = record_address, (*(unsigned char *)(record_address + 8) & 8) != 0) )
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
    if ( !*(unsigned int *)(record_address + 12) )
    {
      label_record = record_address;
      *(unsigned int *)(record_address + 12) = ccm_new_internal_name_id();
      *(unsigned int *)(record_address + 8) |= 4u;
    }
    if ( (*(unsigned char *)(label_record + 8) & 4) != 0 )
      put_stmt_label(*(unsigned int *)(label_record + 12));
    else
      put_internal_label(*(unsigned int *)(label_record + 12));
    return 1;
  }
}
