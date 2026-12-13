#include "compiler_abi.h"
extern int __cdecl ccm_template_error(char *Source);
extern char str_add_sclife_end[];
extern unsigned int statement_count;
extern char str_add_sclife[];
extern int *__cdecl allocate_location_symbol(int *);
extern SdsEventHandleRecord *__cdecl get_act_handle(unsigned int event_index);
extern char str_add_sclife_al_ll[];
int __cdecl add_sclife(int variable, int location_kind, int location_bits, unsigned int event_index, int action_flag);

int __cdecl add_sclife(int variable, int location_kind, int location_bits, unsigned int event_index, int action_flag)
{
  int result;
  SdsAction **action_boundary;
  int record_state;
  int given_state;
  int new_record;
  int record;
  unsigned int *link;
  int current;
  char at_end;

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
  if ( *(unsigned char *)(variable + 20) != 102 )
  {
    if ( *(unsigned char *)(current + 20) != 96 )
      ccm_template_error(str_add_sclife);
    current = variable;
    *(unsigned char *)(variable + 20) = 102;
    *(unsigned int *)(current + 4) = 0;
  }
  link = (unsigned int *)variable;
  for ( record = *(unsigned int *)variable; ; record = *(unsigned int *)current )
  {
    if ( !record || (current = record, *(unsigned char *)(record + 20) != 81) || *(unsigned int *)(current + 44) > event_index )
    {
      allocate_location_symbol(&new_record);
      current = new_record;
      *(unsigned int *)(new_record + 4) = location_bits & 0xFFFFFFF | ((location_kind & 7) << 28);
      *(unsigned int *)current = record;
      *(unsigned int *)(current + 44) = event_index;
      if ( at_end )
        *(unsigned int *)(current + 8) |= 0x40000u;
      if ( action_flag )
      {
        action_boundary = get_act_handle(event_index)->action_boundary;
        *(unsigned int *)(current + 12) = action_boundary[4];
        *(unsigned int *)(current + 8) &= ~4u;
        if ( ((unsigned char)action_boundary[5] & 1) != 0 )
          *(unsigned int *)(current + 8) |= 4u;
      }
      *link = new_record;
      ++*(unsigned int *)(variable + 4);
      return new_record;
    }
    if ( *(unsigned int *)(current + 44) == event_index )
      break;
    link = (unsigned int *)record;
  }
  if ( ((*(unsigned int *)(current + 4) >> 28) & 7) != 0 )
  {
    record_state = 0;
  }
  else if ( (*(unsigned char *)(current + 10) & 4) != 0 )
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
      goto store_lifetime_location;
    case 4:
    case 5:
    case 8:
    case 9:
    case 10:
      result = 0;
      break;
    default:
      ccm_template_error(str_add_sclife_al_ll);
store_lifetime_location:
      current = record;
      *(unsigned int *)(record + 4) = location_bits & 0xFFFFFFF | ((location_kind & 7) << 28);
      if ( at_end )
        *(unsigned int *)(current + 8) |= 0x40000u;
      result = record;
      break;
  }
  return result;
}
