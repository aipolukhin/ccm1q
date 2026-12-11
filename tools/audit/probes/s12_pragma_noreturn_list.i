extern void fatal(int);
extern void die(const char *);
extern void stop(void);
#pragma noreturn(fatal, die, stop)
#pragma noreturn()
#pragma maxalign()
struct spread { char c; long l; } spread_value;
int guard(int a) { if ( a < 0 ) fatal(a); if ( a > 100 ) die("x"); if ( a == 7 ) stop(); return a + sizeof(spread_value); }
#pragma noreturn(an_identifier_that_is_quite_long_to_test_the_copy_of_token_text_through_the_cells_abcdefghijklmnopqrstuvwxyz_0123456789)
