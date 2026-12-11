/* two pointers declared in one register, their webs disjoint (the recorded example's pntr / GLine_Pntr in A5): the
   second web compares `CMP.L #0xFFFFFFFF,0x14(A5)`, a long at offset 20, the structure's member there (parse_postfix_expression
   0043e553 types `h->next` the member's, make_indirection 0048b806 reads it: the original compiler trace so
   its pointer is the structure one though the short one is declared first and owns a web after it (owners_member_access)
   @expect owners_wrong 0 */
struct H { short id; short len; int a[4]; int *next; };
extern unsigned short *gp, *gq;
extern struct H *gh;
extern void use(void *);
extern void sync(void);
void members(void)
{
    unsigned short *pntr;
    struct H *h;
    pntr = gp;
    if (*pntr == 4104) use(pntr);
    pntr += 1;
    if (*pntr == 112) use(pntr);
    sync();
    h = gh;
    if (h->id == 7) use(h);
    if (h->next == (int *) -1) use(h);
    sync();
    pntr = gq;
    if (*pntr == 9) use(pntr);
    sync();
}
