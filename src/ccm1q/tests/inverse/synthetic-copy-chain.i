/* an assignment chain of five frame doubles copied link to link (the recorded example's
   `v1 = v2 = v3 = v4 = v5 = 0.0`): remove_sides gives v5 = 0.0, v4 = v5, v3 = v4 their own actions and keeps the
   root's pair v1 = (v2 = v3); the pair's code is two copies, so the run read apart must merge back into the chain
   under the reading
   @expect copy_chain v1 = v2 = v3 = v4 = v5 = 0.0 */
extern void h(double, double, double, double, double);
void c5(void) { double v1, v2, v3, v4, v5; v1 = v2 = v3 = v4 = v5 = 0.0; h(v1, v2, v3, v4, v5); }
