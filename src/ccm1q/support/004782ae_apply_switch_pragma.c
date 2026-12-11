/* 004782ae apply_switch_pragma (READ: #pragma switch's two words, compared without case (compare_folded, compare_folded_n): the scope ALL (the unit) or NEXT (the next switch), else 0; the setting FREQ (frequency mode 1), NOFREQ (2) or force_<name> with name one of the five strategies of the table 004ae1e8 (linearu, direct, linears, binary, sdirect), else 0; NEXT sets the next switch's mode (current_mode) and forced strategy (pending_mode_flag: its index + 1, 0 none); ALL sets the unit's and the next mode (unit_mode, current_mode) and refuses a forced strategy (0); 1 when applied. Restored in Phase 3.) */
#include "ccm1q_raw.h"
#include "switch_strategy.h"
extern char unit_mode __asm__("DAT_004b9910");
extern _DWORD __cdecl compare_folded(_BYTE *, char *) __asm__("FUN_00492602");
extern char str_next_scope[] __asm__("DAT_004ae350");
extern char str_all_scope[] __asm__("DAT_004ae34c");
extern int __cdecl compare_folded_n(_BYTE *, char *, int) __asm__("FUN_004926b4");
extern char str_force[] __asm__("s_force__004ae368");
extern char str_nofreq[] __asm__("s_nofreq_004ae360");
extern char str_freq_setting[] __asm__("DAT_004ae358");
extern SdsSwitchStrategy switch_strategies[SWITCH_STRATEGY_COUNT] __asm__("PTR_s_linearu_004ae1e8");
extern char pending_mode_flag __asm__("DAT_004b9912");
extern char current_mode __asm__("DAT_004b9911");
int __cdecl apply_switch_pragma(int scope_word, _BYTE *setting_word) __asm__("FUN_004782ae");

int __cdecl apply_switch_pragma(int scope_word, _BYTE *setting_word)
{
  unsigned int strategy; // [esp+Ch] [ebp-10h]
  int next_only; // [esp+10h] [ebp-Ch]
  _BYTE *forced_name; // [esp+14h] [ebp-8h]
  char frequency_mode; // [esp+18h] [ebp-4h]

  frequency_mode = unit_mode;
  forced_name = nullptr;
  if ( compare_folded(scope_word, str_all_scope) )
  {
    if ( compare_folded(scope_word, str_next_scope) )
      return 0;
    next_only = 1;
  }
  else
  {
    next_only = 0;
  }
  if ( compare_folded(setting_word, str_freq_setting) )
  {
    if ( compare_folded(setting_word, str_nofreq) )
    {
      if ( compare_folded_n(setting_word, str_force, 6) )
        return 0;
      forced_name = setting_word + 6;
    }
    else
    {
      frequency_mode = 2;
    }
  }
  else
  {
    frequency_mode = 1;
  }
  if ( next_only )
  {
    if ( forced_name )
    {
      for ( strategy = 0; strategy < SWITCH_STRATEGY_COUNT
           && compare_folded(forced_name, switch_strategies[strategy].name); ++strategy )
        ;
      if ( strategy == SWITCH_STRATEGY_COUNT )
        return 0;
      pending_mode_flag = strategy + 1;
    }
    else
    {
      pending_mode_flag = 0;
    }
    current_mode = frequency_mode;
  }
  else
  {
    if ( forced_name )
      return 0;
    unit_mode = frequency_mode;
    current_mode = frequency_mode;
  }
  return 1;
}
