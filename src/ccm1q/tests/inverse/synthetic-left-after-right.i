/* a word compared with a byte's conversion on the right (the recorded example `HGparam.DriftYear ==
   drift_start_rtc.bcd_year`): the byte's conversion crunched into D0 first, the word's pending load into D1 with D0
   busy (inst_pending_left_after_right), under the core's known state
   @expect condition_known any */
struct Grav_Param_Header {
    unsigned short Rec_ID; unsigned short Rec_Length; double Gref; double Gcal1; double TiltxS; double TiltyS;
    double TiltxO; double TiltyO; double Tempco; double Drift; int DriftT; unsigned char DriftDay; unsigned char DriftMonth;
    unsigned short DriftYear; unsigned short Flags;
};
struct rtc_stru { unsigned char bcd_sec, bcd_min, bcd_hour, bcd_d_week, bcd_d_month, bcd_month, bcd_year, status; };
extern struct Grav_Param_Header HGparam;
extern struct rtc_stru drift_start_rtc;
extern void a(void);
void left_after_right(void)
{
    if ( HGparam.DriftYear != drift_start_rtc.bcd_year )
        a();
}
