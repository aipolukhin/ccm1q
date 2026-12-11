/* switch_prepare 0047adb9 t_gror 00420119 stride: case values spaced by a power of two (the recorded example's
   `switch (x & 0x0E)`, AND.L #0xE,D0 / ROR.L #1,D0); s4: the base subtracted first, SWAP / ROR.L #1 a rotation by 17
   @expect switch_decoded 6 */
extern void a(void), b(void), c(void), d(void), e(void);
struct pkt { char pad[0x19]; unsigned char b19; };
extern struct pkt **pp;
unsigned char uc;
signed char sc;
int ii;
void s1(void)
{
    switch (pp[0]->b19 & 0x0E) {
    case 0: a(); break;
    case 2: b(); break;
    case 4: c(); break;
    case 6: d(); break;
    }
}
void s2(void)
{
    switch (uc) {
    case 10: a(); break;
    case 12: b(); break;
    case 14: c(); break;
    case 16: d(); break;
    case 20: e(); break;
    }
}
void s3(void)
{
    switch (sc) {
    case -8: a(); break;
    case -4: b(); break;
    case 0: c(); break;
    case 4: d(); break;
    case 8: e(); break;
    }
}
void s4(void)
{
    switch (ii) {
    case 0x10000: a(); break;
    case 0x30000: b(); break;
    case 0x50000: c(); break;
    case 0x70000: d(); break;
    case 0x90000: e(); break;
    }
}
