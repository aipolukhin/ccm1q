/* Inverse of note_source_directory (0047b315), from its code: under opt_32 the source's
   path (an absolute one as it is, a relative one joined to source_base_directory when that
   is set (join_path: the C library's, classified); strncpy of 1026, the last kept 0) cut
   at its base name (basename_offset: after its last '/', then '\\', then ':'): an offset of
   1..199 makes an internal symbol of class 101 named the directory part
   (ccm_create_internal_symbol, not hashed).  So the trace (the absolute test's and the
   offset's records, the symbol's record when made)
   holds the directory: the absolute source up to its base name, or for a relative one a
   directory ending with the source's own directory part (the joined path's head is
   join_path's) (inv_note_source_directory_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char opt_32_source_directory __asm__("DAT_004be672");
extern char source_base_directory_note[1028] __asm__("DAT_004a3640");

/* path_basename's offset by its rules */
static int base_offset(const char *path)
{
  const char *base = path, *p;
  if ( (p = strrchr(base, '/')) )
    base = p + 1;
  if ( (p = strrchr(base, '\\')) )
    base = p + 1;
  if ( (p = strrchr(base, ':')) )
    base = p + 1;
  return (int)(base - path);
}

int inv_note_source_directory_member(const char *source, const InvDriverCall *calls, int count)
{
  static char path[1026];
  const char *name;
  int absolute, length, head;
  if ( !opt_32_source_directory )
    return count == 0;
  if ( count < 1 || calls[0].kind != INV_DRIVER_IS_ABSOLUTE || calls[0].a != (unsigned int)source )   /* (the test's and the offset's records, batch 128) */
    return 0;
  absolute = (int)calls[0].value;
  if ( !absolute && !source_base_directory_note[0] )
    return count == 1;
  if ( absolute )
    strncpy(path, source, 1026), path[1025] = 0;
  if ( count < 2 || calls[1].kind != INV_DRIVER_BASENAME_OFFSET )
    return 0;
  head = (int)calls[1].value;
  if ( absolute && head != base_offset(path) )
    return 0;
  if ( !head || head >= 200 )   /* (no symbol) */
    return count == 2;
  if ( count != 3 || calls[2].kind != INV_DRIVER_CREATE_SYMBOL || calls[2].c != 101 || calls[2].d || !calls[2].value )
    return 0;
  name = (const char *)calls[2].value + 48, length = (int)strlen(name);
  if ( length != head )
    return 0;
  if ( absolute )
    return !strncmp(name, path, (unsigned int)length);
  head = base_offset(source);
  return length >= head && !strncmp(name + length - head, source, (unsigned int)head) && base_offset(name) == length;
}
