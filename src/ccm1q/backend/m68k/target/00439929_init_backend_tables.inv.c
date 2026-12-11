/* Inverse of init_backend_tables (00439929), from its code: the section names copied up to
   the first empty one (into section_name_copies), the opcode classes and integer kinds
   initialized (init_opcode_classes, init_integer_kinds), the normalized opcodes cleared and
   sixteen of them set, the parent rule tables built (init_parent_rule_tables), the type
   widths and the object, pointer and call options taken from the options block (opt_41..
   opt_4d), the sizeof and pointer difference types by long's width over int's (opt_4b), the
   size type (integer_type_of_size), the byte order flag, the target described
   (init_target_description), the rule mode set (set_rule_mode of opt_1f), char's kind made
   unsigned under opt_22, the reserved registers given the -r ones (a reserved or scratch one
   among them: the fatal message, a trap stub: -1), and the shift count and char type classes
   (backend_type_class); the value char's class.  So the state after and the trace (the
   calls' records) hold; char's kind before is the one after with 0x20 flipped back under
   opt_22; the words set before are overwritten: any (inv_init_backend_tables_holds: 1 and
   char's kind before, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char *section_name_copies_backend[] __asm__("DAT_004be610");
extern char *section_names_backend[] __asm__("DAT_004be5e0");
extern char backend_normalized_opcodes_backend[98] __asm__("DAT_004bdb10");
extern short type_widths_backend[14] __asm__("DAT_004bdb80");
extern unsigned char opt_41_48_backend[8] __asm__("DAT_004be681");
extern short ccm_internal_object_unit_backend __asm__("DAT_004bdb78");
extern short ptrf_option_backend __asm__("DAT_004bdb7a");
extern short object_size_option_backend __asm__("DAT_004bd6fc");
extern short far_call_mode_backend __asm__("DAT_004bd6fa");
extern unsigned char opt_49_backend __asm__("DAT_004be689");
extern unsigned char opt_4a_backend __asm__("DAT_004be68a");
extern unsigned char opt_4b_backend __asm__("DAT_004be68b");
extern unsigned char opt_4c_backend __asm__("DAT_004be68c");
extern unsigned char opt_4d_backend __asm__("DAT_004be68d");
extern unsigned int sizeof_result_type_backend __asm__("DAT_004bd6f4");
extern unsigned int pointer_difference_type_backend __asm__("DAT_004bdb04");
extern unsigned char unsigned_long_type_header_backend[8] __asm__("DAT_004b4b80");
extern unsigned char long_type_header_backend[8] __asm__("DAT_004b4b78");
extern unsigned char unsigned_int_type_header_backend[8] __asm__("DAT_004b4b70");
extern unsigned char int_type_header_backend[8] __asm__("DAT_004b4b68");
extern unsigned int size_type_backend __asm__("DAT_004bdb74");
extern char size_type_signed_backend __asm__("DAT_004ac188");
extern char byte_order_backend __asm__("DAT_004bdb03");
extern int byte_order_word_backend __asm__("DAT_004abcb8");
extern char opt_1f_backend __asm__("DAT_004be65f");
extern char opt_22_backend __asm__("DAT_004be662");
extern int char_kind_code_backend __asm__("DAT_004b4b3c");
extern int reserved_registers_backend __asm__("DAT_004bc47c");
extern unsigned int scratch_registers_backend __asm__("DAT_004bc780");
extern int reserved_register_mask_backend __asm__("DAT_004a26d4");
extern unsigned int shift_count_type_class_backend __asm__("DAT_004bc458");
extern unsigned char shift_count_type_backend[8] __asm__("DAT_004b4b50");
extern unsigned char signed_char_type_header_backend[8] __asm__("DAT_004b4b48");
extern unsigned int char_type_class_backend __asm__("DAT_004bc454");
static const unsigned char normalized_slots_backend[16][2] = {{16, 28}, {17, 29}, {57, 58}, {25, 30}, {72, 52}, {73, 53}, {74, 54}, {76, 54}, {77, 54},
                                                              {75, 55}, {80, 56}, {85, 71}, {84, 70}, {83, 69}, {82, 68}, {81, 67}};
int inv_init_backend_tables_holds(unsigned int value, const InvDriverCall *calls, int count, int *char_kind_before)
{
  int k, q, set;
  for ( q = 0; ; ++q )   /* (the copies up to the first empty one) */
  {
    if ( section_name_copies_backend[q] != section_names_backend[q] )
      return 0;
    if ( !section_names_backend[q] )
      break;
  }
  for ( q = 0; q < 98; ++q )
  {
    for ( set = 0, k = 0; k < 16; ++k )
      if ( normalized_slots_backend[k][0] == q )
        set = normalized_slots_backend[k][1];
    if ( backend_normalized_opcodes_backend[q] != set )
      return 0;
  }
  if ( type_widths_backend[1] || type_widths_backend[2] != opt_41_48_backend[0] || type_widths_backend[3] != opt_41_48_backend[2]
       || type_widths_backend[4] != opt_41_48_backend[3] || type_widths_backend[5] != opt_41_48_backend[4] || type_widths_backend[6] != opt_41_48_backend[5]
       || type_widths_backend[7] != opt_41_48_backend[6] || type_widths_backend[8] != opt_41_48_backend[7] || type_widths_backend[9] != -1
       || type_widths_backend[10] != -1 || type_widths_backend[11] != -1 || type_widths_backend[12] != -1 || type_widths_backend[13] != opt_41_48_backend[0] )
    return 0;
  if ( ccm_internal_object_unit_backend != opt_4a_backend || ptrf_option_backend != opt_49_backend || object_size_option_backend != opt_4c_backend
       || far_call_mode_backend != opt_4d_backend )
    return 0;
  if ( opt_4b_backend > opt_41_48_backend[3] ? sizeof_result_type_backend != (unsigned int)unsigned_long_type_header_backend
                                               || pointer_difference_type_backend != (unsigned int)long_type_header_backend
                                             : sizeof_result_type_backend != (unsigned int)unsigned_int_type_header_backend
                                               || pointer_difference_type_backend != (unsigned int)int_type_header_backend )
    return 0;
  if ( byte_order_backend != (byte_order_word_backend == 1985229328) )
    return 0;
  if ( count != 8 || calls[0].kind != INV_DRIVER_INIT_OPCODE_CLASSES || calls[1].kind != INV_DRIVER_INIT_INTEGER_KINDS || calls[2].kind != INV_DRIVER_INIT_PARENT_RULES
       || calls[3].kind != INV_DRIVER_INTEGER_TYPE_OF_SIZE || (int)calls[3].a != object_size_option_backend || (int)calls[3].b != size_type_signed_backend
       || calls[3].value != size_type_backend || calls[4].kind != INV_DRIVER_INIT_TARGET || calls[5].kind != INV_DRIVER_SET_RULE_MODE
       || (int)calls[5].a != opt_1f_backend )
    return 0;
  if ( (reserved_registers_backend & reserved_register_mask_backend) != reserved_register_mask_backend )
    return 0;
  if ( calls[6].kind != INV_DRIVER_TYPE_CLASS || calls[6].a != (unsigned int)shift_count_type_backend || calls[6].value != shift_count_type_class_backend
       || calls[7].kind != INV_DRIVER_TYPE_CLASS || calls[7].a != (unsigned int)signed_char_type_header_backend || calls[7].value != char_type_class_backend )
    return 0;
  *char_kind_before = opt_22_backend ? char_kind_code_backend ^ 0x20 : char_kind_code_backend;
  return value == char_type_class_backend;
}
