/* Inverse of find_scopes (0046fb40), from its code: the scope tree's first-child links copied
   (copy_first_child_links: each scope's cursor +0x0c its first child +4); the function
   scope (DAT_004be880) gets a new statement bitmap (bv_new of the statement count, all ones
   for one statement) at +0x10 and its bit count (bv_count_bits) at +0x14; then along the
   blocks (by +0) and their actions (+0x10, by +0), with the current scope from the function
   scope: an action's item (+0x0c) gets the scope (outer_of_function_scope of it) at +0x14,
   its position (+0x18) set in the current bitmap (bv_set), the scope's count one more; a
   scope enter (kind 0x18) goes to the current scope's cursor child, which gets a new bitmap
   (or-ed with the function scope's when entered from it) and its count; a scope exit
   (0x19) goes back to the parent (+0), whose cursor becomes the child's next sibling (+8),
   the child's bitmap or-ed into the parent's, the parent's count anew; the other listed
   kinds nothing, another the template error.  So the trace of those calls is a member when
   the walk replayed on a model of the cursors and counts (a search tree by scope, tsearch)
   gives the calls, the items' scopes, and the scopes' bitmaps, counts and cursors now
   (inv_find_scopes_member: 1, or 0; -1 for the template error or past the model); each
   call's effects are its inverse's. */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned int *function_scope_find __asm__("DAT_004be880");
extern unsigned int statement_count_find __asm__("DAT_004bd648");
typedef struct { const unsigned int *scope, *cursor; int count, counted; } Scope;
#define SCOPES 4096
static Scope scopes[SCOPES];
static int scope_count, broken;
static void *root;
static const InvDriverCall *trace;
static int trace_count, trace_at;
static int by_scope(const void *a, const void *b)
{
  const unsigned int *x = ((const Scope *)a)->scope, *y = ((const Scope *)b)->scope;
  return x < y ? -1 : x > y;
}
static void no_free(void *node)
{
  (void)node;
}
/* the model of a scope: its cursor its first child until moved */
static Scope *model(const unsigned int *scope)
{
  Scope key, **found;
  key.scope = scope;
  if ( (found = (Scope **)tfind(&key, &root, by_scope)) )
    return *found;
  if ( scope_count == SCOPES )
    return broken = 2, (Scope *)0;
  scopes[scope_count].scope = scope, scopes[scope_count].cursor = (const unsigned int *)scope[1], scopes[scope_count].count = 0, scopes[scope_count].counted = 0;
  if ( !(found = (Scope **)tsearch(&scopes[scope_count], &root, by_scope)) )
    return broken = 2, (Scope *)0;
  ++scope_count;
  return *found;
}
static const InvDriverCall *expect(int kind, unsigned int a, unsigned int b, unsigned int c)
{
  const InvDriverCall *t;
  if ( broken || trace_at >= trace_count || (t = &trace[trace_at])->kind != kind || t->a != a || t->b != b || t->c != c )
    return broken = broken ? broken : 1, (const InvDriverCall *)0;
  return &trace[trace_at++];
}
/* a new bitmap for a scope and its count */
static unsigned int fresh(const unsigned int *scope, unsigned int source)
{
  const InvDriverCall *n = expect(INV_DRIVER_BV_NEW, statement_count_find, statement_count_find == 1, 0), *c;
  Scope *m;
  if ( !n )
    return 0;
  if ( source && !expect(INV_DRIVER_BV_OR, n->value, source, 0) )
    return 0;
  if ( scope[4] != n->value || !(c = expect(INV_DRIVER_BV_COUNT, n->value, 0, 0)) || !(m = model(scope)) )
    return broken = broken ? broken : 1, 0;
  m->count = (int)c->value, m->counted = 1;
  return n->value;
}
static int finish(int result)
{
  tdestroy(root, no_free), root = 0;
  return result;
}
int inv_find_scopes_member(const unsigned int *first, int value, const InvDriverCall *calls, int count)
{
  const unsigned int *block, *action, *current = function_scope_find, *stack[SCOPES];
  unsigned int destination;
  int k, depth = 0;
  trace = calls, trace_count = count, trace_at = 0, broken = 0, scope_count = 0, root = 0;
  if ( !expect(INV_DRIVER_COPY_LINKS, (unsigned int)function_scope_find, 0, 0) || !(destination = fresh(function_scope_find, 0)) )
    return finish(broken == 2 ? -1 : 0);
  for ( block = first; block && !broken; block = (const unsigned int *)block[0] )
    for ( action = (const unsigned int *)block[4]; action && !broken; action = (const unsigned int *)action[0] )
    {
      const unsigned int *item = (const unsigned int *)action[3];
      int kind = ((const unsigned char *)action)[21];
      if ( item )
      {
        const InvDriverCall *o = expect(INV_DRIVER_OUTER_SCOPE, (unsigned int)current, 0, 0);
        if ( !o || item[5] != o->value || !expect(INV_DRIVER_BV_SET, destination, item[6], 1) )
          return finish(broken == 2 ? -1 : 0);
        if ( current )
        {
          Scope *m = model(current);
          if ( !m )
            return finish(-1);
          ++m->count;
        }
      }
      if ( kind == 1 || (kind >= 4 && kind <= 0x15) || kind == 0x17 || (kind >= 0x1a && kind <= 0x1e) )
        continue;
      if ( kind == 0x18 )
      {
        if ( current )
        {
          unsigned int source = current == function_scope_find ? destination : 0;
          Scope *m = model(current);
          if ( !m )
            return finish(-1);
          if ( (current = m->cursor) && !(destination = fresh(current, source)) )
            return finish(broken == 2 ? -1 : 0);
        }
      }
      else if ( kind == 0x19 )
      {
        if ( current && current[0] )
        {
          const unsigned int *next = (const unsigned int *)current[2];
          const InvDriverCall *c;
          Scope *m;
          current = (const unsigned int *)current[0];
          if ( !(m = model(current)) )
            return finish(-1);
          m->cursor = next;
          if ( !expect(INV_DRIVER_BV_OR, current[4], destination, 0) || !(c = expect(INV_DRIVER_BV_COUNT, current[4], 0, 0)) )
            return finish(0);
          destination = current[4], m->count = (int)c->value, m->counted = 1;
        }
      }
      else
        return finish(-1);
    }
  if ( broken || trace_at != count || value )
    return finish(broken == 2 ? -1 : 0);
  /* the scopes now: counted ones their counts, every one its cursor (the tree from the
     function scope by first child +4 and next sibling +8) */
  stack[depth++] = function_scope_find;
  while ( depth )
  {
    const unsigned int *scope = stack[--depth];
    Scope key, **found;
    if ( !scope )
      continue;
    key.scope = scope;
    found = (Scope **)tfind(&key, &root, by_scope);
    if ( found ? (const unsigned int *)scope[3] != (*found)->cursor || ((*found)->counted && (int)scope[5] != (*found)->count) : scope[3] != scope[1] )
      return finish(0);
    if ( depth + 2 > SCOPES )
      return finish(-1);
    stack[depth++] = (const unsigned int *)scope[2], stack[depth++] = (const unsigned int *)scope[1];
  }
  for ( k = 0; k < scope_count; ++k )
    if ( scopes[k].counted && (int)scopes[k].scope[5] != scopes[k].count )
      return finish(0);
  return finish(1);
}
