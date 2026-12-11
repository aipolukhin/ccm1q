/* products of doubles under a frame link (a structure returned in memory: dofunc 00445424 at 409 sets frame pointer mode
   3), the inner one's result in a frame temporary codexp allocates (allocate_frame_slot 00434378 for __muld's result),
   printed by frame_off 00455426 as a number before "(A6)": each statement's own tree run again from a frame start 8
   bytes down writes the code's lines with the temporary's offset moved alike, one shift (frame_link_slot_shift: the
   core's ADVANCE from an allocation its run does not know, the recorded example's helpers' results)
   @expect frame_shifts 3 */
struct pair { double a, b; };
extern double g, h, k, m;
struct pair frame_link_shift(void)
{
    struct pair p;
    g = h * k * m;
    g = h * m * k;
    g = k * m * h;
    p.a = g;
    p.b = h;
    return p;
}
