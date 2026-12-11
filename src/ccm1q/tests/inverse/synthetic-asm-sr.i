/* the status register written by inline assembly (the recorded example, the recorded example `MOVE.W #0x2700,SR`): no inst template names
   SR, the line the source's own asm statement
   @expect asm_read 3 */
extern void g(void);
int r;
void s1(void) { asm(" MOVE.W #0x2700,SR"); r = 1; }
void s2(void) { g(); asm(" MOVE.W #0x2000,SR"); }
void s3(int k) { if (k) asm(" ORI.W #0x700,SR"); r = k; }
