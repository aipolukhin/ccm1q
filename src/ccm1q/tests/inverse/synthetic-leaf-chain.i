/* an assignment chain of five (the recorded example's `TILTX = TILTY = TEMP = XANGLE = YANGLE = 0`): remove_sides
   gives e, d, c their own actions and keeps the root's pair `a = (b = 0)` (the assignment of a foldable leaf in place);
   the generated preimages of that action must have its form
   @expect remove_sides_fits any
   @expect chain_links a = b = c = d = e = 0 */
extern int a, b, c, d, e;
void c7(void) { a = b = c = d = e = 0; }
