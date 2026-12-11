/* Inverse of make_conditional (004101bc), from its code: the condition and both values decayed
   (decay_operand: their opcodes, flags and words); the values' arithmetic conversion code
   (arithmetic_conversion_code): with one both converted to that kind (backend_convert_expression_type
   to a work type of the code's byte, on the stack); with none, unless both void
   (header_is_void), two structs (type_base_code 10) assignable in mode 0, two pointers
   (header_is_pointer) in mode 4, two member pointers (derivation_has_kind16) in mode 1
   (types_assignable; else the messages: traps), an integer constant 0 (header_is_integer) with
   a pointer converted to the pointer's type, or the pointer with a 0 on the other side
   likewise (else a trap).  The condition tested twice (make_logical_not of make_logical_not);
   not a constant: a conditional node (make_ternary_node 96, the first value's type, on the
   stack) of the test and the values, swapped under a third not when only the second is a
   constant; a constant: its word picks a value.  So the operands and the trace give the value
   (inv_make_conditional_member: 1, 0, or -1 for a trap's path and the C++ dialect). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char opt_50_dialect_conditional __asm__("DAT_004be690");

static int record_is(const InvDriverCall *calls, int count, int k, int kind, unsigned int a)
{
  return k < count && calls[k].kind == kind && calls[k].a == a;
}

/* a conversion of a node to a work type (its first word given): the node converted, its opcode */
static int converted(const InvDriverCall *calls, int count, int k, unsigned int node, unsigned int word, unsigned int *work, unsigned int *result, int *opcode)
{
  if ( !record_is(calls, count, k, INV_DRIVER_CONVERT, node) || (calls[k].d & 0xffff) != word || (*work && calls[k].b != *work) )
    return 0;
  *work = calls[k].b, *result = calls[k].value, *opcode = (int)(calls[k].e >> 16);
  return 1;
}

int inv_make_conditional_member(const void *condition, const void *first, const void *second, const void *value, const InvDriverCall *calls, int count)
{
  unsigned int test, node, other, work = 0, code, tested, swapped_test;
  int k = 0, node_opcode, other_opcode, node_plain_zero, other_plain_zero, mode, both_void = 0;
  if ( opt_50_dialect_conditional )
    return -1;
  if ( !record_is(calls, count, 0, INV_DRIVER_DECAY, (unsigned int)condition) || !record_is(calls, count, 1, INV_DRIVER_DECAY, (unsigned int)first)
       || !record_is(calls, count, 2, INV_DRIVER_DECAY, (unsigned int)second) )
    return 0;
  test = calls[0].value;
  node = calls[1].value, node_opcode = (int)(calls[1].c >> 16), node_plain_zero = node_opcode == 8 && !(calls[1].c & 8) && !calls[1].d;
  other = calls[2].value, other_opcode = (int)(calls[2].c >> 16), other_plain_zero = other_opcode == 8 && !(calls[2].c & 8) && !calls[2].d;
  k = 3;
  if ( !record_is(calls, count, k, INV_DRIVER_ARITH_CODE, node) || calls[k].b != other )
    return 0;
  code = calls[k++].value & 0xff;
  if ( code )
  {
    if ( !converted(calls, count, k, node, code, &work, &node, &node_opcode) || !converted(calls, count, k + 1, other, code, &work, &other, &other_opcode) )
      return 0;
    k += 2;
  }
  else
  {
    if ( !record_is(calls, count, k, INV_DRIVER_IS_VOID, node) )
      return 0;
    if ( calls[k++].value )
    {
      if ( !record_is(calls, count, k, INV_DRIVER_IS_VOID, other) )
        return 0;
      both_void = (int)calls[k++].value;
    }
    if ( !both_void )
    {
      mode = -1;
      if ( !record_is(calls, count, k, INV_DRIVER_BASE_CODE, node) )
        return 0;
      if ( calls[k++].value == 10 )
      {
        if ( !record_is(calls, count, k, INV_DRIVER_BASE_CODE, other) )
          return 0;
        if ( calls[k++].value == 10 )
          mode = 0;
      }
      if ( mode < 0 )
      {
        if ( !record_is(calls, count, k, INV_DRIVER_IS_POINTER, node) )
          return 0;
        if ( calls[k++].value )
        {
          if ( !record_is(calls, count, k, INV_DRIVER_IS_POINTER, other) )
            return 0;
          if ( calls[k++].value )
            mode = 4;
        }
      }
      if ( mode < 0 )
      {
        if ( !record_is(calls, count, k, INV_DRIVER_KIND16, node) )
          return 0;
        if ( calls[k++].value )
        {
          if ( !record_is(calls, count, k, INV_DRIVER_KIND16, other) )
            return 0;
          if ( calls[k++].value )
            mode = 1;
        }
      }
      if ( mode >= 0 )
      {
        if ( !record_is(calls, count, k, INV_DRIVER_TYPES_ASSIGNABLE, node) || calls[k].b != other || calls[k].c != (unsigned int)mode )
          return 0;
        if ( !calls[k++].value )
          return -1;   /* (the types differ: ccm_raw_template_message) */
      }
      else
      {
        int converted_first = 0;
        if ( node_plain_zero )
        {
          if ( !record_is(calls, count, k, INV_DRIVER_IS_INTEGER, node) )
            return 0;
          if ( calls[k++].value )
          {
            if ( !record_is(calls, count, k, INV_DRIVER_IS_POINTER, other) )
              return 0;
            converted_first = (int)calls[k++].value;
          }
        }
        if ( converted_first )
        {
          if ( !converted(calls, count, k, node, *(const unsigned short *)other, &work, &node, &node_opcode) )
            return 0;
          ++k;
        }
        else
        {
          if ( !other_plain_zero )
            return -1;   /* (invalid type combination) */
          if ( !record_is(calls, count, k, INV_DRIVER_IS_INTEGER, other) )
            return 0;
          if ( !calls[k++].value )
            return -1;
          if ( !record_is(calls, count, k, INV_DRIVER_IS_POINTER, node) )
            return 0;
          if ( !calls[k++].value )
            return -1;
          if ( !converted(calls, count, k, other, *(const unsigned short *)node, &work, &other, &other_opcode) )
            return 0;
          ++k;
        }
      }
    }
  }
  if ( !record_is(calls, count, k, INV_DRIVER_LOGICAL_NOT, test) || !record_is(calls, count, k + 1, INV_DRIVER_LOGICAL_NOT, calls[k].value) )
    return 0;
  tested = calls[k + 1].value, k += 2;
  if ( ((const InvNode *)tested)->opcode_0a == 8 && !(((const InvNode *)tested)->flags_08 & 8) )
    return k == count && (unsigned int)value == (((const InvNode *)tested)->left_1c ? node : other);
  swapped_test = tested;
  if ( node_opcode != 8 && other_opcode == 8 )
  {
    if ( !record_is(calls, count, k, INV_DRIVER_LOGICAL_NOT, tested) )
      return 0;
    swapped_test = calls[k++].value;
    return record_is(calls, count, k, INV_DRIVER_MAKE_TERNARY, 96) && calls[k].b == swapped_test && calls[k].c == other && calls[k].d == node
           && calls[k].value == (unsigned int)value && k + 1 == count;
  }
  return record_is(calls, count, k, INV_DRIVER_MAKE_TERNARY, 96) && calls[k].b == tested && calls[k].c == node && calls[k].d == other
         && calls[k].value == (unsigned int)value && k + 1 == count;
}
