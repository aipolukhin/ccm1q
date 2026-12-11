/* Inverse of make_lifetimes (0040394d), from its code: enqueue_owner_bindings, then for
   each flow block (chained by +0) its weight (+0x8c times opt_0a, 1 for 0) and each of its
   statements (+0x18, by +4; the last one skipped when its block's +0x24 byte is 7) each
   use (+0x1c, by word 0) without +0x0c: its variant (+0x14) and invariant (+0x18) bindings
   followed along their redirects (+0x20) to the last, that one stored, its counts +0x38
   and +0x3c raised by the multiplicity (+0x24) and the weight times it.  So the uses after
   give the counts before: each binding's raises summed by the same walk (the bindings
   stored the ends: a binding before any whose redirects end there), its counts before the
   after's less them; the cost order before by inv_enqueue_owner_bindings.  The bindings
   raised (inv_make_lifetimes_raise reads one's sums: 0 for none), their number, or -1
   when a stored binding still redirects. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned short opt_0a_lifetimes __asm__("DAT_004be64a");

typedef struct { const unsigned int *binding; int first, second; } Raise;
#define RAISES 65536
static Raise raises[RAISES];
static int raise_count;
static void *raise_root;

static int by_binding(const void *a, const void *b)
{
  const unsigned int *x = ((const Raise *)a)->binding, *y = ((const Raise *)b)->binding;
  return x < y ? -1 : x > y;
}

static void keep_node(void *node)
{
  (void)node;
}

static int raise_binding(const unsigned int *binding, int first, int second)
{
  Raise key, **found;
  if ( binding[8] )
    return 0;
  key.binding = binding;
  if ( raise_count == RAISES && !tfind(&key, &raise_root, by_binding) )
    return 0;
  raises[raise_count] = key, raises[raise_count].first = raises[raise_count].second = 0;
  found = (Raise **)tsearch(&raises[raise_count], &raise_root, by_binding);
  if ( *found == &raises[raise_count] )
    ++raise_count;
  (*found)->first += first, (*found)->second += second;
  return 1;
}

int inv_make_lifetimes(const unsigned char *first_block)
{
  const unsigned char *block, *statement;
  const unsigned int *use;
  tdestroy(raise_root, keep_node), raise_root = 0, raise_count = 0;
  for ( block = first_block; block; block = *(const unsigned char *const *)block )
  {
    int weight = *(const int *)(block + 0x8c);
    if ( weight )
      weight *= opt_0a_lifetimes;
    if ( !weight )
      weight = 1;
    for ( statement = *(const unsigned char *const *)(block + 0x18); statement; statement = *(const unsigned char *const *)(statement + 4) )
    {
      if ( !*(const unsigned char *const *)(statement + 4) && (*(const unsigned char *const *)(statement + 0x0c))[36] == 7 )
        continue;
      for ( use = *(const unsigned int *const *)(statement + 0x1c); use; use = (const unsigned int *)use[0] )
      {
        int multiplicity = ((const unsigned char *)use)[0x24], k;
        if ( use[3] )
          continue;
        for ( k = 5; k <= 6; ++k )
          if ( use[k] && !raise_binding((const unsigned int *)use[k], multiplicity, weight * multiplicity) )
            return -1;
      }
    }
  }
  return raise_count;
}

int inv_make_lifetimes_raise(const unsigned int *binding, int *first, int *second)
{
  Raise key, **found;
  key.binding = binding;
  if ( !(found = (Raise **)tfind(&key, &raise_root, by_binding)) )
    return *first = *second = 0, 0;
  *first = (*found)->first, *second = (*found)->second;
  return 1;
}
