/* a pointer member compared with -1 where opt_freq caches the pointer constant (float *) -1 in an address register
   (MOVE.W #-1,A4): the source's `(int) q->m != -1` (backend_convert_expression_type 00489c3c at 189-193 retypes the read
   in place, no conversion node) compares the immediate, CMP.L #-1,0x34(A0); `q->m != (float *) -1` (integer_reading_u)
   joins the cached constant, MOVE.L 0x34(A0),D0 / CMP.L A4,D0.  The constant's reading is lost by opt_freq 00401cb0
   (lossy_rules.md, gen_pointer_operand_integer_reading; the recorded example's Raw_Samples, A0 its Gdata_ptr's read)
   @expect integer_reading (signed int) q->m|(int) q->m */
struct S { short id; short len; int a[12]; float *m; };
extern struct S *q;
extern float *r1, *r2, *r3;
extern void g(void);
void integer_reading(void)
{
  if ( r1 == (float *) -1 || r2 == (float *) -1 || r3 == (float *) -1 )
    g();
  for ( ;; )
  {
    if ( q->id == 1 )
    {
      q = (struct S *) ((char *) q + 32);
      continue;
    }
    if ( q->id != 2048 )
      break;
    if ( (int) q->m != -1 )
      q = (struct S *) ((char *) q + q->len);
    else
      q = q + 1;
  }
}
