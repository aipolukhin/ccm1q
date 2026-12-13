#include "compiler_abi.h"
#include "options_file.h"

#include "flow_lists.h"

extern SdsBitmapChunk *__cdecl bv_new(unsigned int bit_extent, int fill_ones);
extern unsigned int statement_count;
extern SdsSourceScopeOwner *scope_owner_list;
extern void __cdecl bv_cpy(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
extern unsigned int __cdecl bv_set(SdsBitmapChunk *head, unsigned int bit_index, int nonzero_value);
extern void __cdecl bv_sub(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
extern int __cdecl bv_count_bits(unsigned int *);
extern SdsSourceFlowBlock *ccm1q_flow_tail;
extern unsigned int __cdecl set_ian_asn_by_kind(int, int, int);
extern SdsSourceBinding *__cdecl slide_life_window(SdsLifeWindow *window, int **events, unsigned int bitmap_position, SdsSourceScopeOwner *owner);
extern int __cdecl print_live_bit(const SdsSourceVariableAnalysis *, unsigned int, const char *);
extern char str_ldl_1_lbl[];
extern unsigned int *__cdecl remove_life(unsigned int *, unsigned int *);
extern char str_ldl_3_lll[];
extern char str_ldl_2_llb[];
extern SdsAction **__cdecl set_record_event(SdsAction **, SdsAction *event_index);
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
extern int __cdecl set_tagged_word(int, char, int);
extern char str_bdb_1_bld[];
extern int __cdecl add_sclife(int, int, int, unsigned int event_index, int);
extern char str_bde_1_bld[];
extern char str_dbl_1_dlb[];
extern char str_dbl_2_dll[];
extern char str_dbb_1_dld[];
extern char str_dbe_1_dld[];
extern int __cdecl ccm_template_error(char *Source);
extern char str_extend_lives[];
extern int __cdecl bv_test(unsigned int *, unsigned int);
extern SdsSourceBinding *__cdecl common_binding_of_sources(int, int, SdsSourceScopeOwner *owner);
extern int __cdecl home_fits_entry(int, int, int, unsigned int *, int *);
extern SdsSourceBinding *__cdecl successor_binding(int *, int, SdsSourceScopeOwner *owner);
extern int lib_printf(const char *const Format, ...);
extern char str_variants_passes_cha[];
int extend_lives();

int extend_lives()
{
  int result;
  int home_kind;
  unsigned int bit_index;
  int statement_copy;
  SdsSourceBinding *chosen_binding;
  int home_place;
  int each_statement;
  SdsLifeWindow window;
  int bits_left;
  struct SdsSourceBinding *each_binding;
  int **lives_copy;
  int **lives;
  int variants;
  SdsSourceScopeOwner *scope_owner;
  int owners_extended;
  SdsBitmapChunk *destination;
  int *block;
  int changes;
  int changed;
  SdsSourceScopeOwner *owner_copy;

  variants = 0;
  changes = 0;
  destination = bv_new(statement_count, 0);
  owners_extended = 0;
  for ( scope_owner = scope_owner_list; scope_owner; scope_owner = owner_copy->next_in_source_owner_list )
  {
    owner_copy = scope_owner;
    lives = (int **)scope_owner->source_analysis_or_payload;
    if ( scope_owner->source_cost_kind != 19 && owner_copy->membership_index != -1 )
    {
      lives_copy = lives;
      if ( *((unsigned char *)lives + 20) == 102 && ((unsigned char)(unsigned int)lives_copy[2] & 8) == 0 )
      {
        ++owners_extended;
        if ( lives_copy[11] )
          bv_cpy(destination, (const SdsBitmapChunk *)lives_copy[11][4]);
        bv_set(destination, statement_count - 1, 1);
        for ( each_binding = owner_copy->first_binding; each_binding; each_binding = each_binding->next_in_owner_list_candidate )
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
            window.next.action = 0;
            window.current.action = 0;
            window.previous.action = 0;
            for ( block = (int *)ccm1q_flow_tail; block; block = (int *)block[16] )
            {
              for ( each_statement = block[6]; each_statement; each_statement = *(unsigned int *)(each_statement + 4) )
              {
                statement_copy = each_statement;
                bit_index = *(unsigned int *)(each_statement + 24);
                if ( bv_test((unsigned int *)destination, bit_index)
                  && *(unsigned char *)(*(unsigned int *)(statement_copy + 16) + 21) != 4
                  && ((chosen_binding = common_binding_of_sources((int)block, each_statement, scope_owner)) != 0 && home_fits_entry((int)scope_owner, (int)chosen_binding, each_statement, (unsigned int *)&home_kind, &home_place)
                   || (chosen_binding = successor_binding(block, each_statement, scope_owner)) != 0 && home_fits_entry((int)scope_owner, (int)chosen_binding, each_statement, (unsigned int *)&home_kind, &home_place)) )
                {
                  bv_set(chosen_binding->statement_index_bitmap, bit_index, 1);
                  bv_set(destination, bit_index, 0);
                  --bits_left;
                  set_ian_asn_by_kind(each_statement, home_kind, home_place);
                  slide_life_window(&window, lives, bit_index, scope_owner);
                  switch ( window.next.kind + 8 * (window.current.kind + 8 * window.previous.kind) )
                  {
                    case 16:
                      if ( window.previous.binding == chosen_binding )
                      {
                        if ( compiler_options.trace_lifetime_extension )
                          print_live_bit((const SdsSourceVariableAnalysis *)lives, bit_index, str_ldl_1_lbl);
                        remove_life((unsigned int *)lives, (unsigned int *)window.current.action);
                        window.current.kind = 1;
                      }
                      else
                      {
                        if ( window.next.binding != chosen_binding )
                        {
                          if ( compiler_options.trace_lifetime_extension )
                            print_live_bit((const SdsSourceVariableAnalysis *)lives, bit_index, str_ldl_3_lll);
                          goto update_home_location;
                        }
                        if ( compiler_options.trace_lifetime_extension )
                          print_live_bit((const SdsSourceVariableAnalysis *)lives, bit_index, str_ldl_2_llb);
                        remove_life((unsigned int *)lives, (unsigned int *)window.current.action);
                        set_record_event(window.next.action, (SdsAction *)bit_index);
                        window.current.kind = 0;
                        window.current.action = window.next.action;
                        window.current.binding = chosen_binding;
                        window.next.kind = 1;
                      }
                      break;
                    case 17:
                      if ( window.previous.binding != chosen_binding )
                      {
                        if ( compiler_options.trace_lifetime_extension )
                          print_live_bit((const SdsSourceVariableAnalysis *)lives, bit_index, str_ldb_2_lld);
                        goto move_lifetime_end_and_insert_home;
                      }
                      if ( compiler_options.trace_lifetime_extension )
                        print_live_bit((const SdsSourceVariableAnalysis *)lives, bit_index, str_ldb_1_lbd);
                      set_record_event(window.current.action, (SdsAction *)(bit_index + 1));
                      window.current.kind = 1;
                      window.next.kind = 2;
                      window.next.action = window.current.action;
                      break;
                    case 20:
                      if ( window.previous.binding != chosen_binding )
                      {
                        if ( compiler_options.trace_lifetime_extension )
                          print_live_bit((const SdsSourceVariableAnalysis *)lives, bit_index, str_lde_2_lld);
                        goto update_home_until_block_exit;
                      }
                      if ( compiler_options.trace_lifetime_extension )
                        print_live_bit((const SdsSourceVariableAnalysis *)lives, bit_index, str_lde_1_lbd);
                      window.current.kind = 1;
                      window.next.kind = 3;
                      remove_life((unsigned int *)lives, (unsigned int *)window.current.action);
                      break;
                    case 72:
                      if ( window.next.binding != chosen_binding )
                      {
                        if ( compiler_options.trace_lifetime_extension )
                          print_live_bit((const SdsSourceVariableAnalysis *)lives, bit_index, str_bbl_2_bll);
                        goto insert_home_at_current_event;
                      }
                      if ( compiler_options.trace_lifetime_extension )
                        print_live_bit((const SdsSourceVariableAnalysis *)lives, bit_index, str_bbl_1_blb);
                      set_record_event(window.next.action, (SdsAction *)bit_index);
                      window.current.kind = 0;
                      window.current.binding = chosen_binding;
                      window.current.action = window.next.action;
                      window.next.kind = 1;
                      break;
                    case 73:
                      if ( compiler_options.trace_lifetime_extension )
                        print_live_bit((const SdsSourceVariableAnalysis *)lives, bit_index, str_bbb_1_bld);
                      goto insert_home_and_lifetime_end;
                    case 76:
                      if ( compiler_options.trace_lifetime_extension )
                        print_live_bit((const SdsSourceVariableAnalysis *)lives, bit_index, str_bbe_1_bld);
                      goto insert_home_until_block_exit;
                    case 80:
                      if ( window.next.binding == chosen_binding )
                      {
                        if ( compiler_options.trace_lifetime_extension )
                          print_live_bit((const SdsSourceVariableAnalysis *)lives, bit_index, str_bdl_1_blb);
                        remove_life((unsigned int *)lives, (unsigned int *)window.current.action);
                        set_record_event(window.next.action, (SdsAction *)bit_index);
                        window.current.kind = 0;
                        window.current.binding = chosen_binding;
                        window.current.action = window.next.action;
                        window.next.kind = 1;
                      }
                      else
                      {
                        if ( compiler_options.trace_lifetime_extension )
                          print_live_bit((const SdsSourceVariableAnalysis *)lives, bit_index, str_bdl_2_bll);
update_home_location:
                        set_tagged_word((int)window.current.action, home_kind, home_place);
                        window.current.kind = 0;
                        window.current.binding = chosen_binding;
                      }
                      break;
                    case 81:
                      if ( compiler_options.trace_lifetime_extension )
                        print_live_bit((const SdsSourceVariableAnalysis *)lives, bit_index, str_bdb_1_bld);
move_lifetime_end_and_insert_home:
                      set_record_event(window.current.action, (SdsAction *)(bit_index + 1));
                      window.next.kind = 2;
                      window.next.action = window.current.action;
                      window.current.kind = 0;
                      window.current.binding = chosen_binding;
                      window.current.action = (SdsAction **)add_sclife(
                                                             (int)lives,
                                                             home_kind,
                                                             home_place,
                                                             bit_index,
                                                             1);
                      break;
                    case 84:
                      if ( compiler_options.trace_lifetime_extension )
                        print_live_bit((const SdsSourceVariableAnalysis *)lives, bit_index, str_bde_1_bld);
update_home_until_block_exit:
                      window.next.kind = 3;
                      window.current.kind = 0;
                      window.current.binding = chosen_binding;
                      set_tagged_word((int)window.current.action, home_kind, home_place);
                      break;
                    case 136:
                      if ( window.next.binding == chosen_binding )
                      {
                        if ( compiler_options.trace_lifetime_extension )
                          print_live_bit((const SdsSourceVariableAnalysis *)lives, bit_index, str_dbl_1_dlb);
                        set_record_event(window.next.action, (SdsAction *)bit_index);
                        window.current.kind = 0;
                        window.current.action = window.next.action;
                        window.current.binding = chosen_binding;
                        window.next.kind = 1;
                      }
                      else
                      {
                        if ( compiler_options.trace_lifetime_extension )
                          print_live_bit((const SdsSourceVariableAnalysis *)lives, bit_index, str_dbl_2_dll);
insert_home_at_current_event:
                        window.current.kind = 0;
                        window.current.binding = chosen_binding;
                        window.current.action = (SdsAction **)add_sclife(
                                                               (int)lives,
                                                               home_kind,
                                                               home_place,
                                                               bit_index,
                                                               1);
                      }
                      break;
                    case 137:
                      if ( compiler_options.trace_lifetime_extension )
                        print_live_bit((const SdsSourceVariableAnalysis *)lives, bit_index, str_dbb_1_dld);
insert_home_and_lifetime_end:
                      window.current.kind = 0;
                      window.current.binding = chosen_binding;
                      window.current.action = (SdsAction **)add_sclife(
                                                             (int)lives,
                                                             home_kind,
                                                             home_place,
                                                             bit_index,
                                                             1);
                      window.next.kind = 2;
                      window.next.binding = chosen_binding;
                      window.next.action = (SdsAction **)add_sclife(
                                                             (int)lives,
                                                             0,
                                                             0,
                                                             bit_index + 1,
                                                             1);
                      break;
                    case 140:
                      if ( compiler_options.trace_lifetime_extension )
                        print_live_bit((const SdsSourceVariableAnalysis *)lives, bit_index, str_dbe_1_dld);
insert_home_until_block_exit:
                      window.current.kind = 0;
                      window.current.binding = chosen_binding;
                      window.current.action = (SdsAction **)add_sclife(
                                                             (int)lives,
                                                             home_kind,
                                                             home_place,
                                                             bit_index,
                                                             1);
                      window.next.kind = 3;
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
