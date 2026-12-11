/* Inverse of close_call_spills (0048168b), from its code: while there are open spill
   records, in preorder a CALL (19) with flag 1 has its record (+0x28) closed
   (spill_record_close; its operands not visited), another node its left operand, then
   (not unary 0x20) its right, then for 96/97 its third, each only while records stay open.
   The tree is not changed.  So with the tree and the records after: the records the call
   closed are the closed list's first k, closed in the reverse order of their first visits
   (spill_record_close: back on the open list, places lost, an after position among the
   stream's kept end markers); every visited CALL record not closed had none (0 after).
   Visited: every one when records are still open after; else (k >= 1) those up to the
   head's first visit (k = 0: there were no open records).  The k giving the tree are
   0..*max_closed (the longest such prefix; with no open records after only 0 when a
   record visited before the head's first visit has an after position).  Returns 1, or 0
   when no k gives it (open after and a visited record with an after position), -1 for
   a tree beyond the visit table. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char backend_opcode_class_flags_close[98] __asm__("DAT_004bd5a0");
extern InvSpillRecord *spill_open_close __asm__("DAT_004b9d38");
extern InvSpillRecord *spill_closed_close __asm__("DAT_004b9d20");

typedef struct { const InvSpillRecord *record; int position; } Visit;
#define VISITS 65536
static Visit visits[VISITS], first_visits[VISITS];
static int visit_count, overflow;

static void collect(const InvNode *node, int depth)
{
  int op, f;
  if ( !node || overflow )
    return;
  if ( depth > 4096 )
  {
    overflow = 1;
    return;
  }
  op = (signed char)node->opcode_0a, f = backend_opcode_class_flags_close[op];
  if ( op == 19 && (node->flags_08 & 1) )
  {
    if ( visit_count == VISITS )
      overflow = 1;
    else if ( node->unknown_28 )
      visits[visit_count].record = (const InvSpillRecord *)node->unknown_28, visits[visit_count].position = visit_count, ++visit_count;
    return;
  }
  if ( f & 0x10 )
    return;
  collect((const InvNode *)node->left_1c, depth + 1);
  if ( !(f & 0x20) )
    collect((const InvNode *)node->right_20, depth + 1);
  if ( op == 96 || op == 97 )
    collect((const InvNode *)node->third_24, depth + 1);
}

static int by_record(const void *a, const void *b)
{
  const Visit *x = a, *y = b;
  if ( x->record != y->record )
    return x->record < y->record ? -1 : 1;
  return x->position - y->position;
}

static int record_only(const void *a, const void *b)   /* (the first visits: one per record) */
{
  const Visit *x = a, *y = b;
  return x->record == y->record ? 0 : x->record < y->record ? -1 : 1;
}

int inv_close_call_spills(const InvNode *tree, int *max_closed)
{
  int n = 0, k, previous = VISITS + 1;
  const InvSpillRecord *closed;
  *max_closed = 0, visit_count = 0, overflow = 0;
  collect(tree, 0);
  if ( overflow )
    return -1;
  /* each record's first visit: sorted by record, the first of each run kept */
  memcpy(first_visits, visits, sizeof(Visit) * (unsigned int)visit_count);
  qsort(first_visits, (unsigned int)visit_count, sizeof(Visit), by_record);
  for ( k = 0; k < visit_count; ++k )
    if ( !n || first_visits[n - 1].record != first_visits[k].record )
      first_visits[n++] = first_visits[k];
  for ( closed = spill_closed_close; closed; closed = closed->next )
  {
    Visit key, *at;
    key.record = closed, key.position = -1;
    if ( !(at = bsearch(&key, first_visits, (unsigned int)n, sizeof(Visit), record_only)) )
      break;
    if ( at->position >= previous || closed->after_position )
      break;
    previous = at->position, ++*max_closed;
  }
  if ( spill_open_close )
  {
    for ( k = 0; k < visit_count; ++k )
      if ( visits[k].record->after_position )
        return 0;
    return 1;
  }
  if ( *max_closed )
  {
    int head;
    Visit key;
    key.record = spill_closed_close, key.position = -1;
    head = ((Visit *)bsearch(&key, first_visits, (unsigned int)n, sizeof(Visit), record_only))->position;
    for ( k = 0; k < head; ++k )
      if ( visits[k].record->after_position )
      {
        *max_closed = 0;
        break;
      }
  }
  return 1;
}
