struct big { long w[46]; };
struct small { long a, b; };
struct big HSurvey, *Last_Survey;
struct small s1, s2;
struct big bigs[4];
int k;
extern void use(struct big *);
void copy_global(void) { if ( Last_Survey ) HSurvey = *Last_Survey; }
void copy_small(void) { s1 = s2; }
void copy_local(void) { struct big t; t = HSurvey; use(&t); }
void copy_index(void) { bigs[k] = HSurvey; }
struct odd { long w[11]; short tail; };
struct odd o1, o2;
struct chars { char c[13]; };
struct chars c1, *cp;
void copy_odd(void) { o1 = o2; }
void copy_chars(void) { c1 = *cp; }
