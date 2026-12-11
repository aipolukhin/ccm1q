/* a switch the source forced to switch_linears (`#pragma switch(NEXT, force_linears)`, apply_switch_pragma 004782ae):
   its last case going where the switch falls compares 87 to the default (BNE), which switch_linear, the table's first
   and as cheap without a range (the original compiler trace never does; the reading names the forced strategy
   (switch_forced_strategy; the recorded example's pHSurvey->Flags), the unforced switch none
   @expect switch_forced 1 */
struct HS { char pad[124]; unsigned short Flags; };
extern struct HS *pHSurvey;
extern void a(void), b(void), c(void);
void forced(void)
{
#pragma switch(NEXT, force_linears)
    switch (pHSurvey->Flags) { case 1: goto A; case 2: goto B; case 5: break; default: goto C; }
    A: a();
    B: b();
    C: c();
}
void plain(void)
{
    switch (pHSurvey->Flags) { case 1: goto A; case 2: goto B; case 5: break; default: goto C; }
    A: a();
    B: b();
    C: c();
}
