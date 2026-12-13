#include "compiler_abi.h"
#include "switch_strategy.h"
extern char unit_mode;
extern unsigned int __cdecl compare_folded(unsigned char *, char *);
extern char str_next_scope[];
extern char str_all_scope[];
extern int __cdecl compare_folded_n(unsigned char *, char *, int);
extern char str_force[];
extern char str_nofreq[];
extern char str_freq_setting[];
extern SdsSwitchStrategy switch_strategies[SWITCH_STRATEGY_COUNT];
extern char pending_mode_flag;
extern char current_mode;
int __cdecl apply_switch_pragma(int scope_word, unsigned char *setting_word);

int __cdecl apply_switch_pragma(int scope_word, unsigned char *setting_word)
{
  unsigned int strategy;
  int next_only;
  unsigned char *forced_name;
  char frequency_mode;

  frequency_mode = unit_mode;
  forced_name = 0;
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
