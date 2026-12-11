/* an assignment inside a condition (the recorded example `if (++GRAPHSCL_INDEX > 8)`): its store an emission of its own
   before the condition's compare of the variable
   @expect condition_splits 2 */
extern unsigned char gsi;
extern unsigned char kb;
extern short gw;
void condition_store(void)
{
  if (kb == 0x26)
  {
    if (++gsi > 8)
      gsi = 8;
  }
  if ((gw -= 3) < 0)
    gw = 0;
}
