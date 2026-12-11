/* Inverse of ccm_process_pragma (0041b753), from its code: a token scanned in mode 2
   (ccm_scan_token); an identifier (57) whose spelling is a keyword of the pragma table
   (srcpath, srcfile, ..., by strcmp) runs its handler, the kind its value; another is the
   "ignored pragma" warning; then tokens scanned until the end of the line (55); the value
   55.  So the trace (the first scan with its spelling's first 16 bytes, the handler's
   record, the scans to the end) gives the pragma (inv_ccm_process_pragma_member: 1, or 0;
   -1 for a handler without its own record: region and the trap stubs). */
#include "ccm1q_raw.h"
#include "inverse.h"
typedef struct { const char *keyword; void *handler; } InvPragmaEntry;
extern const InvPragmaEntry pragma_entries_process[] __asm__("PTR_s_srcpath_004a3a60");
int inv_ccm_process_pragma_member(int value, const InvDriverCall *calls, int count)
{
  char spelling[17];
  int k = 1, kind;
  const InvPragmaEntry *entry;
  if ( count < 1 || calls[0].kind != INV_DRIVER_SCAN_TOKEN || calls[0].b != 2 )
    return 0;
  kind = (unsigned short)calls[0].value;
  memcpy(spelling, &calls[0].c, 12), memcpy(spelling + 12, &calls[0].out, 4), spelling[16] = 0;
  if ( kind == 57 )
    for ( entry = pragma_entries_process; entry->keyword; ++entry )
      if ( strlen(entry->keyword) < 16 && !strcmp(entry->keyword, spelling) )
      {
        if ( strcmp(entry->keyword, "maxalign") && strcmp(entry->keyword, "srcpath") && strcmp(entry->keyword, "srcfile") )
          return -1;   /* (a handler without its own record) */
        if ( count < 2 || calls[1].kind != INV_DRIVER_PRAGMA_HANDLER )
          return 0;
        kind = (unsigned short)calls[1].value, k = 2;
        break;
      }
  for ( ; kind != 55; ++k )   /* (the scans to the end of the line) */
  {
    if ( k >= count || calls[k].kind != INV_DRIVER_SCAN_TOKEN || calls[k].b != 2 )
      return 0;
    kind = (unsigned short)calls[k].value;
  }
  return k == count && value == 55;
}
