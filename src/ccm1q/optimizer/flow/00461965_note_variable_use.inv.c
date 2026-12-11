/* Inverse of note_variable_use (00461965), from its code: the current handle DAT_004b8790
   the context; a VARIABLE node of the source record (make_variable_node), its owner under
   flag 4 (ccm_get_expression_owner), the owner's access kind (alias_access_kind of the
   record and its type +0x18) with the table DAT_004a4b70's pair (set_owner_access, no
   expression), the node's use noted (note_use_related, mode 0: the handle's use of the
   owner, made when missing (pushed on the handle's +0x1c); its +0x21 one more, its phase
   word +8 the node, the node's +0x14 it, the owner's related index added).  So the state
   after gives the node (the phase word of the handle's use whose node is a VARIABLE of the
   record), the owner (the use's +0x10) and their ways; the use's +0x21 before one less
   (*count_before; a use made now held 0); no use: the owner released (at the ordinal
   limit).  The ways (inv_ccm_get_expression_owner's), 0 when the state is not so. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern void *current_handle_note_variable __asm__("DAT_004b8790");
extern int access_pairs_note_variable[42] __asm__("DAT_004a4b70");
extern int __cdecl backend_type_class_note_variable(const void *header) __asm__("FUN_00486135");

/* the kind alias_access_kind gives the symbol (its bits 3 at +9, its type's class) */
static int kind_of(const unsigned char *symbol, int kind)
{
  InvValueSet classes;
  int bits;
  inv_alias_access_kind(kind, &bits, &classes);
  if ( bits == 0 ? (symbol[9] & 3) != 0 : bits == 1 ? !(symbol[9] & 1) : (symbol[9] & 3) != 2 )
    return 0;
  return inv_ccm_is_address_register_id_value_set_has(&classes, backend_type_class_note_variable(symbol + 24));
}

int inv_note_variable_use(const void *context, const unsigned int *source_record, const unsigned int **use_out, unsigned char *count_before)
{
  const unsigned int *use;
  const InvNode *node = 0;
  const unsigned char *owner = 0;
  unsigned char before;
  int kind, ways;
  *use_out = 0, *count_before = 0;
  if ( current_handle_note_variable != context )
    return 0;
  for ( use = ((const unsigned int *const *)context)[7]; use; use = (const unsigned int *)use[0] )
  {
    owner = (const unsigned char *)use[4], node = (const InvNode *)use[2];
    if ( !use[3] && owner && node && node->opcode_0a == 9 && node->left_1c == (unsigned int)source_record && node->unknown_14 == (unsigned int)use )
      break;
  }
  if ( !use )
  {
    InvNode model;
    memset(&model, 0, sizeof(model)), model.opcode_0a = 9, model.left_1c = (unsigned int)source_record;
    return inv_ccm_get_expression_owner(&model, 4, source_record, 0) & 4;
  }
  kind = (signed char)owner[48];
  if ( kind < 0 || kind > 20 || !kind_of((const unsigned char *)source_record, kind)
       || inv_set_owner_access(owner, kind, (const unsigned int *)&access_pairs_note_variable[2 * kind], 0, 0) != 1 )
    return 0;
  if ( !(ways = inv_ccm_get_expression_owner(node, 4, source_record, (const unsigned int *)owner)) )
    return 0;
  before = (unsigned char)(((const unsigned char *)use)[0x21] - 1);
  if ( inv_note_use_related_member((const unsigned char *)use, (const unsigned int *)node, owner, 0, &before) != 1 )
    return 0;
  *use_out = use, *count_before = before;
  return ways;
}
