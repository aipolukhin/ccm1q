/* a narrowed sum's operand (gen_narrowed_promotion_operand): backend_convert_expression_type 00489c3c narrows the sum
   by its operands and retypes the word's integer promotion to a byte over the full read (case 0x19), so the code loads
   the word and adds a byte, MOVE.W _HGparam+0x4A,D0 / ADD.B #0x30,D0 (the recorded example;
   the original compiler trace
   @expect preimage_print yr DriftYear */
struct H { unsigned short Rec_ID; unsigned short Rec_Length; double g[8]; int DriftT; unsigned char DriftDay; unsigned char DriftMonth; unsigned short DriftYear; unsigned short Flags; };
extern struct H HGparam;
extern unsigned char yr;
void narrowed_promotion(void)
{
    yr = HGparam.DriftYear - 2000;
}
