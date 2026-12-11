/* Inverse of typedef_tag_type (0042a96e), from its code: a typedef of a type that is not a
   plain tag (plain_tagged_type) nothing (C++, opt_50: the redefinition check by trap stubs
   here, -1), the value 0; a tag of a named descriptor (struct_descriptor, its name +0x30)
   another than the typedef's name current_function_name: the name looked up
   (nominal_record_unflagged, then ccm_find_internal_symbol 5; the C++ step 004308cc a trap
   stub: -1; found: the "already defined" message, not followed) and a symbol of the
   descriptor's class made (ccm_create_internal_symbol under a nominal record DAT_004bcc74,
   else new_scoped_symbol) with +4 0, flags 0x4008 or-ed and the type copied at +0x18, the
   value 0; a named one of the same name, or one flagged 1 at +0x0b, the value 0; an
   anonymous one (it must be the slot DAT_004bc3f8's descriptor: else the template error)
   gets a new tag symbol (new_scoped_symbol of the "{"-prefixed name, class 0; C++ -1) that
   takes its place everywhere (replace_descriptor) and in the slot, its words +0, +4, +0x10,
   +0x14 and +8 (flag 0x1000000 or-ed), its name cleared; the type's entry 0 that symbol
   (set_derivation_at), the typedef symbol's +0 none, the internal tail it, the type copied
   at its +0x18; an enum (kind 120) whose first member is of class 98 that member's type
   entry 0 too; the value 1.  So the slot before and the trace of those calls are a member
   when the replay gives the calls and the state now (inv_typedef_tag_type_member: 1, or 0;
   -1 unmodelled); each call's effects are its inverse's. */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char opt_50_typedef_tag __asm__("DAT_004be690");
extern char function_name_typedef_tag[] __asm__("DAT_004be4e0");
extern const unsigned int *nominal_record_typedef_tag __asm__("DAT_004bcc74");
extern unsigned int *slot_typedef_tag __asm__("DAT_004bc3f8");
extern const unsigned int *internal_tail_typedef_tag __asm__("DAT_004bc81c");
static const InvDriverCall *trace;
static int trace_count, trace_at;
static const InvDriverCall *expect(int kind)
{
  if ( trace_at >= trace_count || trace[trace_at].kind != kind )
    return 0;
  return &trace[trace_at++];
}
int inv_typedef_tag_type_member(const unsigned int *typedef_symbol, const InvType *header, unsigned int slot_before, int value, const InvDriverCall *calls, int count)
{
  const InvDriverCall *c;
  const unsigned char *descriptor;
  const unsigned int *made, *old;
  trace = calls, trace_count = count, trace_at = 0;
  if ( !(c = expect(INV_DRIVER_PLAIN_TAGGED)) || c->a != (unsigned int)header )
    return 0;
  if ( !c->value )
    return opt_50_typedef_tag ? -1 : trace_at == count && value == 0;
  if ( !(c = expect(INV_DRIVER_STRUCT_DESCRIPTOR)) || c->a != (unsigned int)header )
    return 0;
  descriptor = (const unsigned char *)c->value;
  if ( descriptor[48] )
  {
    if ( strcmp((const char *)descriptor + 48, function_name_typedef_tag) )
    {
      signed char symbol_class = (signed char)descriptor[20];
      if ( !(c = expect(INV_DRIVER_NOMINAL_UNFLAGGED)) )
        return 0;
      if ( c->value )
        return -1;
      if ( !(c = expect(INV_DRIVER_FIND_SYMBOL)) || c->a != 5 )
        return 0;
      if ( !(c = expect(nominal_record_typedef_tag ? INV_DRIVER_CREATE_SYMBOL : INV_DRIVER_NEW_SCOPED)) || c->b != (unsigned int)function_name_typedef_tag
           || (signed char)c->c != symbol_class || (nominal_record_typedef_tag && c->d != 0) )
        return 0;
      made = (const unsigned int *)c->value;
      if ( made[1] || (made[2] & 0x4008) != 0x4008 || memcmp(made + 6, header, 8) )
        return 0;
    }
    return trace_at == count && value == 0;
  }
  if ( descriptor[11] & 1 )
    return trace_at == count && value == 0;
  if ( (unsigned int)descriptor != slot_before )
    return -1;
  if ( opt_50_typedef_tag )
    return -1;
  old = (const unsigned int *)descriptor;
  if ( !(c = expect(INV_DRIVER_NEW_SCOPED)) || c->c != 0 )
    return 0;
  made = (const unsigned int *)c->value;
  if ( !(c = expect(INV_DRIVER_REPLACE_DESCRIPTOR)) || c->a != (unsigned int)slot_typedef_tag || c->b != (unsigned int)made || c->c != slot_before )
    return 0;
  if ( slot_typedef_tag[0] != (unsigned int)made || made[0] != old[0] || made[1] != old[1] || ((const unsigned short *)made)[8] != ((const unsigned short *)old)[8]
       || ((const unsigned char *)made)[20] != ((const unsigned char *)old)[20] || made[2] != (old[2] | 0x1000000u) || ((const unsigned char *)made)[48] )
    return 0;
  if ( !(c = expect(INV_DRIVER_SET_DERIVATION_AT)) || c->a != (unsigned int)header || c->b || c->c || c->d != (unsigned int)made )
    return 0;
  if ( typedef_symbol[0] || internal_tail_typedef_tag != typedef_symbol || memcmp(typedef_symbol + 6, header, 8) )
    return 0;
  if ( ((const unsigned char *)made)[20] == 120 )
  {
    const unsigned int *first = (const unsigned int *)made[0];
    if ( ((const unsigned char *)first)[20] == 98
         && (!(c = expect(INV_DRIVER_SET_DERIVATION_AT)) || c->a != (unsigned int)(first + 6) || c->b || c->c || c->d != (unsigned int)made) )
      return 0;
  }
  return trace_at == count && value == 1;
}
