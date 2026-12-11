/* 0045195d add_sclife (BINARY_PREFIX: strings add_sclife - ...) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_add_sclife_end[] __asm__("s_add_sclife_-_end_004a7964");
extern unsigned int statement_count __asm__("DAT_004bd648");
extern char str_add_sclife[] __asm__("s_add_sclife_004a7978");
extern int *__cdecl allocate_location_symbol(int *a1) __asm__("FUN_00429367");
extern SdsEventHandleRecordCandidate *__cdecl get_act_handle(unsigned int event_index) __asm__("FUN_00449627");
extern char str_add_sclife_al_ll[] __asm__("s_add_sclife_-_AL_LL_004a7984");
int __cdecl add_sclife(int variable, int location_kind, int location_bits, unsigned int event_index, int action_flag) __asm__("FUN_0045195d");

int __cdecl add_sclife(int variable, int location_kind, int location_bits, unsigned int event_index, int action_flag)
{
  int result; // eax
  SdsCompilerActionCandidate **action_boundary_slot_10; // [esp+18h] [ebp-24h]
  int record_state; // [esp+20h] [ebp-1Ch]
  int given_state; // [esp+24h] [ebp-18h]
  int new_record; // [esp+28h] [ebp-14h] BYREF
  int record; // [esp+2Ch] [ebp-10h]
  _DWORD *link; // [esp+30h] [ebp-Ch]
  int current; // [esp+34h] [ebp-8h]
  char at_end; // [esp+38h] [ebp-4h]

  if ( statement_count == event_index )
  {
    if ( location_kind )
      ccm_template_error(str_add_sclife_end);
    event_index = statement_count - 1;
    at_end = 1;
  }
  else
  {
    at_end = 0;
  }
  current = variable;
  if ( *(_BYTE *)(variable + 20) != 102 )
  {
    if ( *(_BYTE *)(current + 20) != 96 )
      ccm_template_error(str_add_sclife);
    current = variable;
    *(_BYTE *)(variable + 20) = 102;
    *(_DWORD *)(current + 4) = 0;
  }
  link = (_DWORD *)variable;
  for ( record = *(_DWORD *)variable; ; record = *(_DWORD *)current )
  {
    if ( !record || (current = record, *(_BYTE *)(record + 20) != 81) || *(_DWORD *)(current + 44) > event_index )
    {
      allocate_location_symbol(&new_record);
      current = new_record;
      *(_DWORD *)(new_record + 4) = location_bits & 0xFFFFFFF | ((location_kind & 7) << 28);
      *(_DWORD *)current = record;
      *(_DWORD *)(current + 44) = event_index;
      if ( at_end )
        *(_DWORD *)(current + 8) |= 0x40000u;
      if ( action_flag )
      {
        action_boundary_slot_10 = get_act_handle(event_index)->action_boundary_slot_10;
        *(_DWORD *)(current + 12) = action_boundary_slot_10[4];
        *(_DWORD *)(current + 8) &= ~4u;
        if ( ((_BYTE)action_boundary_slot_10[5] & 1) != 0 )
          *(_DWORD *)(current + 8) |= 4u;
      }
      *link = new_record;
      ++*(_DWORD *)(variable + 4);
      return new_record;
    }
    if ( *(_DWORD *)(current + 44) == event_index )
      break;
    link = (_DWORD *)record;
  }
  if ( ((*(_DWORD *)(current + 4) >> 28) & 7) != 0 )
  {
    record_state = 0;
  }
  else if ( (*(_BYTE *)(current + 10) & 4) != 0 )
  {
    record_state = 2;
  }
  else
  {
    record_state = 1;
  }
  if ( location_kind )
  {
    given_state = 0;
  }
  else if ( (at_end & 0x40000) != 0 )
  {
    given_state = 2;
  }
  else
  {
    given_state = 1;
  }
  switch ( record_state + 4 * given_state )
  {
    case 1:
    case 2:
    case 6:
      goto LABEL_28;
    case 4:
    case 5:
    case 8:
    case 9:
    case 10:
      result = 0;
      break;
    default:
      ccm_template_error(str_add_sclife_al_ll);
LABEL_28:
      current = record;
      *(_DWORD *)(record + 4) = location_bits & 0xFFFFFFF | ((location_kind & 7) << 28);
      if ( at_end )
        *(_DWORD *)(current + 8) |= 0x40000u;
      result = record;
      break;
  }
  return result;
}
