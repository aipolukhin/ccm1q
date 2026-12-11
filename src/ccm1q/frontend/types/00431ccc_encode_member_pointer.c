/* 00431ccc encode_member_pointer (READ: IDA. With option 0x77 enabled, appends the byte for the selected member-pointer storage representation to the bounded name buffer.) */
#include "ccm1q_raw.h"
extern char opt_77 __asm__("DAT_004be6b7");
int __cdecl encode_member_pointer(const SdsTypeDescriptorCandidate *descriptor, unsigned char *encoding, int offset, int capacity) __asm__("FUN_00431ccc");

int __cdecl encode_member_pointer(const SdsTypeDescriptorCandidate *descriptor, unsigned char *encoding, int offset, int capacity)
{
  if ( !opt_77 )
    return offset;
  if ( offset < 0 || offset >= capacity )
    return -1;

  unsigned char representation = 0;
  if ( descriptor )
  {
    unsigned char storage_flags = descriptor->pointer_storage_flags_0b;
    if ( storage_flags & 2 )
      representation = 16;
    else if ( storage_flags & 4 )
      representation = 32;
  }
  encoding[offset] = representation;
  return offset + 1;
}
