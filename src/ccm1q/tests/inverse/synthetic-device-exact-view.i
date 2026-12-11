/* Only an existing same-type lvalue may replace the cast array view.
   @expect device_lvalues RR=short[16]@0xfffffd00,RR1_L=signed char@0xfffffd03
   @expect preimage_print byte byte = RR1_L
 */
extern int byte;
void f(void) { byte = ((signed char *) 0xfffffd00u)[3]; }
