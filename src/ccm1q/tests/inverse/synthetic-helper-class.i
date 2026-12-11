/* the floating helpers' rules one per class (crunch_helper_class): under BSR __muld the operation and its operands are
   doubles, so each literal operand is a double literal alone, not a float one too: four literals no longer fill the
   preimages with float ones (the recorded example, the original compiler trace
   @expect preimage_print DP DCENT * 69.0180 */
extern double DP, DCENT, DCENT2;
void tide(void)
{
    DP = DCENT * 69.0180399 + 5.8538 - DCENT2 * 1.81e-4 - DCENT * 2.2e-7 * DCENT2;
}
