/* Inverse of test_bit_field (0044fabb), from its code: a bit test (opcode 34) of a bit field
   (header_is_bit_field of its +0x1c operand) becomes the double logical not of the field
   masked: the field's size, container kind and mode word (backend_type_size_bytes,
   bit_field_kind_code, ccm_header_mode_word) give the container's bits and the field's
   shift; the field takes the container type (its own lost), the mask constant
   (low_bit_masks of the size, shifted; make_typed_constant of the container type) is and-ed
   with it (ccm1q_construct_83_85, 83), converted to the container type
   (backend_convert_expression_type), not-ed twice (make_logical_not); the node takes that
   node's words with its own type kept and is crunched with the flags (crunch), the value 1;
   else 0, nothing changed.  So the node, or the trace (the tests, the constant, the and's
   and the conversion's pre-order records, the nots, crunch's and its node state) give the
   node before: opcode 34 with the field at +0x1c; its other words are overwritten: any
   (inv_test_bit_field_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern short ccm_type_widths_bit __asm__("DAT_004bdb80");
extern int low_bit_masks_bit[34] __asm__("DAT_004b5550");
int inv_test_bit_field_member(const unsigned char *test_node, int crunch_flags, int value, const InvDriverCall *calls, int count)
{
  const short *widths = &ccm_type_widths_bit;
  const unsigned char *truth;
  unsigned int field, field_bits, kind, shift;
  if ( !count )
    return !value && test_node[10] != 34;
  if ( calls[0].kind != INV_DRIVER_IS_BIT_FIELD )
    return 0;
  field = calls[0].a;
  if ( !calls[0].value )
    return count == 1 && !value && test_node[10] == 34 && *(const unsigned int *)(test_node + 28) == field;
  if ( count != 11 || value != 1 || calls[1].kind != INV_DRIVER_TYPE_SIZE || calls[1].a != field || calls[2].kind != INV_DRIVER_BIT_FIELD_KIND
       || calls[2].a != field || calls[3].kind != INV_DRIVER_MODE_WORD || calls[3].a != field )
    return 0;
  field_bits = calls[1].value, kind = calls[2].value & 0xff;
  if ( field_bits >= 34 )
    return 0;
  shift = 8 * widths[kind & 15] - (field_bits + (calls[3].value >> 16 & 0xff));
  if ( calls[4].kind != INV_DRIVER_TYPED_CONSTANT || calls[4].a != (unsigned int)low_bit_masks_bit[field_bits] << shift || calls[5].kind != INV_DRIVER_CONSTRUCT
       || calls[5].a != 0x40d0f4 || calls[5].b != 83 || calls[5].c != field || calls[5].d != calls[4].value || calls[6].kind != INV_DRIVER_CONVERT
       || calls[6].a != calls[5].value || calls[6].b != calls[4].b || (calls[6].d & 0xffff) != kind || calls[7].kind != INV_DRIVER_LOGICAL_NOT
       || calls[7].a != calls[6].value || calls[8].kind != INV_DRIVER_LOGICAL_NOT || calls[8].a != calls[7].value )
    return 0;
  truth = (const unsigned char *)calls[8].value;
  return calls[9].kind == INV_DRIVER_CRUNCH && calls[9].a == (unsigned int)test_node && !calls[9].b && (int)calls[9].c == crunch_flags && !calls[9].d
         && !calls[9].e && !calls[9].out && calls[10].kind == INV_DRIVER_CRUNCH_STATE && (int)calls[10].a == (signed char)truth[10]
         && calls[10].b == *(const unsigned int *)(truth + 28) && calls[10].c == *(const unsigned int *)(truth + 32);
}
