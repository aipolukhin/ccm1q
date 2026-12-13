/* Return the cached mask of register rules for the given backend type class. */
#include "compiler_abi.h"
extern int __cdecl backend_type_class(SdsTypeHeader *type_header);
extern int register_grouping_key_by_class[32];
extern int register_rules[68];
extern unsigned int register_masks[24];
extern char register_grouping_keys_initialized;
unsigned int __cdecl ccm_header_grouping_key(SdsTypeHeader *type_header);

unsigned int __cdecl ccm_header_grouping_key(SdsTypeHeader *type_header)
{
  int *i;
  int matching_register_mask;
  int class_index;
  int class_bit;
  int type_class;

  type_class = backend_type_class(type_header);
  if ( !register_grouping_keys_initialized )
  {
    register_grouping_key_by_class[0] = 0;
    class_index = 1;
    class_bit = 2;
    while ( class_index < 32 )
    {
      matching_register_mask = 0;
      for ( i = register_rules; *i; ++i )
      {
        if ( (*(unsigned int *)*i & class_bit) != 0 )
          matching_register_mask |= register_masks[*(unsigned char *)(*i + 6)];
      }
      register_grouping_key_by_class[class_index++] = matching_register_mask;
      class_bit *= 2;
    }
    register_grouping_keys_initialized = 1;
  }
  return register_grouping_key_by_class[type_class];
}
