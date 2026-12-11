/* 0040887c ins_action2 (BINARY_PREFIX: strings ins_action2 - ...) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_ins_action2_end_of_list[] __asm__("s_ins_action2_-_end-of-list_004a18a8");
extern char str_ins_action2_unknown_action_004a18c4[] __asm__("s_ins_action2_-_unknown_action_004a18c4");
extern char str_ins_action2_unknown_action_004a1888[] __asm__("s_ins_action2_-_unknown_action_004a1888");
int __cdecl ins_action2(SdsCompilerBlockCandidate *owner, SdsEventHandleRecordCandidate *handle, SdsCompilerActionCandidate *action, unsigned __int16 owner_flags) __asm__("FUN_0040887c");

int __cdecl ins_action2(
        SdsCompilerBlockCandidate *owner,
        SdsEventHandleRecordCandidate *handle,
        SdsCompilerActionCandidate *action,
        unsigned __int16 owner_flags)
{
  int symbol_class; // [esp+14h] [ebp-1Ch]
  SdsCompilerActionCandidate *position; // [esp+20h] [ebp-10h]
  SdsCompilerActionCandidate *boundary; // [esp+24h] [ebp-Ch]
  char stop_back; // [esp+28h] [ebp-8h]
  char stop_forward; // [esp+28h] [ebp-8h]
  struct SdsEventHandleRecordCandidate *predecessor; // [esp+2Ch] [ebp-4h]
  struct SdsEventHandleRecordCandidate *anchor; // [esp+2Ch] [ebp-4h]

  if ( action->kind_15 == 2 )
  {
    anchor = handle->predecessor_candidate_08;
    if ( anchor )
    {
      position = *anchor->action_boundary_slot_10;
    }
    else
    {
      anchor = handle;
      position = owner->action_list_10;
    }
    stop_forward = 0;
    while ( !stop_forward )
    {
      if ( !position )
        ccm_template_error(str_ins_action2_end_of_list);
      switch ( position->kind_15 )
      {
        case 1u:
        case 3u:
        case 4u:
        case 0xAu:
        case 0xBu:
        case 0xCu:
        case 0xDu:
        case 0xEu:
        case 0xFu:
        case 0x10u:
        case 0x11u:
        case 0x12u:
        case 0x13u:
        case 0x14u:
        case 0x15u:
        case 0x17u:
        case 0x19u:
        case 0x1Au:
        case 0x1Bu:
        case 0x1Du:
          stop_forward = 1;
          break;
        case 2u:
        case 6u:
        case 7u:
        case 8u:
        case 9u:
        case 0x18u:
        case 0x1Eu:
          position = position->next;
          break;
        case 5u:
          if ( *(_BYTE *)(position->polymorphic_payload_18 + 20) == 18 )
          {
            if ( anchor->kind5_boundary_guard_18 )
              position = position->next;
            else
              stop_forward = 1;
          }
          else if ( *(char *)(position->polymorphic_payload_18 + 20) < 16
                 || *(char *)(position->polymorphic_payload_18 + 20) > 79 )
          {
            stop_forward = 1;
          }
          else
          {
            position = position->next;
          }
          break;
        default:
          ccm_template_error(str_ins_action2_unknown_action_004a18c4);
          break;
      }
    }
  }
  else
  {
    position = (SdsCompilerActionCandidate *)handle->action_boundary_slot_10;
    predecessor = handle->predecessor_candidate_08;
    if ( predecessor )
      boundary = *predecessor->action_boundary_slot_10;
    else
      boundary = owner->action_list_10;
    stop_back = 0;
    while ( !stop_back && position != boundary )
    {
      if ( position )
      {
        switch ( position->kind_15 )
        {
          case 1u:
          case 3u:
          case 4u:
          case 6u:
          case 7u:
          case 8u:
          case 9u:
          case 0xBu:
          case 0xCu:
          case 0xDu:
          case 0xEu:
          case 0xFu:
          case 0x10u:
          case 0x11u:
          case 0x13u:
          case 0x15u:
          case 0x17u:
          case 0x19u:
          case 0x1Au:
          case 0x1Bu:
          case 0x1Cu:
            position = position->previous;
            break;
          case 2u:
          case 0xAu:
          case 0x12u:
          case 0x14u:
          case 0x18u:
          case 0x1Du:
          case 0x1Eu:
            position = position->next;
            stop_back = 1;
            break;
          case 5u:
            symbol_class = *(char *)(position->polymorphic_payload_18 + 20);
            if ( symbol_class == 18 || symbol_class == 81 )
            {
              position = position->next;
              stop_back = 1;
            }
            else
            {
              position = position->previous;
            }
            break;
          default:
            ccm_template_error(str_ins_action2_unknown_action_004a1888);
            break;
        }
      }
      else
      {
        position = owner->action_list_10;
        stop_back = 1;
      }
    }
  }
  action->next = position;
  action->previous = position->previous;
  position->previous = action;
  if ( action->previous )
  {
    action->previous->next = action;
    action->previous->flags_14 &= ~2u;
  }
  else
  {
    owner->action_list_10 = action;
  }
  owner->flags_04 |= owner_flags;
  return owner_flags;
}
