/* Inverse of repl_param (004055af), from its code: the parameter context's analysis (+0x18;
   none an internal error); with frame pointer mode 1 or 2 its offset (+0x28) less the frame
   link's bytes; its location: a register-or-memory class (102) from its data at event 0
   (get_local_data), else its own class and value; the next action (none an internal error)
   its +0x0c cleared.  With a location: an entry (kind 20) of a register parameter (class 97)
   becomes an assignment (kind 3, +0x18) of the parameter's home (make_register_node of the
   register and the analysis's type) from its frame slot (frame_off of the offset, the type;
   make_indirection; make_assignment 51); a promoted entry (21) becomes the assignment of the
   home (the register, or the frame slot in the type) from the slot read in the promoted type
   (argument_promotion_code: a byte and 0 on the stack) converted back
   (backend_convert_expression_type).  Without a location the entry kind 20.  So the context,
   the trace and the state after give the state before: the offset (after plus the link's
   bytes in those modes), the next action's kind (20 or 21 where rewritten, the same where
   kept, free where set to 20) (inv_repl_param_member: 1, 0, or -1 for the internal errors). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern int frame_link_bytes_param __asm__("DAT_004bc480");
extern char frame_pointer_mode_param __asm__("DAT_004bd6a1");

static int record_is(const InvDriverCall *calls, int count, int k, int kind, unsigned int a)
{
  return k < count && calls[k].kind == kind && calls[k].a == a;
}

/* a frame slot read: frame_off of the offset and a type, its indirection */
static int slot_read(const InvDriverCall *calls, int count, int k, int offset, unsigned int type, int type_bound)
{
  return record_is(calls, count, k, INV_DRIVER_FRAME_OFF, (unsigned int)offset) && (!type_bound || calls[k].b == type)
         && record_is(calls, count, k + 1, INV_DRIVER_MAKE_INDIRECTION, calls[k].value);
}

int inv_repl_param_member(const void *parameter_context, const InvDriverCall *calls, int count, InvParameterEntry *entry)
{
  const SdsCompilerActionCandidate *context = parameter_context, *next;
  const SdsSourceVariableAnalysisCandidate *analysis;
  unsigned int type, work, target, converted, location_value;
  int k = 0, location_class;
  entry->offset_before = 0, entry->kind_before = -1;
  if ( !(analysis = (const SdsSourceVariableAnalysisCandidate *)context->polymorphic_payload_18) || !(next = context->next) )
    return -1;   /* (repl_param: ccm_template_error) */
  entry->offset_before = analysis->parameter_offset_28 + (frame_pointer_mode_param == 1 || frame_pointer_mode_param == 2 ? frame_link_bytes_param : 0);
  if ( analysis->storage_class_14 == 102 )
  {
    if ( !record_is(calls, count, k, INV_DRIVER_LOCAL_DATA, (unsigned int)analysis) || calls[k].b != 0 )
      return 0;
    location_class = (signed char)calls[k].c, location_value = calls[k].d, ++k;
  }
  else
    location_class = analysis->storage_class_14, location_value = analysis->storage_value_04;
  if ( next->polymorphic_0c )
    return 0;
  type = (unsigned int)&analysis->type_header;
  if ( !location_class )
  {
    entry->kind_before = -1;   /* (set to 20: any before) */
    return k == count && next->kind_15 == 20;
  }
  if ( k == count )   /* (kept: not a rewritten entry) */
  {
    entry->kind_before = next->kind_15;
    return next->kind_15 != 21 && (next->kind_15 != 20 || location_class != 97);
  }
  if ( next->kind_15 != 3 )
    return 0;
  if ( record_is(calls, count, k, INV_DRIVER_MAKE_REGISTER, location_value) && calls[k].b == type )
  {
    if ( location_class != 97 || !slot_read(calls, count, k + 1, analysis->parameter_offset_28, type, 1)
         || !record_is(calls, count, k + 3, INV_DRIVER_MAKE_ASSIGNMENT, 51) || calls[k + 3].b != calls[k].value || calls[k + 3].c != calls[k + 2].value
         || k + 4 != count || next->polymorphic_payload_18 != calls[k + 3].value )
      return 0;
    entry->kind_before = 20;
    return 1;
  }
  if ( k >= count || calls[k].kind != INV_DRIVER_PROMOTION )
    return 0;
  work = calls[k].a, ++k;   /* (the analysis's type copied on the stack) */
  if ( location_class == 97 )
  {
    if ( !record_is(calls, count, k, INV_DRIVER_MAKE_REGISTER, location_value) || calls[k].b != work )
      return 0;
    target = calls[k++].value;
  }
  else
  {
    if ( !slot_read(calls, count, k, analysis->parameter_offset_28, work, 1) )
      return 0;
    target = calls[k + 1].value, k += 2;
  }
  if ( !slot_read(calls, count, k, analysis->parameter_offset_28, 0, 0) || !record_is(calls, count, k + 2, INV_DRIVER_CONVERT, calls[k + 1].value)
       || calls[k + 2].b != work )
    return 0;
  converted = calls[k + 2].value, k += 3;
  if ( !record_is(calls, count, k, INV_DRIVER_MAKE_ASSIGNMENT, 51) || calls[k].b != target || calls[k].c != converted || k + 1 != count
       || next->polymorphic_payload_18 != calls[k].value )
    return 0;
  entry->kind_before = 21;
  return 1;
}
