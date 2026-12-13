#include "compiler_abi.h"
#include "options_file.h"
#include "statement_allocation.h"
#include "flow_lists.h"
#include "ir_action_codes.h"
#include "symbol_kinds.h"

SdsBitmapChunk *bv_new(unsigned int bit_extent, int fill_ones);
extern unsigned int statement_count;
extern SdsSourceScopeOwner *scope_owner_list;
void bv_cpy(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
unsigned int bv_set(SdsBitmapChunk *head, unsigned int bit_index, int nonzero_value);
void bv_sub(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
int bv_count_bits(unsigned int *);
extern SdsSourceFlowBlock *ccm1q_flow_tail;
int print_live_bit(const SdsSourceVariableAnalysis *, unsigned int, const char *);
extern char str_ldl_1_lbl[];
unsigned int *remove_life(unsigned int *, unsigned int *);
extern char str_ldl_3_lll[];
extern char str_ldl_2_llb[];
extern char str_ldb_2_lld[];
extern char str_ldb_1_lbd[];
extern char str_lde_2_lld[];
extern char str_lde_1_lbd[];
extern char str_bbl_2_bll[];
extern char str_bbl_1_blb[];
extern char str_bbb_1_bld[];
extern char str_bbe_1_bld[];
extern char str_bdl_1_blb[];
extern char str_bdl_2_bll[];
int set_tagged_word(int, char, int);
extern char str_bdb_1_bld[];
int add_sclife(int, int, int, unsigned int event_index, int);
extern char str_bde_1_bld[];
extern char str_dbl_1_dlb[];
extern char str_dbl_2_dll[];
extern char str_dbb_1_dld[];
extern char str_dbe_1_dld[];
int ccm_template_error(char *Source);
extern char str_extend_lives[];
int bv_test(unsigned int *, unsigned int);
SdsSourceBinding *common_binding_of_sources(int, int, SdsSourceScopeOwner *owner);
int home_fits_entry(int, int, int, unsigned int *, int *);
SdsSourceBinding *successor_binding(int *, int, SdsSourceScopeOwner *owner);
int lib_printf(const char *const Format, ...);
extern char str_variants_passes_cha[];
#define LIFE_STATES(previous, current, next) (((previous) * 8 + (current)) * 8 + (next))

int extend_lives(void)
{
  int result;
  int home_kind;
  unsigned int bit_index;
  SdsSourceBinding *chosen_binding;
  int home_place;
  SdsSourceStatement *statement;
  SdsLifeWindow window;
  int bits_left;
  struct SdsSourceBinding *each_binding;
  SdsSourceVariableAnalysis *variable;
  int variants;
  SdsSourceScopeOwner *scope_owner;
  int owners_extended;
  SdsBitmapChunk *destination;
  SdsSourceFlowBlock *block;
  int changes;
  int changed;

  variants = 0;
  changes = 0;
  destination = bv_new(statement_count, 0);
  owners_extended = 0;
  for ( scope_owner = scope_owner_list; scope_owner; scope_owner = scope_owner->next_in_source_owner_list )
  {
    variable = scope_owner->source_analysis_or_payload;
    if ( scope_owner->source_cost_kind != 19 && scope_owner->membership_index != -1 )
    {
      if ( variable->storage_class == SDS_SYMBOL_SPLIT_OBJECT && !(variable->flags & SDS_SYMBOL_SUPPRESS_OUTPUT) )
      {
        ++owners_extended;
        if ( variable->lifetime_descriptor )
          bv_cpy(destination, variable->lifetime_descriptor->bitmap);
        bv_set(destination, statement_count - 1, 1);
        for ( each_binding = scope_owner->first_binding; each_binding; each_binding = each_binding->next_in_owner_list_candidate )
        {
          if ( !each_binding->redirect_binding )
            bv_sub(destination, each_binding->statement_index_bitmap);
        }
        bits_left = bv_count_bits((unsigned int *)destination);
        if ( bits_left )
        {
          do
          {
            ++variants;
            changed = 0;
            window.next.event_index = -1;
            window.current.event_index = -1;
            window.previous.event_index = -1;
            window.next.event = 0;
            window.current.event = 0;
            window.previous.event = 0;
            for ( block = ccm1q_flow_tail; block; block = block->next_in_flow_order )
            {
              for ( statement = block->first_statement; statement; statement = statement->next )
              {
                bit_index = statement->statement_index;
                if ( bv_test((unsigned int *)destination, bit_index)
                  && ((SdsAction *)statement->action_or_context)->kind != SDS_ACTION_INLINE_ASSEMBLY
                  && ((chosen_binding = common_binding_of_sources((int)block, (int)statement, scope_owner)) != 0 && home_fits_entry((int)scope_owner, (int)chosen_binding, (int)statement, (unsigned int *)&home_kind, &home_place)
                   || (chosen_binding = successor_binding((int *)block, (int)statement, scope_owner)) != 0 && home_fits_entry((int)scope_owner, (int)chosen_binding, (int)statement, (unsigned int *)&home_kind, &home_place)) )
                {
                  bv_set(chosen_binding->statement_index_bitmap, bit_index, 1);
                  bv_set(destination, bit_index, 0);
                  --bits_left;
                  record_statement_home(statement, home_kind, home_place);
                  slide_life_window(&window, variable, bit_index, scope_owner);
                  switch ( LIFE_STATES(window.previous.kind, window.current.kind, window.next.kind) )
                  {
                    case LIFE_STATES(SDS_LIFE_HAS_LOCATION, SDS_LIFE_LOCATION_END, SDS_LIFE_HAS_LOCATION):
                      if ( window.previous.binding == chosen_binding )
                      {
                        if ( compiler_options.trace_lifetime_extension )
                          print_live_bit(variable, bit_index, str_ldl_1_lbl);
                        remove_life((unsigned int *)variable, (unsigned int *)window.current.event);
                        window.current.kind = SDS_LIFE_NO_EVENT;
                      }
                      else
                      {
                        if ( window.next.binding != chosen_binding )
                        {
                          if ( compiler_options.trace_lifetime_extension )
                            print_live_bit(variable, bit_index, str_ldl_3_lll);
                          goto update_home_location;
                        }
                        if ( compiler_options.trace_lifetime_extension )
                          print_live_bit(variable, bit_index, str_ldl_2_llb);
                        remove_life((unsigned int *)variable, (unsigned int *)window.current.event);
                        set_record_event(window.next.event, bit_index);
                        window.current.kind = SDS_LIFE_HAS_LOCATION;
                        window.current.event = window.next.event;
                        window.current.binding = chosen_binding;
                        window.next.kind = SDS_LIFE_NO_EVENT;
                      }
                      break;
                    case LIFE_STATES(SDS_LIFE_HAS_LOCATION, SDS_LIFE_LOCATION_END, SDS_LIFE_NO_EVENT):
                      if ( window.previous.binding != chosen_binding )
                      {
                        if ( compiler_options.trace_lifetime_extension )
                          print_live_bit(variable, bit_index, str_ldb_2_lld);
                        goto move_lifetime_end_and_insert_home;
                      }
                      if ( compiler_options.trace_lifetime_extension )
                        print_live_bit(variable, bit_index, str_ldb_1_lbd);
                      set_record_event(window.current.event, bit_index + 1);
                      window.current.kind = SDS_LIFE_NO_EVENT;
                      window.next.kind = SDS_LIFE_LOCATION_END;
                      window.next.event = window.current.event;
                      break;
                    case LIFE_STATES(SDS_LIFE_HAS_LOCATION, SDS_LIFE_LOCATION_END, SDS_LIFE_PAST_FUNCTION_END):
                      if ( window.previous.binding != chosen_binding )
                      {
                        if ( compiler_options.trace_lifetime_extension )
                          print_live_bit(variable, bit_index, str_lde_2_lld);
                        goto update_home_until_block_exit;
                      }
                      if ( compiler_options.trace_lifetime_extension )
                        print_live_bit(variable, bit_index, str_lde_1_lbd);
                      window.current.kind = SDS_LIFE_NO_EVENT;
                      window.next.kind = SDS_LIFE_MARKED_FUNCTION_END;
                      remove_life((unsigned int *)variable, (unsigned int *)window.current.event);
                      break;
                    case LIFE_STATES(SDS_LIFE_NO_EVENT, SDS_LIFE_NO_EVENT, SDS_LIFE_HAS_LOCATION):
                      if ( window.next.binding != chosen_binding )
                      {
                        if ( compiler_options.trace_lifetime_extension )
                          print_live_bit(variable, bit_index, str_bbl_2_bll);
                        goto insert_home_at_current_event;
                      }
                      if ( compiler_options.trace_lifetime_extension )
                        print_live_bit(variable, bit_index, str_bbl_1_blb);
                      set_record_event(window.next.event, bit_index);
                      window.current.kind = SDS_LIFE_HAS_LOCATION;
                      window.current.binding = chosen_binding;
                      window.current.event = window.next.event;
                      window.next.kind = SDS_LIFE_NO_EVENT;
                      break;
                    case LIFE_STATES(SDS_LIFE_NO_EVENT, SDS_LIFE_NO_EVENT, SDS_LIFE_NO_EVENT):
                      if ( compiler_options.trace_lifetime_extension )
                        print_live_bit(variable, bit_index, str_bbb_1_bld);
                      goto insert_home_and_lifetime_end;
                    case LIFE_STATES(SDS_LIFE_NO_EVENT, SDS_LIFE_NO_EVENT, SDS_LIFE_PAST_FUNCTION_END):
                      if ( compiler_options.trace_lifetime_extension )
                        print_live_bit(variable, bit_index, str_bbe_1_bld);
                      goto insert_home_until_block_exit;
                    case LIFE_STATES(SDS_LIFE_NO_EVENT, SDS_LIFE_LOCATION_END, SDS_LIFE_HAS_LOCATION):
                      if ( window.next.binding == chosen_binding )
                      {
                        if ( compiler_options.trace_lifetime_extension )
                          print_live_bit(variable, bit_index, str_bdl_1_blb);
                        remove_life((unsigned int *)variable, (unsigned int *)window.current.event);
                        set_record_event(window.next.event, bit_index);
                        window.current.kind = SDS_LIFE_HAS_LOCATION;
                        window.current.binding = chosen_binding;
                        window.current.event = window.next.event;
                        window.next.kind = SDS_LIFE_NO_EVENT;
                      }
                      else
                      {
                        if ( compiler_options.trace_lifetime_extension )
                          print_live_bit(variable, bit_index, str_bdl_2_bll);
update_home_location:
                        set_tagged_word((int)window.current.event, home_kind, home_place);
                        window.current.kind = SDS_LIFE_HAS_LOCATION;
                        window.current.binding = chosen_binding;
                      }
                      break;
                    case LIFE_STATES(SDS_LIFE_NO_EVENT, SDS_LIFE_LOCATION_END, SDS_LIFE_NO_EVENT):
                      if ( compiler_options.trace_lifetime_extension )
                        print_live_bit(variable, bit_index, str_bdb_1_bld);
move_lifetime_end_and_insert_home:
                      set_record_event(window.current.event, bit_index + 1);
                      window.next.kind = SDS_LIFE_LOCATION_END;
                      window.next.event = window.current.event;
                      window.current.kind = SDS_LIFE_HAS_LOCATION;
                      window.current.binding = chosen_binding;
                      window.current.event = (SdsSourceLocationRecord *)add_sclife(
                                                             (int)variable,
                                                             home_kind,
                                                             home_place,
                                                             bit_index,
                                                             1);
                      break;
                    case LIFE_STATES(SDS_LIFE_NO_EVENT, SDS_LIFE_LOCATION_END, SDS_LIFE_PAST_FUNCTION_END):
                      if ( compiler_options.trace_lifetime_extension )
                        print_live_bit(variable, bit_index, str_bde_1_bld);
update_home_until_block_exit:
                      window.next.kind = SDS_LIFE_MARKED_FUNCTION_END;
                      window.current.kind = SDS_LIFE_HAS_LOCATION;
                      window.current.binding = chosen_binding;
                      set_tagged_word((int)window.current.event, home_kind, home_place);
                      break;
                    case LIFE_STATES(SDS_LIFE_LOCATION_END, SDS_LIFE_NO_EVENT, SDS_LIFE_HAS_LOCATION):
                      if ( window.next.binding == chosen_binding )
                      {
                        if ( compiler_options.trace_lifetime_extension )
                          print_live_bit(variable, bit_index, str_dbl_1_dlb);
                        set_record_event(window.next.event, bit_index);
                        window.current.kind = SDS_LIFE_HAS_LOCATION;
                        window.current.event = window.next.event;
                        window.current.binding = chosen_binding;
                        window.next.kind = SDS_LIFE_NO_EVENT;
                      }
                      else
                      {
                        if ( compiler_options.trace_lifetime_extension )
                          print_live_bit(variable, bit_index, str_dbl_2_dll);
insert_home_at_current_event:
                        window.current.kind = SDS_LIFE_HAS_LOCATION;
                        window.current.binding = chosen_binding;
                        window.current.event = (SdsSourceLocationRecord *)add_sclife(
                                                               (int)variable,
                                                               home_kind,
                                                               home_place,
                                                               bit_index,
                                                               1);
                      }
                      break;
                    case LIFE_STATES(SDS_LIFE_LOCATION_END, SDS_LIFE_NO_EVENT, SDS_LIFE_NO_EVENT):
                      if ( compiler_options.trace_lifetime_extension )
                        print_live_bit(variable, bit_index, str_dbb_1_dld);
insert_home_and_lifetime_end:
                      window.current.kind = SDS_LIFE_HAS_LOCATION;
                      window.current.binding = chosen_binding;
                      window.current.event = (SdsSourceLocationRecord *)add_sclife(
                                                             (int)variable,
                                                             home_kind,
                                                             home_place,
                                                             bit_index,
                                                             1);
                      window.next.kind = SDS_LIFE_LOCATION_END;
                      window.next.binding = chosen_binding;
                      window.next.event = (SdsSourceLocationRecord *)add_sclife(
                                                             (int)variable,
                                                             0,
                                                             0,
                                                             bit_index + 1,
                                                             1);
                      break;
                    case LIFE_STATES(SDS_LIFE_LOCATION_END, SDS_LIFE_NO_EVENT, SDS_LIFE_PAST_FUNCTION_END):
                      if ( compiler_options.trace_lifetime_extension )
                        print_live_bit(variable, bit_index, str_dbe_1_dld);
insert_home_until_block_exit:
                      window.current.kind = SDS_LIFE_HAS_LOCATION;
                      window.current.binding = chosen_binding;
                      window.current.event = (SdsSourceLocationRecord *)add_sclife(
                                                             (int)variable,
                                                             home_kind,
                                                             home_place,
                                                             bit_index,
                                                             1);
                      window.next.kind = SDS_LIFE_MARKED_FUNCTION_END;
                      break;
                    default:
                      ccm_template_error(str_extend_lives);
                      break;
                  }
                  changed = 1;
                  ++changes;
                }
              }
            }
          }
          while ( changed && bits_left );
        }
      }
    }
  }
  result = compiler_options.report_phase_timing;
  if ( compiler_options.report_phase_timing )
    return lib_printf(str_variants_passes_cha, owners_extended, variants, changes);
  return result;
}
