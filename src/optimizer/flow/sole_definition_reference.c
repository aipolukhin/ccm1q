#include "compiler_abi.h"
#include "options_file.h"
#include "fold_analysis.h"

int item_tree(int);
int has_side_effects(int);
int ccm_qualifier_test(SdsTypeHeader *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask);

SdsSourceUseRecord *sole_definition_reference(SdsSourceStatement *definition)
{
  SdsSourceUseRecord *only = 0;
  for (SdsSourceUseRecord *use = definition->first_use; use; use = use->next) {
    if (use->alias_class && use->alias_definition_count)
      return 0;
    if (use->alias_class || use->definition_count <= use->definition_then_use_count || use->use_count)
      continue;
    if (only)
      return 0;
    const SdsSourceScopeOwner *owner = use->owner_identity;
    if ((owner->owner_flags & (SDS_OWNER_VARIANT | SDS_OWNER_MORTAL)) == (SDS_OWNER_VARIANT | SDS_OWNER_MORTAL)) {
      const SdsExpression *assignment = (const SdsExpression *)item_tree((int)definition);
      if (!assignment || has_side_effects(assignment->high_word_or_right) ||
          ccm_qualifier_test((SdsTypeHeader *)assignment->value_or_left, 0x80u, 2u) ||
          !compiler_options.honor_volatile_qualifiers)
        return 0;
      only = use;
    }
  }
  return only;
}
