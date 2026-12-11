/* products of doubles, the inner one's result in a frame temporary codexp allocates (allocate_frame_slot 00434378 for
   __muld's result): each statement's own tree run again from a frame start 8 bytes down writes the code's lines with
   the temporary's offset moved alike, one shift (allocate_frame_slot_shift: the core's ADVANCE from an allocation its
   run does not know, the recorded example)
   @expect frame_shifts 3 */
extern double g, h, k, m;
void frame_shift(void)
{
    g = h * k * m;
    g = h * m * k;
    g = k * m * h;
}
