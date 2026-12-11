/* a float global stored from a float member through a pointer (the recorded example `first_grav_point =
   Next_Recall_Grav_Rec->gravity`, MOVE.L 0x14(A0),_first_grav_point)
   @expect preimage_print first_grav_point first_grav_point = Next_Recall_Grav_Rec->gravity */
struct Grav_Rec { long a, b, c, d, e; float gravity; };
extern struct Grav_Rec *Next_Recall_Grav_Rec;
extern float first_grav_point;
void f(void)
{
    first_grav_point = Next_Recall_Grav_Rec->gravity;
}
