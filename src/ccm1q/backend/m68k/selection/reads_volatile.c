#include "compiler_abi.h"
#include "compiler_operators.h"
extern int poll_break(void);
extern int poll_break_counter;
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern int __cdecl header_is_pointer(int);
extern unsigned int __cdecl ispvol(unsigned int *);
extern int __cdecl ccm_qualifier_test(unsigned char *, int, int);
int __cdecl reads_volatile(int tree);

int __cdecl reads_volatile(int tree)
{
  unsigned int pointed_type[2];
  int visited_opcode;

  if ( (unsigned int)++poll_break_counter >= 0x32 )
    poll_break();
  if ( !tree )
    return 0;
  if ( *(unsigned char *)(tree + 10) == 19 )
  {
    copy_words8(pointed_type, *(unsigned int **)(tree + 28));
    if ( header_is_pointer((int)pointed_type) ? ispvol(pointed_type) : ccm_qualifier_test((unsigned char *)tree, 128, 2) )
      return 1;
  }
  visited_opcode = (char)((const SdsExpression *)tree)->opcode;
  if ( (backend_opcode_class_flags[visited_opcode] & EXPR_CLASS_LEAF) != 0 )
    return ccm_qualifier_test((unsigned char *)tree, 128, 2);
  if ( reads_volatile(*(unsigned int *)(tree + 28)) )
    return 1;
  if ( (backend_opcode_class_flags[visited_opcode] & EXPR_CLASS_UNARY) == 0 && reads_volatile(*(unsigned int *)(tree + 32)) )
    return 1;
  if ( visited_opcode == EXPR_CONDITIONAL || visited_opcode == EXPR_CONDITIONAL_EFFECTS )
    return reads_volatile(*(unsigned int *)(tree + 36));
  else
    return ccm_qualifier_test((unsigned char *)tree, 128, 2);
}
