/* Inverse of peep_put_stage (004825fe), from its code: a stage buffer holds comment text
   at +0 and a label at +512; it prints
     the comments first when they end with a newline,
     then a nonempty label, after a newline when `a2`, and a newline after it when `a3`,
     the comments last when they do not end with a newline,
   empties both and returns whether the label was printed without a newline after it.

   inv_peep_put_stage: the (comments, label) pairs printing text[0..n) with the given a2,
   a3, in closed form, O(n).  A label is one line (no newline in it), so:
     no label        the comments are the text (always one);
     label after     comments ending with a newline: they end at the text's last newline
                     before the label (with a2: the newline before it), one at most;
     label first     ([newline] label [newline] comments not ending with a newline): with
                     a3 the label ends at the first newline, one at most; without, any
                     length up to the first newline (an interval), none when the text ends
                     with a newline.
   Member k: 0 no label, then the label after the comments, then the label first by
   length (inv_peep_stage_member); inv_peep_stage_rank gives a pair's k (-1: not one). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_peep_put_stage(const char *text, int n, int a2, int a3, InvPeepStageSet *set)
{
  int e = n - (a3 != 0), q, p, s;
  set->after_comments = -1, set->first_low = 1, set->first_high = 0;
  /* the label after the comments (with a3 the text ends with its newline): its start
     follows the last newline before its end */
  if ( !a3 || (n >= 1 && text[n - 1] == '\n') )
  {
    const char *last = e > 0 ? memrchr(text, '\n', e) : 0;
    q = last ? (int)(last - text) : -1;
    if ( q >= 0 && q + 1 < e )
    {
      if ( !a2 )
        set->after_comments = q + 1;
      else if ( q >= 1 && text[q - 1] == '\n' )
        set->after_comments = q;
    }
  }
  /* the label first */
  s = a2 != 0;
  if ( a2 && (n < 1 || text[0] != '\n') )
    return 1 + (set->after_comments >= 0);
  {
    const char *first = n > s ? memchr(text + s, '\n', n - s) : 0;
    p = first ? (int)(first - text) : n;
  }
  if ( a3 )
  {
    if ( p < n && p > s && (p + 1 == n || text[n - 1] != '\n') )
      set->first_low = set->first_high = p - s;
  }
  else if ( n > s && text[n - 1] != '\n' && p > s )
    set->first_low = 1, set->first_high = p - s;
  return 1 + (set->after_comments >= 0) + (set->first_high >= set->first_low ? set->first_high - set->first_low + 1 : 0);
}

static void put_part(char *to, const char *from, int length)
{
  memcpy(to, from, length);
  to[length] = 0;
}

void inv_peep_stage_member(const char *text, int n, int a2, int a3, const InvPeepStageSet *set, int k, InvPeepStage *out)
{
  int s = a2 != 0;
  if ( k == 0 )
  {
    put_part(out->comments, text, n), out->label[0] = 0;
    return;
  }
  if ( set->after_comments >= 0 && --k == 0 )
  {
    int c = set->after_comments;
    put_part(out->comments, text, c), put_part(out->label, text + c + s, n - (a3 != 0) - c - s);
    return;
  }
  {
    int l = set->first_low + k - 1;
    put_part(out->label, text + s, l), put_part(out->comments, text + s + l + (a3 != 0), n - s - l - (a3 != 0));
  }
}

int inv_peep_stage_rank(const char *text, int n, int a2, int a3, const InvPeepStageSet *set, const InvPeepStage *stage)
{
  int c = (int)strlen(stage->comments), l = (int)strlen(stage->label), s = a2 != 0, k;
  (void)text;
  if ( !l )
    return c == n ? 0 : -1;
  k = 1 + (set->after_comments >= 0);
  if ( c && stage->comments[c - 1] == '\n' )
    return set->after_comments == c && c + s + l + (a3 != 0) == n ? 1 : -1;
  if ( l < set->first_low || l > set->first_high || s + l + (a3 != 0) + c != n )
    return -1;
  return k + l - set->first_low;
}

/* the rank with the pair's text checked against the member's */
int inv_peep_stage_find(const char *text, int n, int a2, int a3, const InvPeepStageSet *set, const InvPeepStage *stage)
{
  static InvPeepStage member;
  int k = inv_peep_stage_rank(text, n, a2, a3, set, stage);
  if ( k < 0 )
    return -1;
  inv_peep_stage_member(text, n, a2, a3, set, k, &member);
  return !strcmp(member.comments, stage->comments) && !strcmp(member.label, stage->label) ? k : -1;
}
