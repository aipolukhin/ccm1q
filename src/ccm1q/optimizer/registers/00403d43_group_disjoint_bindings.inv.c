/* Inverse of group_disjoint_bindings (00403d43), from its code: (1) along the cost order
   (DAT_004b7094) while the surplus +0x4c is positive, a binding with a grouping key
   (+0x54) not yet grouped (flag 0x10) gathers the later ones (while the union of their
   statement bitmaps (+0x2c) is not every statement, and their surplus positive) of its
   key, not grouped, disjoint with the union: the first such makes a group binding
   (new_group_binding) put before it, flagged 8, its bitmap a copy of the first one's, the
   members chained (+8) and flagged 0x10, the group's score, surplus and tie their sums;
   a group made is raised (cost_order_raise); (2) along the order each group's members are
   put right after it in chain order with the group's surplus +0x4c as their +0x50, the
   members of one owner (+0x18, not flagged 0x40) gathered under an alias binding
   (new_group_binding, flag 0x20, chained by +0x0c, flagged 0x40, its fields from the first
   and the sums) put before the first and lowered (cost_order_lower), and the group
   unlinked.  The members' order before, their +0x50 and the flags 0x10 and 0x40 are lost:
   a state before (the order, each binding's flags and +0x50) is a member when the two
   passes made again on it (the new bindings the lifetime list's last ones in the order
   made) give the order, the new bindings and the members as they are now
   (inv_group_disjoint_bindings_member: the family by membership).  1, 0, or -1 when the
   model's bounds are passed. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int *cost_head_group __asm__("DAT_004b7094");
extern unsigned int statement_count_group __asm__("DAT_004bd648");
extern unsigned int lifetime_list_disjoint[2] __asm__("DAT_004b85f8");

#define NODES 4096
#define WORDS (1 << 18)
typedef struct
{
  const unsigned int *real;          /* 0 for a binding made by the passes */
  int next, previous;                /* the order (-1 none) */
  int surplus_4c, surplus_50, score, kind, chain, alias, owner_index;
  unsigned int tie, key, owner;
  unsigned char flags;
  int bitmap;                        /* its words' start in the pool (-1: the real one's) */
} Node;
static Node nodes[NODES];
static int node_count, head, made[NODES], made_count;
static unsigned int words[WORDS];
static int word_count, vector_words;

/* a real bitmap's words into the pool */
static int load_bitmap(const unsigned int *vector)
{
  int start = word_count;
  unsigned int k;
  for ( ; vector; vector = (const unsigned int *)vector[0] )
    for ( k = 0; k < vector[1]; ++k )
      if ( word_count == WORDS )
        return -1;
      else
        words[word_count++] = vector[2 + k];
  if ( word_count - start != vector_words )
    return -1;
  return start;
}

static void unlink_node(int x)
{
  if ( nodes[x].next >= 0 )
    nodes[nodes[x].next].previous = nodes[x].previous;
  if ( nodes[x].previous >= 0 )
    nodes[nodes[x].previous].next = nodes[x].next;
  else
    head = nodes[x].next;
}

/* ccm1q_cost_prepend: after the slot's binding (-1: first) */
static void prepend_node(int x, int slot)
{
  int next = slot >= 0 ? nodes[slot].next : head;
  nodes[x].previous = slot, nodes[x].next = next;
  if ( next >= 0 )
    nodes[next].previous = x;
  if ( slot >= 0 )
    nodes[slot].next = x;
  else
    head = x;
}

static int new_node(void)
{
  if ( node_count == NODES || made_count == NODES )
    return -1;
  memset(&nodes[node_count], 0, sizeof(nodes[0]));
  nodes[node_count].next = nodes[node_count].previous = nodes[node_count].chain = nodes[node_count].alias = -1, nodes[node_count].bitmap = -1;
  made[made_count++] = node_count;
  return node_count++;
}

static int below(int other, int x)
{
  return nodes[other].surplus_50 < nodes[x].surplus_50 || (nodes[other].surplus_50 == nodes[x].surplus_50 && nodes[other].tie > nodes[x].tie);
}

static int above(int other, int x)
{
  return nodes[other].surplus_50 > nodes[x].surplus_50 || (nodes[other].surplus_50 == nodes[x].surplus_50 && nodes[other].tie > nodes[x].tie);
}

/* cost_order_raise of a group binding (flag 8: no recount; kind 0) */
static void raise_node(int x)
{
  int at;
  nodes[x].flags |= 4, nodes[x].surplus_50 = nodes[x].surplus_4c;
  for ( at = nodes[x].previous; at >= 0 && below(at, x); at = nodes[at].previous )
    ;
  if ( at != nodes[x].previous )
    unlink_node(x), prepend_node(x, at);
}

static void lower_node(int x)
{
  int last = x, at;
  for ( at = nodes[x].next; at >= 0 && above(at, x); at = nodes[at].next )
    last = at;
  if ( last != x )
    unlink_node(x), prepend_node(x, last);
}

static int full(const unsigned int *a)
{
  int k, rest = (int)(statement_count_group & 31);
  for ( k = 0; k + 1 < vector_words; ++k )
    if ( a[k] != 0xffffffffu )
      return 0;
  return a[vector_words - 1] == (rest ? (1u << rest) - 1 : 0u);
}

static int disjoint(const unsigned int *a, const unsigned int *b)
{
  int k;
  for ( k = 0; k < vector_words; ++k )
    if ( a[k] & b[k] )
      return 0;
  return 1;
}

int inv_group_disjoint_bindings_member(const unsigned int *const *order, int count, const unsigned char *flags_before, const int *surplus50_before)
{
  static int bitmap_of[NODES];
  const unsigned int *at, *lifetimes[NODES];
  int k, p, q, lifetime_count = 0;
  const unsigned char *chunk;
  if ( count > NODES / 2 )
    return -1;
  vector_words = (int)(statement_count_group >> 5) + 1, word_count = 0, node_count = 0, made_count = 0, head = count ? 0 : -1;
  for ( k = 0; k < count; ++k )
  {
    Node *n = &nodes[node_count++];
    const unsigned int *b = order[k];
    memset(n, 0, sizeof(*n));
    n->real = b, n->previous = k - 1, n->next = k + 1 < count ? k + 1 : -1, n->chain = n->alias = -1;
    n->surplus_4c = (int)b[19], n->surplus_50 = surplus50_before[k], n->score = (int)b[18], n->kind = ((const signed char *)b)[0x31];
    n->tie = b[10], n->key = b[21], n->owner = b[6], n->flags = flags_before[k], n->bitmap = -1;
    if ( (bitmap_of[k] = b[11] ? load_bitmap((const unsigned int *)b[11]) : -1) == -1 && b[11] )
      return -1;
  }
  /* (1) the groups */
  for ( p = head; p >= 0 && nodes[p].surplus_4c > 0; p = nodes[p].next )
  {
    int group = -1, last = -1, acc, done;
    unsigned int key = nodes[p].key;
    if ( !key || (nodes[p].flags & 0x10) || bitmap_of[p] < 0 )
      continue;
    acc = word_count;
    if ( word_count + vector_words > WORDS )
      return -1;
    memcpy(words + acc, words + bitmap_of[p], 4u * (unsigned int)vector_words), word_count += vector_words;
    done = full(words + acc);
    for ( q = nodes[p].next; !done && q >= 0 && nodes[q].surplus_4c > 0; q = nodes[q].next )
    {
      if ( nodes[q].key != key || (nodes[q].flags & 0x10) || !nodes[q].real || bitmap_of[q] < 0 || !disjoint(words + acc, words + bitmap_of[q]) )
        continue;
      if ( group < 0 )
      {
        if ( (group = new_node()) < 0 )
          return -1;
        prepend_node(group, nodes[p].previous);
        nodes[group].bitmap = acc, nodes[group].key = key, nodes[group].flags |= 8, nodes[group].chain = p, last = p;
        nodes[p].flags |= 0x10, nodes[p].chain = -1;
        nodes[group].score = nodes[p].score, nodes[group].surplus_4c = nodes[p].surplus_4c, nodes[group].tie = nodes[p].tie;
      }
      for ( k = 0; k < vector_words; ++k )
        words[acc + k] |= words[bitmap_of[q] + k];
      done = full(words + acc);
      nodes[last].chain = q, last = q, nodes[q].flags |= 0x10, nodes[q].chain = -1;
      nodes[group].tie += nodes[q].tie, nodes[group].score += nodes[q].score, nodes[group].surplus_4c += nodes[q].surplus_4c;
    }
    if ( group >= 0 )
      raise_node(group);
  }
  /* (2) the members after their groups, the aliases, the groups out */
  for ( p = head; p >= 0; )
  {
    int s, v8, m, n, next;
    if ( !(nodes[p].flags & 8) )
    {
      p = nodes[p].next;
      continue;
    }
    s = nodes[p].surplus_4c, v8 = p;
    for ( m = nodes[p].chain; m >= 0; v8 = m, m = nodes[m].chain )
      unlink_node(m), nodes[m].surplus_50 = s, prepend_node(m, v8);
    for ( n = nodes[p].chain; n >= 0; n = nodes[n].chain )
    {
      int alias = -1, last = -1, ii;
      if ( nodes[n].flags & 0x40 )
        continue;
      for ( ii = nodes[n].chain; ii >= 0; ii = nodes[ii].chain )
      {
        if ( (nodes[ii].flags & 0x40) || nodes[ii].owner != nodes[n].owner )
          continue;
        if ( alias < 0 )
        {
          if ( (alias = new_node()) < 0 )
            return -1;
          prepend_node(alias, nodes[n].previous);
          nodes[alias].flags |= 0x20, nodes[alias].alias = n, last = n, nodes[n].flags |= 0x40, nodes[n].alias = -1;
          nodes[alias].surplus_50 = nodes[n].surplus_50, nodes[alias].surplus_4c = nodes[n].surplus_4c, nodes[alias].score = nodes[n].score;
          nodes[alias].owner = nodes[n].owner, nodes[alias].kind = nodes[n].kind, nodes[alias].tie = nodes[n].tie;
        }
        nodes[last].alias = ii, last = ii, nodes[ii].alias = -1;
        nodes[alias].surplus_4c += nodes[ii].surplus_4c, nodes[alias].score += nodes[ii].score, nodes[alias].tie += nodes[ii].tie, nodes[ii].flags |= 0x40;
      }
      if ( alias >= 0 )
        lower_node(alias);
    }
    next = nodes[p].next;
    unlink_node(p);
    p = next;
  }
  /* the made bindings: the lifetime list's last ones, in the order made */
  for ( chunk = (const unsigned char *)lifetime_list_disjoint[0]; chunk; chunk = *(const unsigned char *const *)chunk )
    for ( k = 0; k < *(const unsigned short *)(chunk + 4); ++k )
      if ( lifetime_count == NODES )
        return -1;
      else
        lifetimes[lifetime_count++] = ((const unsigned int *const *)(chunk + 8))[k];
  if ( made_count > lifetime_count )
    return 0;
  for ( k = 0; k < made_count; ++k )
    nodes[made[k]].real = lifetimes[lifetime_count - made_count + k];
  /* the order now */
  for ( p = head, at = cost_head_group; p >= 0 && at; p = nodes[p].next, at = (const unsigned int *)at[0] )
    if ( nodes[p].real != at )
      return 0;
  if ( p >= 0 || at )
    return 0;
  /* the fields now: the members', the made bindings' */
  for ( k = 0; k < node_count; ++k )
  {
    const Node *n = &nodes[k];
    const unsigned int *b = n->real;
    const unsigned int *chain = n->chain >= 0 ? nodes[n->chain].real : 0, *alias = n->alias >= 0 ? nodes[n->alias].real : 0;
    if ( (n->flags & 0x18) && (const unsigned int *)b[2] != chain )
      return 0;
    if ( (n->flags & 0x60) && (const unsigned int *)b[3] != alias )
      return 0;
    if ( ((const unsigned char *)b)[0x30] != n->flags && (n->flags & 0x78) )
      return 0;
    if ( (n->flags & 0x10) && (int)b[20] != n->surplus_50 )
      return 0;
    if ( k >= count )
    {
      /* a made binding: its sums (a group's bitmap the union) */
      if ( (int)b[19] != n->surplus_4c || (int)b[18] != n->score || b[10] != n->tie )
        return 0;
      if ( n->flags & 8 )
      {
        int start = load_bitmap((const unsigned int *)b[11]);
        if ( start < 0 || b[21] != n->key || memcmp(words + start, words + n->bitmap, 4u * (unsigned int)vector_words) )
          return 0;
      }
      else if ( b[6] != n->owner || ((const signed char *)b)[0x31] != n->kind || (int)b[20] != n->surplus_50 )
        return 0;
    }
  }
  return 1;
}
