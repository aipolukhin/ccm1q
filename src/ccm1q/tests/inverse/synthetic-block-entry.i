/* Phase 12.2 task 12: genblk 004479d4's reuse list at a block's entry (358-367, 715-719).  one_branch: the else block's
   only reference is the condition's branch before it and nothing falls into it (the then block ends with a jump):
   save_reuse_list at the branch, restore_reuse_list at the block: the else arm reads (A1), A1 the condition loaded
   (the recorded example's shape); the join, a jump's and a fall-through's, cleared: A1 loaded again.  two_branches: the
   then block reached by a branch and the fall-through (block_count_expected 0040a2b2 fails): cleared, A1 loaded again;
   the else block's one branch (the second test's, the first's list kept through the fall-through) restores it. */
struct S { unsigned char *map; int *cursor; double *d; int *i; } s;
double r;
int k;
void one_branch(void)
{
  if ( (s.map + *s.cursor)[3] != 1 )
    r = s.d[*s.cursor / 9];
  else
    r = s.i[*s.cursor / 9];
  r = s.i[*s.cursor / 9] + r;
}
void two_branches(void)
{
  if ( (s.map + *s.cursor)[3] != 1 || k )
    r = s.d[*s.cursor / 9];
  else
    r = s.i[*s.cursor / 9];
  r = s.i[*s.cursor / 9] + r;
}
