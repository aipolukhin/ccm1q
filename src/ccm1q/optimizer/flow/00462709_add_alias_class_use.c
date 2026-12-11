/* 00462709 add_alias_class_use (READ: the context's class use merged or made) */
#include "ccm1q_raw.h"
extern int __cdecl alias_class_merge(int, int) __asm__("FUN_004840bc");
extern SdsSourceRewriteUseCandidate *__cdecl new_rewrite_use() __asm__("FUN_004618af");
SdsSourceUseRecordCandidate *__cdecl add_alias_class_use(void *current_context, unsigned int alias_class) __asm__("FUN_00462709");

SdsSourceUseRecordCandidate *__cdecl add_alias_class_use(void *current_context, unsigned int alias_class)
{
  SdsSourceRewriteUseCandidate *i; // [esp+Ch] [ebp-8h]

  for ( i = *((SdsSourceRewriteUseCandidate **)current_context + 7); i && !i->polymorphic_0c; i = i->next )
    ;
  if ( i )
  {
    i->polymorphic_0c = alias_class_merge(alias_class, i->polymorphic_0c);
  }
  else
  {
    i = new_rewrite_use();
    i->owner_identity_10 = nullptr;
    i->polymorphic_0c = alias_class;
    i->next = *((struct SdsSourceRewriteUseCandidate **)current_context + 7);
    i->context_handle_04 = current_context;
    *((_DWORD *)current_context + 7) = i;
  }
  return i;
}
