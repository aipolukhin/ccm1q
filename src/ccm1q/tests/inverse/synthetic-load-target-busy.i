/* a call through a member of an array element, `(*DevInfo[SysMode]->Dev2888Int)()` (the recorded example): load takes its
   target register before the load rule's inst (tmpreg, load 262-267), so A0 and A1 are busy when the index's address
   register is chosen: MOVE.L D0,A2 / MOVE.L (_DevInfo,A2),A1 / MOVE.L (A1),A0 / JSR (A0)
   @expect preimage_print r r = (*DevInfo[SysMode]->Dev2888Int)() */
struct NcDevInfo {
    int (*Dev2888Int)();
    void (*DevInit)();
    char *DevStr;
};
extern struct NcDevInfo *DevInfo[5];
extern unsigned char SysMode;
int r;
void nc(void)
{
    r = (*DevInfo[SysMode]->Dev2888Int)();
}
