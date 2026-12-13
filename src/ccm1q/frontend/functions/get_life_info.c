#include "compiler_abi.h"
extern SdsSourceBinding *__cdecl find_binding_at(SdsSourceScopeOwner *owner, unsigned int bitmap_position, int list_selector);
extern int __cdecl ccm_template_error(char *Source);
extern char str_get_life_info[];
extern char str_get_life_info_2[];
extern unsigned int statement_count;
SdsSourceBinding *__cdecl get_life_info(unsigned int *life_info, int **event_list, unsigned int bitmap_position, SdsSourceScopeOwner *owner, int *start_event);

SdsSourceBinding *__cdecl get_life_info(
        unsigned int *life_info,
        int **event_list,
        unsigned int bitmap_position,
        SdsSourceScopeOwner *owner,
        int *start_event)
{
  SdsSourceBinding *result;
  int *examined_event;
  int *following_event;
  int *event;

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
      if ( *((unsigned char *)event + 20) != 81 || event[11] >= bitmap_position )
        break;
      event = (int *)*event;
    }
    if ( *((unsigned char *)examined_event + 20) == 81 && examined_event[11] == bitmap_position )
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
          return (SdsSourceBinding *)ccm_template_error(str_get_life_info);
        }
      }
      else
      {
        *life_info = 2;
        life_info[1] = event;
        return (SdsSourceBinding *)event;
      }
    }
    else
    {
      *life_info = 1;
      return (SdsSourceBinding *)life_info;
    }
  }
  else
  {
    while ( 1 )
    {
      following_event = (int *)*event;
      if ( !*event || *((unsigned char *)following_event + 20) != 81 )
        break;
      event = (int *)*event;
    }
    if ( !following_event )
      ccm_template_error(str_get_life_info_2);
    if ( event[11] == statement_count - 1 && (*((unsigned char *)event + 10) & 4) != 0 )
    {
      *life_info = 3;
      return (SdsSourceBinding *)life_info;
    }
    else
    {
      *life_info = 4;
      return (SdsSourceBinding *)life_info;
    }
  }
  return result;
}
