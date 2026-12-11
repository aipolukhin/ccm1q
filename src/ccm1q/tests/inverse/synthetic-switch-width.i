/* switches whose compares emit_switch 004784a2 narrows to the selector's own type (every case value fits it): an
   unsigned short's case 65535 compares CMP.W #0xFFFF (the image's #-1), a short's case -1 the same instruction; the
   case printed as the selector's type has the table's value (switch_case_selector_type; the recorded example's
   `switch (ID)`, case 65535; the original compiler trace
   @expect switch_case_prints 6 */
extern unsigned short us;
extern short ss;
extern void a(void), b(void), c(void);
void f_us(void) { switch (us) { case 4104: a(); break; case 2048: b(); break; case 65535: c(); break; } }
void f_ss(void) { switch (ss) { case 4104: a(); break; case 2048: b(); break; case -1: c(); break; } }
