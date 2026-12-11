/* 004528df get_life_info (BINARY_TAG: string get_life_info) */
#include "ccm1q_raw.h"
extern SdsSourceBindingCandidate *__cdecl find_binding_at(SdsSourceScopeOwnerCandidate *owner, unsigned int bitmap_position, int list_selector) __asm__("FUN_004047fd");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_get_life_info[] __asm__("s_get_life_info_004a7b10");
extern char str_get_life_info_2[] __asm__("s_get_life_info-2_004a7b00");
extern unsigned int statement_count __asm__("DAT_004bd648");
SdsSourceBindingCandidate *__cdecl get_life_info(_DWORD *life_info, int **event_list, unsigned int bitmap_position, SdsSourceScopeOwnerCandidate *owner, int *start_event) __asm__("FUN_004528df");

SdsSourceBindingCandidate *__cdecl get_life_info(
        _DWORD *life_info,
        int **event_list,
        unsigned int bitmap_position,
        SdsSourceScopeOwnerCandidate *owner,
        int *start_event)
{
  SdsSourceBindingCandidate *result; // eax
  int *examined_event; // [esp+18h] [ebp-Ch]
  int *following_event; // [esp+1Ch] [ebp-8h]
  int *event; // [esp+20h] [ebp-4h]

  life_info[4] = event_list;
  life_info[3] = bitmap_position;
  life_info[1] = 0;
  if ( start_event )
    event = start_event;
  else
    event = *event_list;
  if ( bitmap_position < statement_count )
  {
    while ( event )
    {
      examined_event = event;
      if ( *((_BYTE *)event + 20) != 81 || event[11] >= bitmap_position )
        break;
      event = (int *)*event;
    }
    if ( *((_BYTE *)examined_event + 20) == 81 && examined_event[11] == bitmap_position )
    {
      if ( (((unsigned int)examined_event[1] >> 28) & 7) != 0 )
      {
        if ( (((unsigned int)examined_event[1] >> 28) & 7) <= 2 )
        {
          *life_info = 0;
          life_info[1] = event;
          result = find_binding_at(owner, bitmap_position, 1);
          life_info[2] = result;
        }
        else
        {
          return (SdsSourceBindingCandidate *)ccm_template_error(str_get_life_info);
        }
      }
      else
      {
        *life_info = 2;
        life_info[1] = event;
        return (SdsSourceBindingCandidate *)event;
      }
    }
    else
    {
      *life_info = 1;
      return (SdsSourceBindingCandidate *)life_info;
    }
  }
  else
  {
    while ( 1 )
    {
      following_event = (int *)*event;
      if ( !*event || *((_BYTE *)following_event + 20) != 81 )
        break;
      event = (int *)*event;
    }
    if ( !following_event )
      ccm_template_error(str_get_life_info_2);
    if ( event[11] == statement_count - 1 && (*((_BYTE *)event + 10) & 4) != 0 )
    {
      *life_info = 3;
      return (SdsSourceBindingCandidate *)life_info;
    }
    else
    {
      *life_info = 4;
      return (SdsSourceBindingCandidate *)life_info;
    }
  }
  return result;
}
