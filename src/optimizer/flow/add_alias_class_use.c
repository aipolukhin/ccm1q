#include "compiler_abi.h"

int alias_class_merge(int, int);
SdsSourceRewriteUse *new_rewrite_use(void);
SdsSourceUseRecord *add_alias_class_use(void *current_context, unsigned int alias_class)
{
  SdsSourceStatement *context = current_context;
  SdsSourceRewriteUse *use;

  for ( use = context->first_use; use && !use->alias_class; use = use->next )
    ;
  if ( use )
  {
    use->alias_class = alias_class_merge(alias_class, use->alias_class);
  }
  else
  {
    use = new_rewrite_use();
    use->owner_identity = 0;
    use->alias_class = alias_class;
    use->next = context->first_use;
    use->context_handle = current_context;
    context->first_use = use;
  }
  return use;
}
