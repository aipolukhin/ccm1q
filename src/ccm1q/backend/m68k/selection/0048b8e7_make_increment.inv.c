/* Inverse of make_increment (0048b8e7), from its code: the operand decayed (decay_operand:
   its opcode and word); a scalar (header_is_scalar) without a member pointer
   (derivation_has_kind16) memory read (19) or register (10), else an error (a trap; the C++
   dialect refused).  A memory read's address volatile (ispvol) and without effects
   (has_side_effects) needs no temporary.  A postfix one with effects (has_side_effects): the
   address held in a temporary unless volatile (make_temporary of its type, its copy assigned
   the address: copy_expression_tree, make_assignment 51; the read's address the temporary
   then).  Postfix with opt_62: the value saved in a temporary (make_temporary, both copied,
   make_assignment 51), the operand stepped (make_int_constant 1 or -1, make_assignment 52),
   COMMA(COMMA(save, step), the temporary) (ccm1q_construct_49_50 49); postfix without it: the
   step of a copy (make_assignment 52) appended to the read's pending effects (+0x10: a COMMA
   with those before, or the step alone); prefix: the step itself.  The address's assignment
   first in a COMMA (which takes the pending effects over).  So the operand, the direction, postfix and the trace give the value and
   the pending effects before the call (their record, or none: 0)
   (inv_make_increment_member: 1, 0, or -1 for a trap's path). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char opt_50_dialect_increment __asm__("DAT_004be690");
extern char opt_62_increment __asm__("DAT_004be6a2");

static int record_is(const InvDriverCall *calls, int count, int k, int kind, unsigned int a)
{
  return k < count && calls[k].kind == kind && calls[k].a == a;
}

static int comma(const InvDriverCall *calls, int count, int k, unsigned int left, unsigned int right)
{
  return record_is(calls, count, k, INV_DRIVER_CONSTRUCT, 0x40d010) && calls[k].b == 49 && calls[k].c == left && calls[k].d == right;
}

int inv_make_increment_member(const void *operand, int increment_up, int postfix, const void *value, const InvDriverCall *calls, int count,
                              unsigned int *pending_before)
{
  unsigned int lvalue, address, address_assignment = 0, step = increment_up ? 1u : 0xffffffffu, temporary, saved, stepped, deferred;
  int k = 0, opcode, volatile_address = 0;
  *pending_before = 0;
  if ( opt_50_dialect_increment )
    return -1;
  if ( !record_is(calls, count, k, INV_DRIVER_DECAY, (unsigned int)operand) )
    return 0;
  lvalue = calls[k].value, opcode = (int)(calls[k].c >> 16), address = calls[k].d, ++k;
  if ( !record_is(calls, count, k, INV_DRIVER_IS_SCALAR, lvalue) )
    return 0;
  if ( !calls[k++].value )
    return -1;   /* (invalid operand: ccm_raw_template_message) */
  if ( !record_is(calls, count, k, INV_DRIVER_KIND16, lvalue) )
    return 0;
  if ( calls[k++].value || (opcode != 19 && opcode != 10) )
    return -1;
  if ( opcode == 19 )
  {
    if ( !record_is(calls, count, k, INV_DRIVER_ISPVOL, address) )
      return 0;
    if ( calls[k++].value )
    {
      if ( !record_is(calls, count, k, INV_DRIVER_HAS_SIDE_EFFECTS, address) )
        return 0;
      volatile_address = !calls[k++].value;
    }
  }
  if ( postfix )
  {
    if ( !record_is(calls, count, k, INV_DRIVER_HAS_SIDE_EFFECTS, lvalue) )
      return 0;
    if ( calls[k++].value && !volatile_address )
    {
      if ( !record_is(calls, count, k, INV_DRIVER_MAKE_TEMPORARY, address) || !record_is(calls, count, k + 1, INV_DRIVER_COPY_TREE, calls[k].value)
           || !record_is(calls, count, k + 2, INV_DRIVER_MAKE_ASSIGNMENT, 51) || calls[k + 2].b != calls[k + 1].value || calls[k + 2].c != address )
        return 0;
      address_assignment = calls[k + 2].value, k += 3;
    }
    if ( opt_62_increment )
    {
      if ( !record_is(calls, count, k, INV_DRIVER_MAKE_TEMPORARY, lvalue) || !record_is(calls, count, k + 1, INV_DRIVER_COPY_TREE, lvalue)
           || !record_is(calls, count, k + 2, INV_DRIVER_COPY_TREE, calls[k].value) || !record_is(calls, count, k + 3, INV_DRIVER_MAKE_ASSIGNMENT, 51)
           || calls[k + 3].b != calls[k + 2].value || calls[k + 3].c != calls[k + 1].value || !record_is(calls, count, k + 4, INV_DRIVER_INT_CONSTANT, step)
           || !record_is(calls, count, k + 5, INV_DRIVER_MAKE_ASSIGNMENT, 52) || calls[k + 5].b != lvalue || calls[k + 5].c != calls[k + 4].value
           || !comma(calls, count, k + 6, calls[k + 3].value, calls[k + 5].value) || !comma(calls, count, k + 7, calls[k + 6].value, calls[k].value) )
        return 0;
      temporary = calls[k].value, (void)temporary;
      lvalue = calls[k + 7].value, k += 8;
    }
    else
    {
      if ( !record_is(calls, count, k, INV_DRIVER_INT_CONSTANT, step) || !record_is(calls, count, k + 1, INV_DRIVER_COPY_TREE, lvalue)
           || !record_is(calls, count, k + 2, INV_DRIVER_MAKE_ASSIGNMENT, 52) || calls[k + 2].b != calls[k + 1].value || calls[k + 2].c != calls[k].value )
        return 0;
      deferred = calls[k + 2].value, k += 3;
      saved = deferred;
      if ( k < count && calls[k].kind == INV_DRIVER_CONSTRUCT && calls[k].a == 0x40d010 && calls[k].d == deferred )
      {
        if ( !comma(calls, count, k, calls[k].c, deferred) || !calls[k].c )
          return 0;
        *pending_before = calls[k].c, saved = calls[k].value, ++k;
      }
      if ( !address_assignment && ((const InvNode *)lvalue)->unknown_10 != saved )   /* (the pending effects after: the step appended; a
                                                                                         later COMMA takes them over) */
        return 0;
    }
  }
  else
  {
    if ( !record_is(calls, count, k, INV_DRIVER_INT_CONSTANT, step) || !record_is(calls, count, k + 1, INV_DRIVER_MAKE_ASSIGNMENT, 52)
         || calls[k + 1].b != lvalue || calls[k + 1].c != calls[k].value )
      return 0;
    lvalue = calls[k + 1].value, k += 2;
  }
  stepped = lvalue;
  if ( address_assignment )
  {
    if ( !comma(calls, count, k, address_assignment, stepped) )
      return 0;
    stepped = calls[k++].value;
  }
  return k == count && stepped == (unsigned int)value;
}
