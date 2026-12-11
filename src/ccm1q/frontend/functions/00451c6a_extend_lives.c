/* 00451c6a extend_lives (BINARY_TAG: string extend_lives; READ: each scope owner with a plain variable (kind 102, no flag 8) its statements not under a binding (the descriptor bitmap and the last, less the bindings' ones) given, pass by pass, the binding of their sources or successor whose home fits, the life window slid and the lives joined, cut or added) */
#include "ccm1q_raw.h"

#include "flow_lists.h"

extern SdsBitmapChunkCandidate *__cdecl bv_new(unsigned int bit_extent, int fill_ones) __asm__("FUN_00410af0");
extern unsigned int statement_count __asm__("DAT_004bd648");
extern SdsSourceScopeOwnerCandidate *scope_owner_list __asm__("DAT_004bd650");
extern void __cdecl bv_cpy(SdsBitmapChunkCandidate *destination, const SdsBitmapChunkCandidate *source) __asm__("FUN_004113a6");
extern unsigned int __cdecl bv_set(SdsBitmapChunkCandidate *head, unsigned int bit_index, int nonzero_value) __asm__("FUN_00410dff");
extern void __cdecl bv_sub(SdsBitmapChunkCandidate *destination, const SdsBitmapChunkCandidate *source) __asm__("FUN_0041105a");
extern int __cdecl bv_count_bits(_DWORD *a1) __asm__("FUN_00411537");
extern SdsSourceFlowBlockCandidate *ccm1q_flow_tail __asm__("DAT_004bdba4");
extern unsigned int __cdecl set_ian_asn_by_kind(int, int, int) __asm__("FUN_00453095");
extern SdsSourceBindingCandidate *__cdecl slide_life_window(SdsLifeWindow *window, int **events, unsigned int bitmap_position, SdsSourceScopeOwnerCandidate *owner) __asm__("FUN_00452810");
extern int __cdecl print_live_bit(const SdsSourceVariableAnalysisCandidate *, unsigned int, const char *) __asm__("FUN_004530e7");
extern char str_ldl_1_lbl[] __asm__("s_ldl-1_==>_lbl_004a7998");
extern char opt_5c __asm__("DAT_004be69c");
extern _DWORD *__cdecl remove_life(_DWORD *, _DWORD *) __asm__("FUN_00452bc2");
extern char str_ldl_3_lll[] __asm__("s_ldl-3_==>_lll_004a79b8");
extern char str_ldl_2_llb[] __asm__("s_ldl-2_==>_llb_004a79a8");
extern SdsCompilerActionCandidate **__cdecl set_record_event(SdsCompilerActionCandidate **, SdsCompilerActionCandidate *event_index) __asm__("FUN_00452b1a");
extern char str_ldb_2_lld[] __asm__("s_ldb-2_==>_lld_004a79d8");
extern char str_ldb_1_lbd[] __asm__("s_ldb-1_==>_lbd_004a79c8");
extern char str_lde_2_lld[] __asm__("s_lde-2_==>_lld_004a79f8");
extern char str_lde_1_lbd[] __asm__("s_lde-1_==>_lbd_004a79e8");
extern char str_bbl_2_bll[] __asm__("s_bbl-2_==>_bll_004a7a18");
extern char str_bbl_1_blb[] __asm__("s_bbl-1_==>_blb_004a7a08");
extern char str_bbb_1_bld[] __asm__("s_bbb-1_==>_bld_004a7a28");
extern char str_bbe_1_bld[] __asm__("s_bbe-1_==>_bld_004a7a38");
extern char str_bdl_1_blb[] __asm__("s_bdl-1_==>_blb_004a7a48");
extern char str_bdl_2_bll[] __asm__("s_bdl-2_==>_bll_004a7a58");
extern int __cdecl set_tagged_word(int, char, int) __asm__("FUN_00452af5");
extern char str_bdb_1_bld[] __asm__("s_bdb-1_==>_bld_004a7a68");
extern int __cdecl add_sclife(int a1, int a2, int a3, unsigned int event_index, int a5) __asm__("FUN_0045195d");
extern char str_bde_1_bld[] __asm__("s_bde-1_==>_bld_004a7a78");
extern char str_dbl_1_dlb[] __asm__("s_dbl-1_==>_dlb_004a7a88");
extern char str_dbl_2_dll[] __asm__("s_dbl-2_==>_dll_004a7a98");
extern char str_dbb_1_dld[] __asm__("s_dbb-1_==>_dld_004a7aa8");
extern char str_dbe_1_dld[] __asm__("s_dbe-1_==>_dld_004a7ab8");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_extend_lives[] __asm__("s_extend_lives_004a7ac8");
extern BOOL __cdecl bv_test(_DWORD *a1, unsigned int a2) __asm__("FUN_00410c9c");
extern SdsSourceBindingCandidate *__cdecl common_binding_of_sources(int, int, SdsSourceScopeOwnerCandidate *owner) __asm__("FUN_00452c5f");
extern BOOL __cdecl home_fits_entry(int, int, int, _DWORD *, int *) __asm__("FUN_00452fad");
extern SdsSourceBindingCandidate *__cdecl successor_binding(int *, int, SdsSourceScopeOwnerCandidate *owner) __asm__("FUN_00452dad");
extern char opt_65_phase_timing __asm__("DAT_004be6a5");
extern int lib_printf(const char *const Format, ...) __asm__("FID_conflict:_wprintf");
extern char str_variants_passes_cha[] __asm__("s_(%ld_variants,_%d_passes,_%d_cha_004a7ad8");
int extend_lives() __asm__("FUN_00451c6a");

int extend_lives()
{
  int result; // eax
  int home_kind; // [esp+18h] [ebp-84h] BYREF
  unsigned int bit_index; // [esp+1Ch] [ebp-80h]
  int statement_copy; // [esp+20h] [ebp-7Ch]
  SdsSourceBindingCandidate *chosen_binding; // [esp+24h] [ebp-78h]
  int home_place; // [esp+28h] [ebp-74h] BYREF
  int each_statement; // [esp+2Ch] [ebp-70h]
  SdsLifeWindow window;
  int bits_left; // [esp+6Ch] [ebp-30h]
  struct SdsSourceBindingCandidate *each_binding; // [esp+70h] [ebp-2Ch]
  int **lives_copy; // [esp+74h] [ebp-28h]
  int **lives; // [esp+78h] [ebp-24h]
  int variants; // [esp+7Ch] [ebp-20h]
  SdsSourceScopeOwnerCandidate *scope_owner; // [esp+80h] [ebp-1Ch]
  int owners_extended; // [esp+84h] [ebp-18h]
  SdsBitmapChunkCandidate *destination; // [esp+88h] [ebp-14h]
  int *block; // [esp+8Ch] [ebp-10h]
  int changes; // [esp+90h] [ebp-Ch]
  int changed; // [esp+94h] [ebp-8h]
  SdsSourceScopeOwnerCandidate *owner_copy; // [esp+98h] [ebp-4h]

  variants = 0;
  changes = 0;
  destination = bv_new(statement_count, 0);
  owners_extended = 0;
  for ( scope_owner = scope_owner_list; scope_owner; scope_owner = owner_copy->next_in_source_owner_list_00 )
  {
    owner_copy = scope_owner;
    lives = (int **)scope_owner->source_analysis_or_payload_24;
    if ( scope_owner->source_cost_kind_30 != 19 && owner_copy->membership_index_20 != -1 )
    {
      lives_copy = lives;
      if ( *((_BYTE *)lives + 20) == 102 && ((_BYTE)(unsigned int)lives_copy[2] & 8) == 0 )
      {
        ++owners_extended;
        if ( lives_copy[11] )
          bv_cpy(destination, (const SdsBitmapChunkCandidate *)lives_copy[11][4]);
        bv_set(destination, statement_count - 1, 1);
        for ( each_binding = owner_copy->first_binding_58; each_binding; each_binding = each_binding->next_in_owner_list_candidate )
        {
          if ( !each_binding->redirect_binding_20 )
            bv_sub(destination, each_binding->statement_index_bitmap_2c);
        }
        bits_left = bv_count_bits((_DWORD *)destination);
        if ( bits_left )
        {
          do
          {
            ++variants;
            changed = 0;
            window.next.event_index = -1;
            window.current.event_index = -1;
            window.previous.event_index = -1;
            window.next.action = nullptr;
            window.current.action = nullptr;
            window.previous.action = 0;
            for ( block = (int *)ccm1q_flow_tail; block; block = (int *)block[16] )
            {
              for ( each_statement = block[6]; each_statement; each_statement = *(_DWORD *)(each_statement + 4) )
              {
                statement_copy = each_statement;
                bit_index = *(_DWORD *)(each_statement + 24);
                if ( bv_test((_DWORD *)destination, bit_index)
                  && *(_BYTE *)(*(_DWORD *)(statement_copy + 16) + 21) != 4
                  && ((chosen_binding = common_binding_of_sources((int)block, each_statement, scope_owner)) != nullptr && home_fits_entry((int)scope_owner, (int)chosen_binding, each_statement, (_DWORD *)&home_kind, &home_place)
                   || (chosen_binding = successor_binding(block, each_statement, scope_owner)) != nullptr && home_fits_entry((int)scope_owner, (int)chosen_binding, each_statement, (_DWORD *)&home_kind, &home_place)) )
                {
                  bv_set(chosen_binding->statement_index_bitmap_2c, bit_index, 1);
                  bv_set(destination, bit_index, 0);
                  --bits_left;
                  set_ian_asn_by_kind(each_statement, home_kind, home_place);
                  slide_life_window(&window, lives, bit_index, scope_owner);
                  switch ( window.next.kind + 8 * (window.current.kind + 8 * window.previous.kind) )
                  {
                    case 16:
                      if ( window.previous.binding == chosen_binding )
                      {
                        if ( opt_5c )
                          print_live_bit((const SdsSourceVariableAnalysisCandidate *)lives, bit_index, str_ldl_1_lbl);
                        remove_life((_DWORD *)lives, (_DWORD *)window.current.action);
                        window.current.kind = 1;
                      }
                      else
                      {
                        if ( window.next.binding != chosen_binding )
                        {
                          if ( opt_5c )
                            print_live_bit((const SdsSourceVariableAnalysisCandidate *)lives, bit_index, str_ldl_3_lll);
                          goto LABEL_38;
                        }
                        if ( opt_5c )
                          print_live_bit((const SdsSourceVariableAnalysisCandidate *)lives, bit_index, str_ldl_2_llb);
                        remove_life((_DWORD *)lives, (_DWORD *)window.current.action);
                        set_record_event(window.next.action, (SdsCompilerActionCandidate *)bit_index);
                        window.current.kind = 0;
                        window.current.action = window.next.action;
                        window.current.binding = chosen_binding;
                        window.next.kind = 1;
                      }
                      break;
                    case 17:
                      if ( window.previous.binding != chosen_binding )
                      {
                        if ( opt_5c )
                          print_live_bit((const SdsSourceVariableAnalysisCandidate *)lives, bit_index, str_ldb_2_lld);
                        goto LABEL_45;
                      }
                      if ( opt_5c )
                        print_live_bit((const SdsSourceVariableAnalysisCandidate *)lives, bit_index, str_ldb_1_lbd);
                      set_record_event(window.current.action, (SdsCompilerActionCandidate *)(bit_index + 1));
                      window.current.kind = 1;
                      window.next.kind = 2;
                      window.next.action = window.current.action;
                      break;
                    case 20:
                      if ( window.previous.binding != chosen_binding )
                      {
                        if ( opt_5c )
                          print_live_bit((const SdsSourceVariableAnalysisCandidate *)lives, bit_index, str_lde_2_lld);
                        goto LABEL_52;
                      }
                      if ( opt_5c )
                        print_live_bit((const SdsSourceVariableAnalysisCandidate *)lives, bit_index, str_lde_1_lbd);
                      window.current.kind = 1;
                      window.next.kind = 3;
                      remove_life((_DWORD *)lives, (_DWORD *)window.current.action);
                      break;
                    case 72:
                      if ( window.next.binding != chosen_binding )
                      {
                        if ( opt_5c )
                          print_live_bit((const SdsSourceVariableAnalysisCandidate *)lives, bit_index, str_bbl_2_bll);
                        goto LABEL_59;
                      }
                      if ( opt_5c )
                        print_live_bit((const SdsSourceVariableAnalysisCandidate *)lives, bit_index, str_bbl_1_blb);
                      set_record_event(window.next.action, (SdsCompilerActionCandidate *)bit_index);
                      window.current.kind = 0;
                      window.current.binding = chosen_binding;
                      window.current.action = window.next.action;
                      window.next.kind = 1;
                      break;
                    case 73:
                      if ( opt_5c )
                        print_live_bit((const SdsSourceVariableAnalysisCandidate *)lives, bit_index, str_bbb_1_bld);
                      goto LABEL_62;
                    case 76:
                      if ( opt_5c )
                        print_live_bit((const SdsSourceVariableAnalysisCandidate *)lives, bit_index, str_bbe_1_bld);
                      goto LABEL_65;
                    case 80:
                      if ( window.next.binding == chosen_binding )
                      {
                        if ( opt_5c )
                          print_live_bit((const SdsSourceVariableAnalysisCandidate *)lives, bit_index, str_bdl_1_blb);
                        remove_life((_DWORD *)lives, (_DWORD *)window.current.action);
                        set_record_event(window.next.action, (SdsCompilerActionCandidate *)bit_index);
                        window.current.kind = 0;
                        window.current.binding = chosen_binding;
                        window.current.action = window.next.action;
                        window.next.kind = 1;
                      }
                      else
                      {
                        if ( opt_5c )
                          print_live_bit((const SdsSourceVariableAnalysisCandidate *)lives, bit_index, str_bdl_2_bll);
LABEL_38:
                        set_tagged_word((int)window.current.action, home_kind, home_place);
                        window.current.kind = 0;
                        window.current.binding = chosen_binding;
                      }
                      break;
                    case 81:
                      if ( opt_5c )
                        print_live_bit((const SdsSourceVariableAnalysisCandidate *)lives, bit_index, str_bdb_1_bld);
LABEL_45:
                      set_record_event(window.current.action, (SdsCompilerActionCandidate *)(bit_index + 1));
                      window.next.kind = 2;
                      window.next.action = window.current.action;
                      window.current.kind = 0;
                      window.current.binding = chosen_binding;
                      window.current.action = (SdsCompilerActionCandidate **)add_sclife(
                                                             (int)lives,
                                                             home_kind,
                                                             home_place,
                                                             bit_index,
                                                             1);
                      break;
                    case 84:
                      if ( opt_5c )
                        print_live_bit((const SdsSourceVariableAnalysisCandidate *)lives, bit_index, str_bde_1_bld);
LABEL_52:
                      window.next.kind = 3;
                      window.current.kind = 0;
                      window.current.binding = chosen_binding;
                      set_tagged_word((int)window.current.action, home_kind, home_place);
                      break;
                    case 136:
                      if ( window.next.binding == chosen_binding )
                      {
                        if ( opt_5c )
                          print_live_bit((const SdsSourceVariableAnalysisCandidate *)lives, bit_index, str_dbl_1_dlb);
                        set_record_event(window.next.action, (SdsCompilerActionCandidate *)bit_index);
                        window.current.kind = 0;
                        window.current.action = window.next.action;
                        window.current.binding = chosen_binding;
                        window.next.kind = 1;
                      }
                      else
                      {
                        if ( opt_5c )
                          print_live_bit((const SdsSourceVariableAnalysisCandidate *)lives, bit_index, str_dbl_2_dll);
LABEL_59:
                        window.current.kind = 0;
                        window.current.binding = chosen_binding;
                        window.current.action = (SdsCompilerActionCandidate **)add_sclife(
                                                               (int)lives,
                                                               home_kind,
                                                               home_place,
                                                               bit_index,
                                                               1);
                      }
                      break;
                    case 137:
                      if ( opt_5c )
                        print_live_bit((const SdsSourceVariableAnalysisCandidate *)lives, bit_index, str_dbb_1_dld);
LABEL_62:
                      window.current.kind = 0;
                      window.current.binding = chosen_binding;
                      window.current.action = (SdsCompilerActionCandidate **)add_sclife(
                                                             (int)lives,
                                                             home_kind,
                                                             home_place,
                                                             bit_index,
                                                             1);
                      window.next.kind = 2;
                      window.next.binding = chosen_binding;
                      window.next.action = (SdsCompilerActionCandidate **)add_sclife(
                                                             (int)lives,
                                                             0,
                                                             0,
                                                             bit_index + 1,
                                                             1);
                      break;
                    case 140:
                      if ( opt_5c )
                        print_live_bit((const SdsSourceVariableAnalysisCandidate *)lives, bit_index, str_dbe_1_dld);
LABEL_65:
                      window.current.kind = 0;
                      window.current.binding = chosen_binding;
                      window.current.action = (SdsCompilerActionCandidate **)add_sclife(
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
  result = opt_65_phase_timing;
  if ( opt_65_phase_timing )
    return lib_printf(str_variants_passes_cha, owners_extended, variants, changes);
  return result;
}
