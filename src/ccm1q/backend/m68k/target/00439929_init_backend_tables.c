/* 00439929 init_backend_tables (READ: the section names copied, opcode classes, integer kinds, normalized opcodes, parent rules, type widths and options, the sizeof / pointer difference / size types, the byte order, the target description, the rule mode, char signedness, the reserved registers and two type classes) */
#include "ccm1q_raw.h"
extern _UNKNOWN section_name_copies __asm__("DAT_004be610");
extern char *section_names __asm__("DAT_004be5e0");
extern int init_opcode_classes() __asm__("FUN_00454350");
extern int init_integer_kinds(void) __asm__("FUN_004859ce");
extern char backend_normalized_opcodes[] __asm__("DAT_004bdb10");
extern char ccm1q_ref_004bdb20 __asm__("DAT_004bdb20");
extern char ccm1q_ref_004bdb21 __asm__("DAT_004bdb21");
extern char ccm1q_ref_004bdb49 __asm__("DAT_004bdb49");
extern char ccm1q_ref_004bdb29 __asm__("DAT_004bdb29");
extern char ccm1q_ref_004bdb58 __asm__("DAT_004bdb58");
extern char ccm1q_ref_004bdb59 __asm__("DAT_004bdb59");
extern char ccm1q_ref_004bdb5a __asm__("DAT_004bdb5a");
extern char ccm1q_ref_004bdb5c __asm__("DAT_004bdb5c");
extern char ccm1q_ref_004bdb5d __asm__("DAT_004bdb5d");
extern char ccm1q_ref_004bdb5b __asm__("DAT_004bdb5b");
extern char ccm1q_ref_004bdb60 __asm__("DAT_004bdb60");
extern char ccm1q_ref_004bdb65 __asm__("DAT_004bdb65");
extern char ccm1q_ref_004bdb64 __asm__("DAT_004bdb64");
extern char ccm1q_ref_004bdb63 __asm__("DAT_004bdb63");
extern char ccm1q_ref_004bdb62 __asm__("DAT_004bdb62");
extern char ccm1q_ref_004bdb61 __asm__("DAT_004bdb61");
extern _DWORD *init_parent_rule_tables() __asm__("FUN_004681a0");
extern __int16 ccm1q_ref_004bdb82 __asm__("DAT_004bdb82");
extern __int16 char_type_width __asm__("DAT_004bdb84");
extern char opt_41 __asm__("DAT_004be681");
extern __int16 short_type_width __asm__("DAT_004bdb86");
extern char opt_43 __asm__("DAT_004be683");
extern __int16 int_type_width __asm__("DAT_004bdb88");
extern char opt_44 __asm__("DAT_004be684");
extern __int16 long_type_width __asm__("DAT_004bdb8a");
extern char opt_45 __asm__("DAT_004be685");
extern __int16 ccm1q_ref_004bdb8c __asm__("DAT_004bdb8c");
extern char opt_46 __asm__("DAT_004be686");
extern __int16 ccm1q_ref_004bdb8e __asm__("DAT_004bdb8e");
extern char opt_47 __asm__("DAT_004be687");
extern __int16 ccm1q_ref_004bdb90 __asm__("DAT_004bdb90");
extern char opt_48 __asm__("DAT_004be688");
extern __int16 ccm1q_ref_004bdb92 __asm__("DAT_004bdb92");
extern __int16 ccm1q_ref_004bdb94 __asm__("DAT_004bdb94");
extern __int16 ccm1q_ref_004bdb98 __asm__("DAT_004bdb98");
extern __int16 ccm1q_ref_004bdb96 __asm__("DAT_004bdb96");
extern __int16 ccm1q_ref_004bdb9a __asm__("DAT_004bdb9a");
extern __int16 ccm_internal_object_unit __asm__("DAT_004bdb78");
extern char opt_4a __asm__("DAT_004be68a");
extern __int16 ptrf_option __asm__("DAT_004bdb7a");
extern char opt_49 __asm__("DAT_004be689");
extern __int16 object_size_option __asm__("DAT_004bd6fc");
extern char opt_4c __asm__("DAT_004be68c");
extern __int16 far_call_mode __asm__("DAT_004bd6fa");
extern char opt_4d __asm__("DAT_004be68d");
extern SdsTypeHeaderCandidate *sizeof_result_type __asm__("DAT_004bd6f4");
extern _UNKNOWN unsigned_long_type_header __asm__("DAT_004b4b80");
extern SdsTypeHeaderCandidate *pointer_difference_type __asm__("DAT_004bdb04");
extern _DWORD long_type_header[2] __asm__("DAT_004b4b78");
extern _UNKNOWN unsigned_int_type_header __asm__("DAT_004b4b70");
extern _DWORD int_type_header[2] __asm__("DAT_004b4b68");
extern char opt_4b __asm__("DAT_004be68b");
extern int size_type __asm__("DAT_004bdb74");
extern SdsTypeHeaderCandidate *__cdecl integer_type_of_size(int object_size, int signed_requested) __asm__("FUN_00486cdc");
extern char size_type_signed __asm__("DAT_004ac188");
extern char byte_order_flag __asm__("DAT_004bdb03");
extern int byte_order_word __asm__("DAT_004abcb8");
extern int init_target_description() __asm__("FUN_0046772f");
extern int __cdecl set_rule_mode(int) __asm__("FUN_004398e0");
extern char opt_1f __asm__("DAT_004be65f");
extern int char_kind_code __asm__("DAT_004b4b3c");
extern char opt_22 __asm__("DAT_004be662");
extern int __cdecl report_fatal_error(char *Source) __asm__("FUN_004916b0");
extern char str_invalid_global_register_request[] __asm__("s_invalid_global_register_request_004a63e8");
extern int reserved_registers __asm__("DAT_004bc47c");
extern unsigned int scratch_registers __asm__("DAT_004bc780");
extern int reserved_register_mask __asm__("DAT_004a26d4");
extern unsigned int shift_count_type_class __asm__("DAT_004bc458");
extern int __cdecl backend_type_class(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486135");
extern SdsTypeHeaderCandidate shift_count_type __asm__("DAT_004b4b50");
extern SdsTypeHeaderCandidate signed_char_type_header __asm__("DAT_004b4b48");
extern unsigned int char_type_class __asm__("DAT_004bc454");
unsigned int init_backend_tables() __asm__("FUN_00439929");

unsigned int init_backend_tables()
{
  unsigned int result; // eax
  _DWORD *copy_slot; // [esp+Ch] [ebp-10h]
  char **name_cursor; // [esp+10h] [ebp-Ch]
  _DWORD *copy_cursor; // [esp+14h] [ebp-8h]
  int opcode_slot; // [esp+18h] [ebp-4h]

  copy_cursor = &section_name_copies;
  name_cursor = &section_names;
  do
  {
    copy_slot = copy_cursor++;
    *copy_slot = *name_cursor++;
  }
  while ( *copy_slot );
  init_opcode_classes();
  init_integer_kinds();
  for ( opcode_slot = 0; opcode_slot < 98; ++opcode_slot )
    backend_normalized_opcodes[opcode_slot] = 0;
  ccm1q_ref_004bdb20 = 28;
  ccm1q_ref_004bdb21 = 29;
  ccm1q_ref_004bdb49 = 58;
  ccm1q_ref_004bdb29 = 30;
  ccm1q_ref_004bdb58 = 52;
  ccm1q_ref_004bdb59 = 53;
  ccm1q_ref_004bdb5a = 54;
  ccm1q_ref_004bdb5c = 54;
  ccm1q_ref_004bdb5d = 54;
  ccm1q_ref_004bdb5b = 55;
  ccm1q_ref_004bdb60 = 56;
  ccm1q_ref_004bdb65 = 71;
  ccm1q_ref_004bdb64 = 70;
  ccm1q_ref_004bdb63 = 69;
  ccm1q_ref_004bdb62 = 68;
  ccm1q_ref_004bdb61 = 67;
  init_parent_rule_tables();
  ccm1q_ref_004bdb82 = 0;
  char_type_width = (unsigned __int8)opt_41;
  short_type_width = (unsigned __int8)opt_43;
  int_type_width = (unsigned __int8)opt_44;
  long_type_width = (unsigned __int8)opt_45;
  ccm1q_ref_004bdb8c = (unsigned __int8)opt_46;
  ccm1q_ref_004bdb8e = (unsigned __int8)opt_47;
  ccm1q_ref_004bdb90 = (unsigned __int8)opt_48;
  ccm1q_ref_004bdb92 = -1;
  ccm1q_ref_004bdb94 = -1;
  ccm1q_ref_004bdb98 = -1;
  ccm1q_ref_004bdb96 = -1;
  ccm1q_ref_004bdb9a = (unsigned __int8)opt_41;
  ccm_internal_object_unit = (unsigned __int8)opt_4a;
  ptrf_option = (unsigned __int8)opt_49;
  object_size_option = (unsigned __int8)opt_4c;
  far_call_mode = (unsigned __int8)opt_4d;
  if ( (unsigned __int8)opt_4b > (int)(unsigned __int8)opt_44 )
  {
    sizeof_result_type = (SdsTypeHeaderCandidate *)&unsigned_long_type_header;
    pointer_difference_type = (SdsTypeHeaderCandidate *)long_type_header;
  }
  else
  {
    sizeof_result_type = (SdsTypeHeaderCandidate *)&unsigned_int_type_header;
    pointer_difference_type = (SdsTypeHeaderCandidate *)int_type_header;
  }
  size_type = (int)integer_type_of_size(object_size_option, size_type_signed);
  byte_order_flag = byte_order_word == 1985229328;
  init_target_description();
  set_rule_mode(opt_1f);
  if ( opt_22 )
    char_kind_code ^= 0x20u;
  if ( ((reserved_registers | scratch_registers) & reserved_register_mask) != 0 )
    report_fatal_error(str_invalid_global_register_request);
  reserved_registers |= reserved_register_mask;
  shift_count_type_class = backend_type_class(&shift_count_type);
  result = backend_type_class(&signed_char_type_header);
  char_type_class = result;
  return result;
}
