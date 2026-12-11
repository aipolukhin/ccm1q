/* Inverse of allocate_member_offset (004345e8), from its code: the byte count advanced for a
   member or parameter of the type by the mode: 6 (a union member) the count the larger of
   it and the type's size (backend_type_size_bytes), the value 0; 5 (a struct member) the
   count aligned to the type's alignment (type_alignment; 4 taken as 2 under opt_36), the
   value it, then the size added; another mode (a parameter) the value the count, the size
   added (C++, opt_50: 0042f647 and 0042f113, trap stubs here: -1), a promoted type
   (argument_promotion_code's low nibble) unlike its own (type_base_code, an enum's
   enum_kind_code) the widths' difference (DAT_004bdb80) added and the value moved to the
   low part (low_part_offset of a header of the promoted kind; -1: the value negated); the
   count aligned to the stack alignment (DAT_004bc810); with homes on (not DAT_004be754)
   mode 3 with a context its parameter declared (add_param_decl of the context's symbol and
   the value's magnitude), else with home frames (DAT_004be700), an output and a named
   context symbol add_home_arg (a trap stub here: -1).  The alignments are powers of two
   (the loop's least count above with those bits clear is the count rounded up; another
   mask -1).  So the count before and now and the trace of those calls are a member when
   the replay gives the calls, the count and the value (inv_allocate_member_offset_member:
   1, or 0); each call's value is its inverse's. */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char opt_36_offset __asm__("DAT_004be676");
extern char opt_50_offset __asm__("DAT_004be690");
extern short type_widths_offset[16] __asm__("DAT_004bdb80");
extern int stack_alignment_offset __asm__("DAT_004bc810");
extern int home_frames_off_offset __asm__("DAT_004be754");
extern char home_frames_wanted_offset __asm__("DAT_004be700");
extern const void *asm_output_offset __asm__("DAT_004a26c0");
static const InvDriverCall *trace;
static int trace_count, trace_at;
static const InvDriverCall *expect(int kind, unsigned int a)
{
  if ( trace_at >= trace_count || trace[trace_at].kind != kind || trace[trace_at].a != a )
    return 0;
  return &trace[trace_at++];
}
static int round_up(int count, int mask, int *ok)
{
  if ( mask & (mask + 1) )
    return *ok = 0, count;
  return (count + mask) & ~mask;
}
int inv_allocate_member_offset_member(int before, int after, const InvType *header, int mode, void **context, int value, const InvDriverCall *calls, int count)
{
  const InvDriverCall *c;
  int now = before, v11, ok = 1;
  trace = calls, trace_count = count, trace_at = 0;
  if ( mode == 6 )
  {
    if ( !(c = expect(INV_DRIVER_TYPE_SIZE, (unsigned int)header)) )
      return 0;
    if ( now < (int)c->value )
      now = (int)c->value;
    return trace_at == count && after == now && value == 0;
  }
  if ( mode == 5 )
  {
    int alignment;
    if ( !(c = expect(INV_DRIVER_TYPE_ALIGNMENT, (unsigned int)header)) )
      return 0;
    alignment = (int)c->value;
    if ( opt_36_offset && alignment == 4 )
      alignment = 2;
    now = round_up(now, alignment - 1, &ok);
    if ( !ok )
      return -1;
    v11 = now;
    if ( !(c = expect(INV_DRIVER_TYPE_SIZE, (unsigned int)header)) )
      return 0;
    now += (int)c->value;
    return trace_at == count && after == now && value == v11;
  }
  if ( opt_50_offset )
    return -1;
  v11 = now;
  if ( !(c = expect(INV_DRIVER_TYPE_SIZE, (unsigned int)header)) )
    return 0;
  now += (int)c->value;
  if ( !(c = expect(INV_DRIVER_PROMOTION, (unsigned int)header)) )
    return 0;
  {
    int promoted = (int)c->value & 15;
    if ( promoted )
    {
      int own;
      if ( !(c = expect(INV_DRIVER_BASE_CODE, (unsigned int)header)) )
        return 0;
      own = (int)c->value;
      if ( own != promoted )
      {
        if ( own == 9 )
        {
          if ( !(c = expect(INV_DRIVER_ENUM_KIND, (unsigned int)header)) )
            return 0;
          own = (int)c->value & 15;
        }
        if ( own != promoted )
        {
          if ( own < 0 || own > 15 || !(c = expect(INV_DRIVER_LOW_PART, (unsigned int)header)) )
            return own < 0 || own > 15 ? -1 : 0;
          now += type_widths_offset[promoted] - type_widths_offset[own];
          v11 = (int)c->value == -1 ? -v11 : v11 + (int)c->value;
        }
      }
    }
  }
  now = round_up(now, stack_alignment_offset - 1, &ok);
  if ( !ok )
    return -1;
  if ( !home_frames_off_offset && mode == 3 && context )
  {
    if ( !(c = expect(INV_DRIVER_PARAM_DECL, (unsigned int)*context)) || (int)c->b != (v11 < 0 ? -v11 : v11) )
      return 0;
  }
  else if ( !home_frames_off_offset && home_frames_wanted_offset && asm_output_offset && context && (((const unsigned char *)*context)[8] & 0x40)
            && ((const char *)*context)[48] )
    return -1;
  return trace_at == count && after == now && value == v11;
}
