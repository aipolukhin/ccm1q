/* float locals whose bindings are disjoint share one slot of the temporary area (the recorded example's latMinutes /
   lonMinutes; the original compiler trace opt_freq 00401cb0 gives each binding a slot below avail_asn's free
   top over its statements, add_location_life's note "%-_998-4(A7) <- first" at its start.  two_locals: one web each;
   joined: first's two definitions (the if / else) reach one use, one web, then second's; rewritten: first read and
   written again in one statement (the recorded example's `v1 = v1 * 5.0 / ...`), its statements' lives one binding;
   accumulated: first given by a compound assignment's helper (__addes: its destination read too, the recorded example's
   `v1 += example_symbol()`); the declarations in the uses' order (the records' order the inverse gives the webs)
   @expect frame_webs 8 */
struct fix { int deg_a; int deg_b; float sec_a; int min_a; float sec_b; int min_b; char dir_a; char dir_b; float a; float b; };
extern struct fix fx;
void two_locals(void)
{
    float first, second;
    fx.deg_a = fx.a / 100.0f;
    first = fx.a - 100 * fx.deg_a;
    fx.min_a = first;
    fx.sec_a = (first - fx.min_a) * 60.0f;
    if (fx.dir_a == 83) fx.a *= -1.0f;
    fx.deg_b = fx.b / 100.0f;
    second = fx.b - 100 * fx.deg_b;
    fx.min_b = second;
    fx.sec_b = (second - fx.min_b) * 60.0f;
    if (fx.dir_b == 87) fx.b *= -1.0f;
}
void joined(void)
{
    float first, second;
    if (fx.dir_a == 83) first = fx.a * 2.0f; else first = fx.a - 1.0f;
    fx.min_a = first;
    fx.sec_a = (first - fx.min_a) * 60.0f;
    fx.deg_b = fx.b / 100.0f;
    second = fx.b - 100 * fx.deg_b;
    fx.min_b = second;
    fx.sec_b = (second - fx.min_b) * 60.0f;
}
void rewritten(void)
{
    float first, second;
    fx.deg_a = fx.a / 100.0f;
    first = fx.a - 100 * fx.deg_a;
    first = first * 5.0f / 3.0f;
    fx.min_a = first;
    if (fx.dir_a == 83) fx.a *= -1.0f;
    fx.deg_b = fx.b / 100.0f;
    second = fx.b - 100 * fx.deg_b;
    fx.min_b = second;
    fx.sec_b = (second - fx.min_b) * 60.0f;
}
void accumulated(void)
{
    float first, second;
    fx.deg_a = fx.a / 100.0f;
    first = fx.a - 100 * fx.deg_a;
    first += fx.b;
    fx.min_a = first;
    if (fx.dir_a == 83) fx.a *= -1.0f;
    fx.deg_b = fx.b / 100.0f;
    second = fx.b - 100 * fx.deg_b;
    fx.min_b = second;
    fx.sec_b = (second - fx.min_b) * 60.0f;
}
