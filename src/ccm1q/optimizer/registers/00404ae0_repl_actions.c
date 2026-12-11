/* 00404ae0 repl_actions (READ: opt_freq's last step: every action's tree through repl_tree at its statement index (kinds 1/0x1c the action's, 2/3 the next), local/parameter declarations through repl_local/repl_param, the exits' trees; exit 6 becomes a return of the frame result) */
#include "ccm1q_raw.h"
extern int poll_break() __asm__("FUN_0048e538");
extern int poll_break_counter __asm__("DAT_004bedc0");
extern void __cdecl repl_tree(unsigned int event_index, SdsNodeCandidate *load_parent, int allow_direct) __asm__("FUN_00404db7");
extern char *__cdecl repl_local(int) __asm__("FUN_004054bc");
extern void __cdecl repl_param(SdsCompilerActionCandidate *parameter_context) __asm__("FUN_004055af");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_unknown_action_3[] __asm__("s_unknown_action_-_3_004a1528");
extern int registers_taken __asm__("DAT_004bdc24");
extern int allocation_size __asm__("DAT_004bdc20");
extern __int64 __cdecl get_ian_asn(void *source_context) __asm__("FUN_00406540");
extern int __cdecl allocate_frame_slot(SdsTypeHeaderCandidate *type_header, char *Source) __asm__("FUN_00434378");
extern SdsTypeHeaderCandidate return_type __asm__("DAT_004bd680");
extern ccm1q_node_candidate *__cdecl frame_off(unsigned int, SdsTypeHeaderCandidate *) __asm__("FUN_00455426");
extern int __cdecl set_ian_asn(int, int, int) __asm__("FUN_00406678");
int *__cdecl repl_actions(int *blocks) __asm__("FUN_00404ae0");

int *__cdecl repl_actions(int *blocks)
{
  int *result; // eax
  unsigned int frame_result_offset; // eax
  SdsCompilerActionCandidate *parameter_context; // [esp+1Ch] [ebp-Ch]
  unsigned int event_index; // [esp+20h] [ebp-8h]
  int *block; // [esp+24h] [ebp-4h]

  event_index = 0;
  result = blocks;
  for ( block = blocks; block; block = (int *)*block )
  {
    for ( parameter_context = (SdsCompilerActionCandidate *)block[4];
          parameter_context;
          parameter_context = parameter_context->next )
    {
      if ( (unsigned int)++poll_break_counter >= 0x32 )
        poll_break();
      switch ( parameter_context->kind_15 )
      {
        case 1u:
        case 0x1Cu:
          event_index = *(_DWORD *)(parameter_context->polymorphic_0c + 24);
          repl_tree(event_index, (SdsNodeCandidate *)parameter_context->polymorphic_payload_18, 1);
          break;
        case 2u:
        case 3u:
          repl_tree(event_index + 1, (SdsNodeCandidate *)parameter_context->polymorphic_payload_18, 0);
          break;
        case 4u:
          event_index = *(_DWORD *)(parameter_context->polymorphic_0c + 24);
          break;
        case 5u:
        case 6u:
        case 7u:
        case 8u:
        case 9u:
        case 0xAu:
        case 0xBu:
        case 0xCu:
        case 0xDu:
        case 0xEu:
        case 0xFu:
        case 0x10u:
        case 0x11u:
        case 0x14u:
        case 0x15u:
        case 0x18u:
        case 0x19u:
        case 0x1Au:
        case 0x1Bu:
          continue;
        case 0x12u:
          repl_local((int)parameter_context);
          break;
        case 0x13u:
          repl_param(parameter_context);
          break;
        case 0x17u:
          event_index = *(_DWORD *)(parameter_context->polymorphic_0c + 24);
          break;
        case 0x1Du:
          event_index = *(_DWORD *)(parameter_context->polymorphic_0c + 24);
          break;
        case 0x1Eu:
          event_index = *(_DWORD *)(parameter_context->polymorphic_0c + 24);
          break;
        default:
          ccm_template_error(str_unknown_action_3);
          break;
      }
    }
    switch ( *((_BYTE *)block + 36) )
    {
      case 3:
      case 4:
      case 5:
        repl_tree(event_index, (SdsNodeCandidate *)block[12], 1);
        break;
      case 6:
        *((_BYTE *)block + 36) = 4;
        __SET_PAIR__(registers_taken, allocation_size, get_ian_asn((void *)block[7]));
        frame_result_offset = allocate_frame_slot(&return_type, nullptr);
        block[12] = (int)frame_off(frame_result_offset, &return_type);
        set_ian_asn(block[7], allocation_size, registers_taken);
        break;
      default:
        break;
    }
    result = (int *)*block;
  }
  return result;
}
