/* Append the member-pointer representation to the bounded name buffer. */
#include "compiler_abi.h"
#include "options_file.h"
int __cdecl encode_member_pointer(const SdsTypeDescriptor *descriptor, unsigned char *encoding, int offset, int capacity);

int __cdecl encode_member_pointer(const SdsTypeDescriptor *descriptor, unsigned char *encoding, int offset, int capacity)
{
  if ( !compiler_options.encode_member_pointer_representation )
    return offset;
  if ( offset < 0 || offset >= capacity )
    return -1;

  unsigned char representation = 0;
  if ( descriptor )
  {
    unsigned char storage_flags = descriptor->pointer_storage_flags;
    if ( storage_flags & 2 )
      representation = 16;
    else if ( storage_flags & 4 )
      representation = 32;
  }
  encoding[offset] = representation;
  return offset + 1;
}
