/* Inverse of initialize_scalar (00449ec9), from its code: the type's size
   (backend_type_size_bytes); the node pool marked (node_allocate); the value
   (parse_initializer_element) decayed (decay_operand; a reference the dialect's) and
   converted to a copy of the type (copy_words8, convert_for_assignment, argument 0); a
   constant (opcode 8, not flag 8) of an integral or pointer base (type_base_code 2-5, 9,
   256) as data (add_data_int of its word and the size; member pointers, kind 16, the
   dialect's); floating bases add_data_float (the constant's two words); an address constant
   (opcode 12) as its symbol's text with its offset (ccm_symbol_text, format_number signed),
   its class (backend_type_class) and size (add_data_address); outside the dialect an
   address that needs the frame (opcode 13, a frame register plus an address 72, an
   address read 25) 'Cannot compute initializer at compile time' (report_message_0x12) and
   then its address; anything else 'invalid static initializer' (a trap stub); the pool
   freed to the mark (vfree).  The node's words are read after (the pool's pages stay).
   So the trace, the data section and the converted node are a member when the code run on
   them gives them (inv_initialize_scalar_member: 1, or 0; -1 the dialect, the traps and
   a node not readable). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern signed char dialect_is __asm__("DAT_004be690");
extern unsigned int node_pool_is __asm__("DAT_004a2b28");
extern char third_frame_used_is __asm__("DAT_004a2794");
extern char second_frame_used_is __asm__("DAT_004a2798");
extern int third_frame_register_is __asm__("DAT_004bc76c");
extern int second_frame_register_is __asm__("DAT_004bc7fc");
extern char str_cannot_compute_is[] __asm__("s_Cannot_compute_initializer_at_co_004a7378");

typedef struct { const InvDriverCall *calls; int count, k; } IsState;

static const InvDriverCall *is_take(IsState *s, int kind)
{
  return s->k < s->count && s->calls[s->k].kind == kind ? &s->calls[s->k++] : 0;
}

#define IS_TAKE(c, kind) do { if ( !((c) = is_take(s, (kind))) ) return 0; } while ( 0 )
#define IS_NEED(x) do { if ( !(x) ) return 0; } while ( 0 )

static const InvNode *is_node(unsigned int pointer)
{
  return pointer && inv_decay_operand_readable((const void *)pointer, sizeof(InvNode)) ? (const InvNode *)pointer : 0;
}

/* the address constant's data: its symbol's text, offset, class and size */
static int is_address(IsState *s, unsigned int type_copy, unsigned int value_header, unsigned int space, unsigned int size)
{
  const InvDriverCall *c;
  const InvNode *h = is_node(value_header);
  int offset;
  if ( !h )
    return -1;
  IS_TAKE(c, INV_DRIVER_KIND16);
  IS_NEED(c->a == type_copy);
  if ( c->value )
    return -1;   /* (a member pointer: 0045d351) */
  IS_TAKE(c, INV_DRIVER_SYMBOL_TEXT);
  IS_NEED(c->a == h->left_1c);
  if ( (offset = (int)h->right_20) )
  {
    IS_TAKE(c, INV_DRIVER_FORMAT_NUMBER);
    IS_NEED(c->b == (unsigned int)offset && c->c == 1);
  }
  IS_TAKE(c, INV_DRIVER_TYPE_CLASS);
  IS_NEED(c->a == value_header);
  {
    unsigned int type_class = c->value;
    IS_TAKE(c, INV_DRIVER_ADD_DATA_ADDRESS);
    IS_NEED(c->a == space && c->b == size && c->c == type_class);
  }
  return 1;
}

static int is_scalar(IsState *s, unsigned int declared_type, unsigned int space)
{
  const InvDriverCall *c;
  unsigned int size, mark, value, type_copy;
  int status;
  if ( dialect_is )
    return -1;   /* (the dialect: references, recorded constants, aggregates) */
  IS_TAKE(c, INV_DRIVER_TYPE_SIZE);
  IS_NEED(c->a == declared_type);
  size = c->value;
  IS_TAKE(c, INV_DRIVER_NODE_ALLOCATE);
  mark = c->out;
  IS_TAKE(c, INV_DRIVER_PARSE_INITIALIZER_ELEMENT);
  value = c->value;
  IS_TAKE(c, INV_DRIVER_COPY8);
  IS_NEED(c->b == declared_type);
  type_copy = c->a;
  IS_TAKE(c, INV_DRIVER_KIND8);
  IS_NEED(c->a == declared_type);
  if ( c->value )
    return -1;   /* (a reference: the dialect's) */
  IS_TAKE(c, INV_DRIVER_DECAY);
  IS_NEED(c->a == value);
  value = c->value;
  IS_TAKE(c, INV_DRIVER_ASSIGNMENT_CONVERSION);
  IS_NEED(c->a == type_copy && c->b == value && !c->c);
  if ( (value = c->value) )
  {
    const InvNode *n = is_node(value);
    unsigned int opcode;
    if ( !n )
      return -1;
    opcode = (unsigned char)n->opcode_0a;
    if ( opcode == 8 && !(n->flags_08 & 8) )
    {
      int base;
      IS_TAKE(c, INV_DRIVER_BASE_CODE);
      IS_NEED(c->a == type_copy);
      base = (int)c->value;
      if ( base == 6 || base == 7 || base == 8 )
      {
        /* (a floating constant: add_data_float with the node's two value words) */
        IS_TAKE(c, INV_DRIVER_ADD_DATA_FLOAT);
        IS_NEED(c->a == space && c->b == value + 0x1c && c->c == size && c->d == n->left_1c && c->e == n->right_20);
      }
      else
      {
        if ( !(base >= 2 && base <= 5) && base != 9 && base != 256 )
          return -1;   /* (invalid type for initialization: the message) */
        IS_TAKE(c, INV_DRIVER_KIND16);
        IS_NEED(c->a == type_copy);
        if ( c->value )
          return -1;   /* (a member pointer: 0045d351) */
        IS_TAKE(c, INV_DRIVER_ADD_DATA_INT);
        IS_NEED(c->a == space && c->b == n->left_1c && c->c == size);
      }
    }
    else
    {
      unsigned int header = value;
      if ( opcode != 12 )
      {
        const InvNode *left = is_node(n->left_1c), *right = is_node(n->right_20);
        int frame = opcode == 13;
        if ( !frame && (third_frame_used_is || second_frame_used_is) && opcode == 72 && left && (unsigned char)left->opcode_0a == 10
             && ((third_frame_used_is && (int)left->left_1c == third_frame_register_is) || (second_frame_used_is && (int)left->left_1c == second_frame_register_is))
             && right && (unsigned char)right->opcode_0a == 12 )
          frame = 1, header = n->right_20;
        if ( !frame && opcode == 25 && left && (unsigned char)left->opcode_0a == 12 )
          frame = 1, header = n->left_1c;
        if ( !frame )
          return -1;   /* (invalid static initializer: the message) */
        IS_TAKE(c, INV_DRIVER_MESSAGE12);
        IS_NEED(c->a == (unsigned int)str_cannot_compute_is);
      }
      if ( (status = is_address(s, type_copy, header, space, size)) != 1 )
        return status;
    }
  }
  IS_TAKE(c, INV_DRIVER_VFREE);
  IS_NEED(c->a == (unsigned int)node_pool_is && c->b == mark);
  return 1;
}

int inv_initialize_scalar_member(unsigned int declared_type, unsigned int space, const InvDriverCall *calls, int count)
{
  IsState s;
  int status;
  s.calls = calls, s.count = count, s.k = 0;
  status = is_scalar(&s, declared_type, space);
  return status != 1 ? status : s.k == count;
}
