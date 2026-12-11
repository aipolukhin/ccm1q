/* Inverse of begin_unit (00439beb), from its code: unit_symbol and labels_used cleared; an
   included unit (include_mode): include_unit_flag set, the unit symbol (class 110) of the
   source's base name (path_basename, ccm_create_internal_symbol into unit_symbol), the value
   note_source_directory's; else the debug mode (opt_32: 1 with opt_34, else 2; none 0),
   output_base_name the input path (or source when no driver pass is active), the source's
   base name's symbol (class 112) given the mode (+4), its
   directory noted, the output opened (open_assembly_output), then reset_name_list,
   init_mode_stack, clear_float_constants, init_unit_modes, reset_internal_labels,
   init_frame_register_nodes, set_mode (current_section 8), the section names copied from
   their copies up to the null one, set_alignment_ceiling(0), set_alignment_floor(0), the value
   exchange_unit_flag(0)'s, return_label, current_function_symbol and ccm_busy_register_mask
   cleared.  So the trace (the callees' records) and the state after give the source and the
   mode (inv_begin_unit_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern int unit_symbol_unit __asm__("DAT_004bdb7c");
extern char labels_used_unit __asm__("DAT_004bd6f8");
extern char include_unit_flag_unit __asm__("DAT_004bdb02");
extern char opt_32_unit __asm__("DAT_004be672");
extern char opt_34_unit __asm__("DAT_004be674");
extern char output_base_name_unit[] __asm__("DAT_004bd700");
extern const char *translation_unit_input_name;
extern char *section_names_unit[] __asm__("DAT_004be5e0");
extern char *section_name_copies_unit[] __asm__("DAT_004be610");
extern int current_section_unit __asm__("DAT_004bd604");
extern int return_label_unit __asm__("DAT_004bd6ac");
extern int current_function_symbol_unit __asm__("DAT_004bd6a8");
extern unsigned int busy_register_mask_unit __asm__("DAT_004bdc48");

static int step_is(const InvDriverCall *calls, int count, int k, unsigned int address, unsigned int argument)
{
  return k < count && calls[k].kind == INV_DRIVER_UNIT_STEP && calls[k].a == address && calls[k].b == argument;
}

int inv_begin_unit_member(const char *source, int include_mode, int value, const InvDriverCall *calls, int count)
{
  static const unsigned int steps[6] = {0x4547c1, 0x4548ae, 0x441450, 0x478270, 0x4057e0, 0x467fe1};
  int k = 0, j, debug_mode = opt_32_unit ? (opt_34_unit ? 1 : 2) : 0;
  const unsigned char *symbol;
  if ( labels_used_unit || (!include_mode && unit_symbol_unit) )
    return 0;
  if ( k >= count || calls[k].kind != INV_DRIVER_BASENAME || calls[k].a != (unsigned int)source )
    return 0;
  if ( ++k >= count || calls[k].kind != INV_DRIVER_CREATE_SYMBOL || calls[k].b != calls[k - 1].value || calls[k].c != (include_mode ? 110u : 112u) || calls[k].d )
    return 0;
  symbol = (const unsigned char *)calls[k].value;
  if ( include_mode )
  {
    if ( !include_unit_flag_unit || calls[k].a != (unsigned int)&unit_symbol_unit || unit_symbol_unit != (int)(unsigned int)symbol )
      return 0;
    ++k;
    return step_is(calls, count, k, 0x47b315, (unsigned int)source) && k + 1 == count && value == (int)calls[k].value;
  }
  const char *output_source = translation_unit_input_name ? translation_unit_input_name : source;
  if ( !symbol || *(const int *)(symbol + 4) != debug_mode || strcmp(output_base_name_unit, output_source)
       || !step_is(calls, count, ++k, 0x47b315, (unsigned int)source) )
    return 0;
  if ( ++k >= count || calls[k].kind != INV_DRIVER_OPEN_OUTPUT )
    return 0;
  for ( j = 0; j < 6; ++j )
    if ( !step_is(calls, count, ++k, steps[j], 0) )
      return 0;
  if ( current_section_unit != 8 )   /* (set_mode) */
    return 0;
  for ( j = 0; section_names_unit[j] == section_name_copies_unit[j]; ++j )
    if ( !section_names_unit[j] )
      break;
  if ( section_names_unit[j] != section_name_copies_unit[j] )
    return 0;
  if ( ++k >= count || calls[k].kind != INV_DRIVER_ALIGN_CEILING || calls[k].a || !step_is(calls, count, ++k, 0x454772, 0) || !step_is(calls, count, ++k, 0x454799, 0) )
    return 0;
  return k + 1 == count && value == (int)calls[k].value && !return_label_unit && !current_function_symbol_unit && !busy_register_mask_unit;
}
