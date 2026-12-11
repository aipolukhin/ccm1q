/* Inverse of next_member_record (00486f3a) and next_parameter_record (004870a2), from
   their code: both scan a record chain from the record after the start.  The member scan
   returns a member (classes 'b', 'u', 'w', 'y'); a nested parameter group ('r') is skipped
   past the parameter scan's 's' (115); an aggregate ('t', 'v', 'x'; under the opt_50
   dialect with flag 0x4000 skipped) past its members (member scans while 98) and the
   record after them; others go on.  The parameter scan returns '`', 'a', 'f', 's'; skips
   a nested group ('r') past its 's'; an aggregate past its members; others go on.  So on a
   chain (from a head) the scans' results are a right-to-left table (look_member[k], the
   member scan looking at record k; look_parameter[k]; each skip a memoized chain), and
   the starts whose scan gives a result are the records k with look(k + 1) that result:
   inv_next_member_record_starts gives them (their number; the cursor before any). */
#include "ccm1q_raw.h"
#include "inverse.h"

typedef struct Record { struct Record *next; unsigned char flags_04, unknown_05, flags_06, unknown_07; unsigned int flags_08; unsigned char unknown_0c[8];
                        signed char record_class_14; } Record;
extern char opt_50_dialect_records __asm__("DAT_004be690");

#define RECORDS 8192
static const Record *chain[RECORDS + 1];
static int look_member[RECORDS + 1], look_parameter[RECORDS + 1], skip_parameters[RECORDS + 1], skip_members[RECORDS + 1];   /* indices; n: none, -1 a fault */

static int member_class(int c)
{
  return c == 'b' || c == 'u' || c == 'w' || c == 'y';
}

static int parameter_class(int c)
{
  return c == '`' || c == 'a' || c == 'f' || c == 's';
}

/* the tables for a chain of n records */
static void tables(int n)
{
  int k;
  look_member[n] = look_parameter[n] = n;
  for ( k = n - 1; k >= 0; --k )
  {
    int c = chain[k]->record_class_14, q;
    /* the parameter scan from k + 1 is look_parameter[k + 1]: skip_parameters[k] its 115 */
    q = look_parameter[k + 1];
    skip_parameters[k] = q >= n || q < 0 ? q : chain[q]->record_class_14 == 115 ? q : skip_parameters[q];
    q = look_member[k + 1];
    skip_members[k] = q >= n || q < 0 ? q : chain[q]->record_class_14 != 98 ? q : skip_members[q];
    /* the member scan looking at k */
    if ( member_class(c) )
      look_member[k] = k;
    else if ( c == 'r' )
      q = skip_parameters[k], look_member[k] = q >= n || q < 0 ? q : look_member[q + 1];
    else if ( (c == 't' || c == 'v' || c == 'x') && !(opt_50_dialect_records && (chain[k]->flags_08 & 0x4000)) )
      q = skip_members[k], look_member[k] = q >= n || q < 0 ? q : look_member[q + 1];
    else
      look_member[k] = look_member[k + 1];
    /* the parameter scan looking at k */
    if ( parameter_class(c) )
      look_parameter[k] = k;
    else if ( c == 'r' )
      q = skip_parameters[k], look_parameter[k] = q >= n || q < 0 ? q : look_parameter[q + 1];
    else if ( c == 't' || c == 'v' || c == 'x' )
      q = skip_members[k], look_parameter[k] = q >= n ? -1 : q < 0 ? q : look_parameter[q + 1];   /* (no record after the members: a fault) */
    else
      look_parameter[k] = look_parameter[k + 1];
  }
}

/* the starts on the chain from head whose scan (member: 1, parameter: 0) gives result */
int inv_next_member_record_starts(const void *head, const void *result, int member, const void **starts, int max)
{
  const Record *r;
  int n = 0, k, count = 0, want;
  for ( r = head; r && n < RECORDS; r = r->next )
    chain[n++] = r;
  if ( r )
    return -1;
  tables(n);
  for ( want = n, k = 0; k < n; ++k )
    if ( chain[k] == result )
      want = k;
  if ( result && want == n )
    return 0;
  for ( k = 0; k < n; ++k )
    if ( (member ? look_member[k + 1] : look_parameter[k + 1]) == want && count < max )
      starts[count++] = chain[k];
  return count;
}
