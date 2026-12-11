/* Inverse of find_obj_an (004633fd), from its code: an action's objects found on its item
   (+0xc, the handle) by its kind (+0x15): 1 its tree (+0x18) anew (refind_item_objects, the
   value); 4 its asm operands (note_asm_operands); 0x14 nothing; 0x17 by the block's end
   kind (+0x24): 0, 1, 2, 6 the uses cleared (clear_use_list), 3, 4, 5, 7 the block's tree
   (+0x30) anew; 0x1c, 0x1d the uses cleared; 0x1e each parameter (the function type
   DAT_004bd6b0's descriptor, next_parameter_record to the 's' record) flagged 0x200 noted
   (note_variable_use), then DAT_004bd658 the count DAT_004bd644; another kind the template
   error.  So the calls made are read off the state (calls[]: kind, the handle and the
   argument; their number), the value refind_item_objects' (from its call: *value_from), the
   count so for 0x1e; each call's effects its own inverse's.  1 when the state reads so, 0
   not, -1 for the template error's kinds, -2 past max. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern InvType function_type_obj_an __asm__("DAT_004bd6b0");
extern unsigned int record_limit_obj_an __asm__("DAT_004bd658");
extern unsigned int record_count_obj_an __asm__("DAT_004bd644");
extern unsigned int __cdecl function_descriptor_obj_an(const InvType *header) __asm__("FUN_004857aa");
extern unsigned char **__cdecl next_parameter_record_obj_an(unsigned char **cursor, unsigned char **start) __asm__("FUN_004870a2");

int inv_find_obj_an(const unsigned char *block, const unsigned int *action, InvObjAnCall *calls, int max, int *count)
{
  const void *handle = (const void *)action[3];
  int n = 0;
#define CALL(k, x) do { if ( n == max ) return -2; calls[n].kind = (k), calls[n].handle = handle, calls[n].argument = (unsigned int)(x), ++n; } while ( 0 )
  *count = 0;
  switch ( ((const unsigned char *)action)[21] )
  {
    case 1:
      CALL(INV_OBJ_AN_REFIND, action[6]);
      break;
    case 4:
      CALL(INV_OBJ_AN_ASM, action[6]);
      break;
    case 0x14:
      break;
    case 0x17:
      switch ( block[36] )
      {
        case 0: case 1: case 2: case 6:
          CALL(INV_OBJ_AN_CLEAR, 0);
          break;
        case 3: case 4: case 5: case 7:
          CALL(INV_OBJ_AN_REFIND, *(const unsigned int *)(block + 48));
          break;
        default:
          return -1;
      }
      break;
    case 0x1c: case 0x1d:
      CALL(INV_OBJ_AN_CLEAR, 0);
      break;
    case 0x1e:
      {
        unsigned char *cursor = (unsigned char *)function_descriptor_obj_an(&function_type_obj_an), **record;
        int depth = 0;
        for ( ;; )
        {
          record = next_parameter_record_obj_an(&cursor, &cursor);
          if ( ((const signed char *)*record)[20] == 115 )
            break;
          if ( *(const unsigned int *)(*record + 8) & 0x200 )
            CALL(INV_OBJ_AN_NOTE_VARIABLE, cursor);
          if ( ++depth > 1 << 16 )
            return -1;
        }
        if ( record_limit_obj_an != record_count_obj_an )
          return 0;
      }
      break;
    default:
      return -1;
  }
#undef CALL
  *count = n;
  return 1;
}
