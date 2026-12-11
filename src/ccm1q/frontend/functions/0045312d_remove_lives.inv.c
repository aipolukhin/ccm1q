/* Inverse of remove_lives (0045312d), from its code: along the scope owners (DAT_004bd650)
   with a membership (+0x20) whose payload (+0x24) is a life list (kind 102 at +0x14): along
   its cells (+0, while of kind 81) a cell of a home (tag at bit 28 of +4) not flagged 4
   (+0x0a) flagged 0x40000 (+8) when its home is unused by the event's (get_act_handle of
   +0x2c) sources (home_unused_by_sources), a cell without home or flag when the event's
   sources share a binding (common_binding_of_sources); a following cell of kind 81 with
   the same home word removed (remove_life), else the walk goes on.  Then a list of one or
   of two whose second has no word: the union of the owner's bindings' statements (bv_new,
   bv_or of each not redirected +0x2c) holding its descriptor's (+0x2c's +0x10) statements
   (bv_is_sub_null) turns the payload into the first cell's home (kind 97 for a register,
   else 96; +4 the word sign-extended; the template error for none) with the cells after
   it; the union freed (free_bitmap).  So the lists before (each cell's next, word, flags,
   kinds, event) and the trace of those calls are a member when the replay of the code on
   a model of the lists gives the calls and the cells and payloads now
   (inv_remove_lives_member: 1, or 0; -1 for the template error or past the model); the
   calls' effects are their inverses'. */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned int statement_count_lives __asm__("DAT_004bd648");
#define CELLS 65536
static const InvLifeCell *cells_before;
static int cell_total;
static const unsigned int *model_next[CELLS];
static unsigned int model_flags[CELLS];
static int canon[CELLS];   /* (a cell in several lists: one model, its first index; by address, tsearch) */
static void *cell_root;
static int by_cell(const void *a, const void *b)
{
  const unsigned int *x = cells_before[*(const int *)a].cell, *y = cells_before[*(const int *)b].cell;
  return x < y ? -1 : x > y;
}
static void no_free(void *node)
{
  (void)node;
}
static const InvDriverCall *trace;
static int trace_count, trace_at, broken;
static const InvDriverCall *expect(int kind, unsigned int a)
{
  if ( broken || trace_at >= trace_count || trace[trace_at].kind != kind || trace[trace_at].a != a )
    return broken = broken ? broken : 1, (const InvDriverCall *)0;
  return &trace[trace_at++];
}
static int place_of(unsigned int word)
{
  return (int)((word & 0x0fffffffu) | (word & 0x08000000u ? 0xf0000000u : 0));
}
/* a cell's model index in the list's part of the snapshot */
static int find(const InvLifeList *list, const unsigned int *cell)
{
  int k;
  for ( k = list->first_cell; k < list->first_cell + list->cell_count; ++k )
    if ( cells_before[k].cell == cell )
      return canon[k];
  return -1;
}
int inv_remove_lives_member(const InvLifeList *lists, int list_count, const InvLifeCell *cells, const InvDriverCall *calls, int count)
{
  int l, k;
  trace = calls, trace_count = count, trace_at = 0, broken = 0, cells_before = cells, cell_total = 0;
  for ( l = 0; l < list_count; ++l )
    cell_total = lists[l].first_cell + lists[l].cell_count;
  if ( cell_total > CELLS )
    return -1;
  cell_root = 0;
  for ( k = 0; k < cell_total; ++k )
  {
    int **at;
    canon[k] = k;
    if ( !(at = (int **)tsearch(&canon[k], &cell_root, by_cell)) )
      return tdestroy(cell_root, no_free), -1;
    canon[k] = **at;
    model_next[k] = cells[k].next, model_flags[k] = cells[k].flags;
  }
  tdestroy(cell_root, no_free), cell_root = 0;
  for ( l = 0; l < list_count && !broken; ++l )
  {
    const InvLifeList *list = &lists[l];
    const unsigned int *payload = list->payload;
    unsigned int list_count_now = list->count, word_now = list->word;
    const unsigned int *head_now = list->head;
    unsigned char kind_now = list->kind;
    int c = list->head ? find(list, list->head) : -1;
    while ( c >= 0 && cells[c].kind == 81 && !broken )
    {
      const unsigned int *next = model_next[c];
      /* (the flag 4 of +0x0a is bit 0x40000 of +8: a cell flagged here is flagged on its next turn) */
      int n = next ? find(list, next) : -1, tag = (int)(cells[c].word >> 28 & 7), flagged = (model_flags[c] & 0x40000) != 0;
      if ( tag || flagged )
      {
        if ( tag && !flagged )
        {
          const InvDriverCall *h = expect(INV_DRIVER_ACT_HANDLE, cells[c].index), *u;
          if ( !h || !(u = expect(INV_DRIVER_HOME_UNUSED, ((const unsigned int *)h->value)[3])) || u->b != h->value || u->c != (unsigned int)list->owner || (int)u->d != tag
               || (int)u->e != place_of(cells[c].word) )
            return 0;
          if ( u->value )
            model_flags[c] |= 0x40000;
        }
      }
      else
      {
        const InvDriverCall *h = expect(INV_DRIVER_ACT_HANDLE, cells[c].index), *b;
        if ( !h || !(b = expect(INV_DRIVER_COMMON_BINDING, ((const unsigned int *)h->value)[3])) || b->b != h->value || b->c != (unsigned int)list->owner )
          return 0;
        if ( b->value )
          model_flags[c] |= 0x40000;
      }
      if ( next && n >= 0 && cells[n].kind == 81 && tag && cells[c].word == cells[n].word )
      {
        const InvDriverCall *r = expect(INV_DRIVER_REMOVE_LIFE, (unsigned int)payload);
        if ( !r || r->b != (unsigned int)next )
          return 0;
        model_next[c] = model_next[n], --list_count_now;
      }
      else
        c = n;
    }
    if ( broken )
      break;
    if ( list_count_now == 2 || list_count_now == 1 )
    {
      int c6 = head_now ? find(list, head_now) : -1, c5 = -1;
      if ( c6 < 0 )
        return -1;
      if ( list_count_now == 2 && (c5 = model_next[c6] ? find(list, model_next[c6]) : -1) < 0 )
        return -1;
      if ( list_count_now == 1 || !cells[c5].word )
      {
        const InvDriverCall *made = expect(INV_DRIVER_BV_NEW, statement_count_lives), *sub;
        const unsigned int *binding;
        if ( !made || made->b != 0 )
          return 0;
        for ( binding = (const unsigned int *)list->owner[22]; binding; binding = (const unsigned int *)binding[1] )
          if ( !binding[8] && (!expect(INV_DRIVER_BV_OR, made->value) || trace[trace_at - 1].b != binding[11]) )
            return 0;
        if ( payload[11] )
        {
          if ( !(sub = expect(INV_DRIVER_BV_SUB, ((const unsigned int *)payload[11])[4])) || sub->b != made->value )
            return 0;
          if ( sub->value )
          {
            unsigned int w = cells[c6].word;
            if ( !w )
              return -1;
            kind_now = (w >> 28 & 7) == 1 ? 97 : 96, word_now = (unsigned int)place_of(w);
            head_now = list_count_now == 2 ? model_next[c5] : model_next[c6];
          }
        }
        if ( !expect(INV_DRIVER_FREE_BITMAP, made->value) )
          return 0;
      }
    }
    /* the payload now */
    if ( (const unsigned int *)payload[0] != head_now || ((const unsigned char *)payload)[20] != kind_now || (kind_now == 102 ? payload[1] != list_count_now : payload[1] != word_now) )
      return 0;
  }
  if ( broken || trace_at != count )
    return broken == 2 ? -1 : 0;
  for ( k = 0; k < cell_total; ++k )
    if ( cells[k].cell[2] != model_flags[canon[k]] )
      return 0;
  return 1;
}
