/* 004048a6 binding_at_or_new (READ: an owner's binding at a position (find_binding_at), else a new one (new_binding_at)) */
#include "ccm1q_raw.h"
extern SdsSourceBindingCandidate *__cdecl find_binding_at(SdsSourceScopeOwnerCandidate *owner, unsigned int bitmap_position, int list_selector) __asm__("FUN_004047fd");
extern SdsSourceBindingCandidate *__cdecl new_binding_at(SdsSourceScopeOwnerCandidate *owner, unsigned int raw_context, int list_selector) __asm__("FUN_004048f4");
SdsSourceBindingCandidate *__cdecl binding_at_or_new(SdsSourceScopeOwnerCandidate *owner, unsigned int position, int selector) __asm__("FUN_004048a6");

SdsSourceBindingCandidate *__cdecl binding_at_or_new(
        SdsSourceScopeOwnerCandidate *owner,
        unsigned int position,
        int selector)
{
  SdsSourceBindingCandidate *found; // [esp+Ch] [ebp-4h]

  found = find_binding_at(owner, position, selector);
  if ( !found )
    return new_binding_at(owner, position, selector);
  return found;
}
