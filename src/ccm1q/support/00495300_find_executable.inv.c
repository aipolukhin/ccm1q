/* Inverse of find_executable (00495300), from its code: no size is 0; a name without '.' of
   at most 1022 characters gets ".exe" (a copy of 1028 bytes), then find_on_path (mode 1) of
   the name, the path list, the out and the size; the value its.  So the trace (find_on_path's
   pre-order record: the name given it and its length) and the name give the
   case (inv_find_executable_member: 1, or 0; find_on_path's effects are its inverse's). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char str_exe_find[] __asm__("DAT_004b5e94");
int inv_find_executable_member(const char *name, const char *paths, const char *out, int size, int value, const InvDriverCall *calls, int count)
{
  unsigned int length = (unsigned int)strlen(name);
  int extended = !strchr(name, '.') && length <= 0x3fe;
  if ( !size )
    return count == 0 && value == 0;
  if ( count != 1 || calls[0].kind != INV_DRIVER_FIND_PATH || calls[0].b != 1 || calls[0].c != (unsigned int)paths || calls[0].d != (unsigned int)out
       || (int)calls[0].e != size || (int)calls[0].value != value )
    return 0;
  if ( !extended )
    return calls[0].a == (unsigned int)name && calls[0].out == length;
  return calls[0].a != (unsigned int)name && calls[0].out == length + (unsigned int)strlen(str_exe_find);   /* (the copy: the name and ".exe") */
}
