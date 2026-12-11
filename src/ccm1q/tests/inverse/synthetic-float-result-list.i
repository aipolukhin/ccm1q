/* an unsplit floating call with an argument list (crunch_inline_call_list): the pushes crunch prints before the call
   inside the assignment's action, the list (50 p1 (50 p2)) as split_calls' merge has it, the place of the result in the compiler's call trace
   @expect preimage_print y ff( */
typedef struct { unsigned char b[6]; } pt;
extern float ff(pt *a, pt *b);
extern pt A, B;
extern float y;
void g(void) { y = ff(&A, &B); }
