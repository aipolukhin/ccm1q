#include "compiler_abi.h"
#include "options_file.h"
extern unsigned int __cdecl item_tree(int);
extern int __cdecl has_side_effects(int);
extern int __cdecl ccm_qualifier_test(SdsTypeHeader *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask);
int *__cdecl sole_definition_reference(int definition_item);

int *__cdecl sole_definition_reference(int definition_item)
{
  int assignment_node;
  int *reference;
  int *only_definition;

  only_definition = 0;
  for ( reference = *(int **)(definition_item + 28); reference; reference = (int *)*reference )
  {
    if ( reference[3] && *((unsigned char *)reference + 38) )
      return 0;
    if ( !reference[3] && *((unsigned char *)reference + 33) > (int)*((unsigned char *)reference + 35) && !*((unsigned char *)reference + 32) )
    {
      if ( only_definition )
        return 0;
      if ( (*(unsigned char *)(reference[4] + 20) & 6) == 6 )
      {
        assignment_node = item_tree(definition_item);
        if ( !assignment_node
          || has_side_effects(*(unsigned int *)(assignment_node + 32))
          || ccm_qualifier_test(*(SdsTypeHeader **)(assignment_node + 28), 0x80u, 2u)
          || !compiler_options.honor_volatile_qualifiers )
        {
          return 0;
        }
        only_definition = reference;
      }
    }
  }
  return only_definition;
}
