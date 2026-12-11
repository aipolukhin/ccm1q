/* Inverse of rfind_objects (00461dfb), from its code: a walk of an expression tree noting
   its objects' uses on the current handle (DAT_004b8790): each node's owner (object_owner);
   an owner noted by kind (under an indirection of a memory-class operator: a member of no
   memory class by note_use_related and the routing / multiplicity notes by the parent
   operator, else, a leaf, its type class counted (count_alias_use_26, count_type_class_use)
   and its multiplicity; elsewhere with a parent the routing or the type class) and its
   multiplicity (note_use_multiplicity, its mode 1 for a VARIABLE under a parent that is no
   indirection, of no scalar base); a REG its type class (and 26 under a memory operator);
   memory operators (class 2) the handle's class DAT_004bc454 (count_alias_use_25, 27); an
   indirection's post/pre increment its owner's related notes (or 26 without a membership),
   and its type class unless its operand is a leaf with a memory-class owner; the children
   walked (96/97: three, an indirection its operand with itself as parent, a memory
   operator's operands without one), and for a memory-class operator whose operand's class
   differs a 26 count when the handle's class use (the one add_alias_class_use merges) holds
   a +0x26 count and aliases it (chkalias); the value the sum of the nodes' sizes
   (sizeof_units; 50: 0).  The tree is not changed but the owners' marks (object_owner).
   So the calls are read off the state after (the owners by inv_object_owner on the nodes'
   +0xc, the classes by the code's backend_type_class and alias_class_merge, the class use
   followed from the candidate's: present, its class and +0x26 byte; an owner the state no
   longer tells, its call's value from *owners), in order (calls[]:
   kind and arguments, their number in *count); each call's own effects are its inverse's.
   The value, or -1 unmodelled (-2 past max). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char backend_opcode_class_flags_rfind[98] __asm__("DAT_004bd5a0");
extern unsigned int handle_class_rfind __asm__("DAT_004bc454");
extern int __cdecl backend_type_class_rfind(const void *header) __asm__("FUN_00486135");
extern int __cdecl sizeof_units_rfind(const void *header) __asm__("FUN_0048656a");
extern int __cdecl alias_class_merge_rfind(int first, int second) __asm__("FUN_004840bc");
extern int __cdecl chkalias_rfind(int first, int second) __asm__("FUN_00483ea9");

static InvRfindCall *calls;
static int call_count, call_max, failed;
static int use_present, use_counter26;
static unsigned int use_class;

#define FLAGS(op) backend_opcode_class_flags_rfind[(signed char)(op)]

static void call(int kind, unsigned int a, unsigned int b, unsigned int c)
{
  if ( call_count == call_max )
    failed = -2;
  else
    calls[call_count].kind = kind, calls[call_count].a = a, calls[call_count].b = b, calls[call_count++].c = c;
}

/* count_alias_use_25/26/27: the handle's class use merged or made, the 26th counter */
static void count_class(int kind, unsigned int alias_class, const InvNode *node)
{
  call(kind, alias_class, (unsigned int)node, 0);
  if ( !use_present )
    use_present = 1, use_class = alias_class, use_counter26 = 0;
  else
    use_class = (unsigned int)alias_class_merge_rfind((int)alias_class, (int)use_class);
  if ( kind == INV_RFIND_COUNT_26 )
    use_counter26 = (signed char)(use_counter26 + 1);
}

/* count_type_class_use */
static void count_type(const InvNode *node)
{
  call(INV_RFIND_COUNT_TYPE, (unsigned int)node, 0, 0);
  count_class(INV_RFIND_COUNT_25, (unsigned int)backend_type_class_rfind(&node->type), node);
  if ( node->flags_08 & 4 )
    count_class(INV_RFIND_COUNT_25, node->unknown_2c, node);
}

/* object_owner: the node's +0xc when its inverse holds it, else none; when the state after
   no longer tells (a later call of the walk changed the owner's words), the value the call
   gave then (the k-th of *owners: object_owner's inverse held it at its call) */
static const unsigned int *oracle;
static int oracle_count, oracle_at;

static unsigned int owner_of(const InvNode *node)
{
  unsigned int owner = node->unknown_0c;
  int k = oracle_at++;
  if ( !(owner && inv_object_owner(node, (const unsigned int *)owner) > 0) )
  {
    owner = 0;
    if ( inv_object_owner(node, 0) <= 0 )
    {
      if ( k < oracle_count )
        owner = oracle[k];
      else
        failed = -1;
    }
  }
  call(INV_RFIND_OWNER, (unsigned int)node, owner, 0);
  return owner;
}

static int walk(const InvNode *node, int a2, int a3, const InvNode *a4, int a5, int a6, int depth)
{
  int size, op, sum, mode;
  unsigned int owner;
  if ( !node )
    return 0;
  if ( depth > 512 )
    return failed = -1, 0;
  op = (signed char)node->opcode_0a;
  size = op == 50 ? 0 : sizeof_units_rfind(&node->type);
  owner = owner_of(node);
  if ( owner )
  {
    const unsigned char *o = (const unsigned char *)owner;
    mode = op == 9 && a4 && a2 != 19 && inv_type_base_code_scalar_holds(&node->type, 1) != 1;
    if ( a4 && a2 == 19 && (FLAGS(a5) & 0x84) )
    {
      if ( *(const unsigned int *)(o + 0x28) || *(const unsigned int *)(o + 0x20) == 0xffffffffu )
      {
        if ( FLAGS(op) & 0x10 )
        {
          unsigned int again = owner_of(node);
          if ( again && !((const unsigned int *)again)[10] )
          {
            count_class(INV_RFIND_COUNT_26, (unsigned int)backend_type_class_rfind(&a4->type), a4);
            if ( a5 != 51 || a6 != 4 )
              count_type(a4), call(INV_RFIND_MULTIPLICITY, (unsigned int)node, owner, (unsigned int)mode);
          }
        }
      }
      else
      {
        call(INV_RFIND_RELATED, (unsigned int)node, owner, (unsigned int)mode);
        if ( a5 == 51 )
        {
          if ( a6 != 4 )
            call(INV_RFIND_ROUTING_BOTH, (unsigned int)node, owner, (unsigned int)mode), call(INV_RFIND_MULTIPLICITY, (unsigned int)node, owner, (unsigned int)mode);
        }
        else
          call(INV_RFIND_ROUTING, (unsigned int)node, owner, (unsigned int)mode), call(INV_RFIND_MULTIPLICITY, (unsigned int)node, owner, (unsigned int)mode);
      }
    }
    else if ( a4 )
    {
      if ( *(const unsigned int *)(o + 0x20) == 0xffffffffu )
        count_type(a4);
      else
        call(INV_RFIND_ROUTING, (unsigned int)node, owner, (unsigned int)mode);
    }
    call(INV_RFIND_MULTIPLICITY, (unsigned int)node, owner, (unsigned int)mode);
  }
  else if ( op == 10 )
  {
    count_type(node);
    if ( FLAGS(a2) & 0x84 )
      count_class(INV_RFIND_COUNT_26, (unsigned int)backend_type_class_rfind(&node->type), node);
  }
  if ( FLAGS(op) & 2 )
    count_class(INV_RFIND_COUNT_25, handle_class_rfind, node), count_class(INV_RFIND_COUNT_27, handle_class_rfind, node);
  if ( op == 19 )
  {
    const InvNode *operand = (const InvNode *)node->left_1c;
    unsigned int inner;
    if ( node->flags_08 & 0x30 )
    {
      const unsigned char *payload = (const unsigned char *)((const unsigned int *)operand->left_1c)[3];   /* (the operand's +0x1c, its +0xc: the owner) */
      if ( !payload )
        return failed = -1, 0;
      if ( *(const unsigned int *)(payload + 0x20) == 0xffffffffu )
        count_class(INV_RFIND_COUNT_26, (unsigned int)backend_type_class_rfind(&operand->type), operand);
      else
        call(INV_RFIND_RELATED_BOTH, (unsigned int)operand, (unsigned int)payload, 0), call(INV_RFIND_MULTIPLICITY, (unsigned int)operand, (unsigned int)payload, 0);
    }
    if ( !(FLAGS(operand->opcode_0a) & 0x10) || !(inner = owner_of(operand)) || ((const unsigned int *)inner)[10] )
    {
      count_type(node);
      if ( FLAGS(a2) & 0x84 )
        count_class(INV_RFIND_COUNT_26, (unsigned int)backend_type_class_rfind(&node->type), node);
    }
  }
  if ( FLAGS(op) & 0x10 )
    return size;
  sum = size;
  if ( op == 96 || op == 97 )
  {
    sum += walk((const InvNode *)node->left_1c, op, a2, 0, 0, 0, depth + 1);
    sum += walk((const InvNode *)node->right_20, op, a2, a4, a5, a6, depth + 1);
    sum += walk((const InvNode *)node->third_24, op, a2, a4, a5, a6, depth + 1);
    return sum;
  }
  {
    int bare = (FLAGS(op) & 0x86) || op == 33 || op == 49 || op == 50;
    if ( op == 19 )
      return sum + walk((const InvNode *)node->left_1c, 19, a2, node, a2, a3, depth + 1);
    sum += bare ? walk((const InvNode *)node->left_1c, op, a2, 0, 0, 0, depth + 1) : walk((const InvNode *)node->left_1c, op, a2, a4, a5, a6, depth + 1);
    if ( !(FLAGS(op) & 0x20) )
      sum += bare ? walk((const InvNode *)node->right_20, 0, 0, 0, 0, 0, depth + 1) : walk((const InvNode *)node->right_20, op, a2, a4, a5, a6, depth + 1);
    if ( FLAGS(op) & 0x84 )
    {
      int c18 = backend_type_class_rfind(&node->type), c19 = backend_type_class_rfind(&((const InvNode *)node->left_1c)->type);
      if ( c19 != c18 && use_present && use_counter26 && chkalias_rfind(c19, (int)use_class) )
        count_class(INV_RFIND_COUNT_26, (unsigned int)c18, node);
    }
  }
  return sum;
}

int inv_rfind_objects(const InvNode *node, int a2, int a3, const InvNode *a4, int a5, int a6, const InvRfindUse *use_before, const unsigned int *owners, int owner_count,
                      InvRfindCall *out, int max, int *count)
{
  int value;
  calls = out, call_count = 0, call_max = max, failed = 0, oracle = owners, oracle_count = owner_count, oracle_at = 0;
  use_present = use_before->present, use_class = use_before->alias_class, use_counter26 = use_before->counter26;
  value = walk(node, a2, a3, a4, a5, a6, 0);
  *count = call_count;
  return failed ? failed : value;
}
