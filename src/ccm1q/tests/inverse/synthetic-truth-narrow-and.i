/* a condition's AND of a mask inside a member's low part printed with the member's own read, `!(HN->Flags & 2)`
   (parse_operator's inverse, print_truth_narrow_and: crunch narrows the read under the condition itself; traced:
   the original compiler trace not through the narrowing cast
   @expect bit_test any !(HN->Flags & 2) */
struct P { unsigned short Flags; int Drift; } *HN;
int Opt[4];
void e2(void) { if (HN->Flags & 2) Opt[0] = 1; }
