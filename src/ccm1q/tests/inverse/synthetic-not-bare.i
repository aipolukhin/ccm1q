/* a logical not printed without parentheses of its own (parse_operator's inverse, print_not_bare: a prefix operator binds
   above every binary one)
   @expect statement_mask NG NG = !NV */
int NG, NV;
void not_value(void) { NG = !NV; }
