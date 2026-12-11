/* Inverse of start_token (0046b3ab), from its code: the token record's +4 the line, its +8
   halfword 1 when DAT_004acae0 is set (else 0), +2 and +0x0c cleared; the scanner's text
   pointer DAT_004bd12c the record's +0x10, DAT_004bd134 the record, DAT_004bd138 and
   DAT_004bd240 0, DAT_004bd130 40; the value the record.  So the words before are lost
   (any); those now and the value are such (inv_start_token_holds: 1 when so, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern int flag_start_token __asm__("DAT_004acae0");
extern unsigned int text_start_token __asm__("DAT_004bd12c");
extern unsigned int record_start_token __asm__("DAT_004bd134");
extern int count_start_token __asm__("DAT_004bd138");
extern int other_start_token __asm__("DAT_004bd240");
extern int room_start_token __asm__("DAT_004bd130");
int inv_start_token_holds(const unsigned char *record, int line, const unsigned char *value)
{
  return value == record && *(const int *)(record + 4) == line && *(const unsigned short *)(record + 8) == (flag_start_token ? 1 : 0)
         && !*(const unsigned short *)(record + 2) && !*(const unsigned int *)(record + 12) && text_start_token == (unsigned int)(record + 16)
         && record_start_token == (unsigned int)record && !count_start_token && !other_start_token && room_start_token == 40;
}
