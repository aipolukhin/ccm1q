#include "compiler_abi.h"
extern int alias_class_merge(int, int);
extern SdsSourceRewriteUse *new_rewrite_use();
SdsSourceUseRecord *add_alias_class_use(void *current_context, unsigned int alias_class)
{
  SdsSourceRewriteUse *i;

  for ( i = *((SdsSourceRewriteUse **)current_context + 7); i && !i->alias_class; i = i->next )
    ;
  if ( i )
  {
    i->alias_class = alias_class_merge(alias_class, i->alias_class);
  }
  else
  {
    i = new_rewrite_use();
    i->owner_identity = 0;
    i->alias_class = alias_class;
    i->next = *((struct SdsSourceRewriteUse **)current_context + 7);
    i->context_handle = current_context;
    *((unsigned int *)current_context + 7) = i;
  }
  return i;
}
