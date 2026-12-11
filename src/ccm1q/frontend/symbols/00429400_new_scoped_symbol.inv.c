/* Inverse of new_scoped_symbol (00429400), from its code: a hashed internal symbol of the
   name and class (ccm_create_internal_symbol, stored at *out), its +0x10 halfword the scope
   stack top's second halfword, installed at that level plus one
   (ccm_install_internal_symbol), the value the out.  So the trace (the creation's and the
   installation's calls) and the symbol now are a member when the calls are those and the
   halfword is the level (inv_new_scoped_symbol_member: 1, or 0); the calls' effects are
   their inverses'. */
#include "ccm1q_raw.h"
#include "inverse.h"
extern const unsigned short *scope_stack_top_scoped __asm__("DAT_004bcc24");
int inv_new_scoped_symbol_member(const unsigned int *const *out, const char *name, char symbol_class, const unsigned int *const *value,
                                 const InvDriverCall *calls, int count)
{
  const unsigned int *symbol = *out;
  unsigned int level = scope_stack_top_scoped[1];
  return value == out && count == 2 && calls[0].kind == INV_DRIVER_CREATE_SYMBOL && calls[0].a == (unsigned int)out && calls[0].b == (unsigned int)name
         && (char)calls[0].c == symbol_class && calls[0].d == 1 && calls[0].value == (unsigned int)symbol && calls[1].kind == INV_DRIVER_INSTALL
         && calls[1].a == (unsigned int)symbol && calls[1].b == level + 1 && ((const unsigned short *)symbol)[8] == level;
}
