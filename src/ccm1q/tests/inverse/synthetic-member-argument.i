/* an address inside a structure variable pushed to a variable argument list printed as its member's address `&fx.time`
   (inverse_gen's gen_symbol_member_argument: the push's pointer type lost, the member's starting there; traced:
   the original compiler trace not the char pointer's sum `(((char *) &fx) + 4)`
   @expect argument_print fx &fx.time */
struct G { short a; char c; char d; float time; int n; };
struct G fx;
int sscanf(const char *, const char *, ...);
char *S;
void a1(void) { sscanf(S, "%f", &fx.time); }
