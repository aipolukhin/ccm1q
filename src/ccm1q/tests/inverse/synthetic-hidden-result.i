/* calls whose result is in memory (a double, backend_select_result_rule's non-register path): assigned to an INDIRECT
   (the recorded example `*min = modf(dec_deg, deg)`: MOVE.L A5,A1 / BSR _modf), a bare statement and an operand
   (remove_sides' frame temporary: LEA into A1), a global (MOVE.L #_g,A1), a float's: each emission's first preimage
   codexp takes, typed as the truth's assignment; a void call through a table whose function pointer is read through A1
   (the recorded example `(*DevInfo[SysMode]->Dev2888Int)()`: MOVE.L (_DevInfo,A2),A1 / MOVE.L (A1),A0 / JSR (A0)) has no hidden
   result.  Open: the table call's own preimage (its index loaded into A2 through D0) and the helper call __muld's
   emission alone; the 2 refused are variants reading through an address converted to an integer kind ("ispvol - not ptr")
   @expect hidden_refused 2
   @expect hidden_first_refused 0
   @expect hidden_kind_wrong 0
   @expect hidden_generated 5 */
extern double modf(double x, double *i);
extern double g;
void hidden_result(double x, double *deg, double *min, double *sec)
{
  *min = modf(x, deg);
  modf(x, deg);
  *sec = modf(*min, min) * 60.0;
  g = modf(x, deg);
}
struct device { void (*handler)(); };
extern struct device *devices[4];
extern unsigned char mode;
void table_call(void)
{
  (*devices[mode]->handler)();
}
extern float scale();
void float_result(float *p)
{
  *p = scale();
}
