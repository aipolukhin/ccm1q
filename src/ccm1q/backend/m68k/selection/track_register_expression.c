#include "compiler_abi.h"
extern int __cdecl reads_volatile(int);
extern int __cdecl header_is_bit_field(unsigned char *);
extern int __cdecl sizeof_units(unsigned char *);
extern SdsReuseEntry *reuse_entries;
extern int __cdecl trkreg(int, int, int, char, int);
extern unsigned int register_masks[24];
extern int registers_taken;
extern unsigned int ccm_internal_stack_adjustment;
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern void *__cdecl backend_copy_expression_node(const void *);
extern unsigned int __cdecl make_pointer_type(unsigned int *, unsigned int *);
extern int __cdecl backend_type_class(unsigned char *);
extern int __cdecl alias_class_merge(int, int);
extern int __cdecl types_compatible(unsigned char *, unsigned char *);
unsigned int __cdecl track_register_expression(int tracked_register, int tracked_expression);

unsigned int __cdecl track_register_expression(int tracked_register, int tracked_expression)
{
  unsigned int result;
  unsigned int pointer_type[2];
  int alias_class;
  unsigned int *aliased_entry_copy;
  unsigned int pointed_type[2];
  int pointer_register;
  int expression_size;
  int expression_register;
  unsigned int *entry;
  unsigned int *next_entry;
  unsigned char *aliased_indirection;

  result = reads_volatile(tracked_expression);
  if ( result )
    return result;
  result = header_is_bit_field((unsigned char *)tracked_expression);
  if ( result )
    return result;
  if ( *(unsigned char *)(tracked_expression + 10) == 10 )
  {
    expression_register = *(unsigned int *)(tracked_expression + 28);
    if ( !ccm_internal_stack_adjustment || (result = register_masks[expression_register], (result & ccm_internal_stack_adjustment) == 0) )
    {
      expression_size = sizeof_units((unsigned char *)tracked_expression);
      next_entry = (unsigned int *)reuse_entries;
      while ( next_entry )
      {
        entry = next_entry;
        next_entry = (unsigned int *)*next_entry;
        if ( *((short *)entry + 4) == expression_register && sizeof_units((unsigned char *)entry[3]) == expression_size )
          trkreg(tracked_register, entry[3], 0, *((unsigned char *)entry + 10), entry[4]);
      }
      if ( (register_masks[tracked_register] & registers_taken) != 0 )
      {
        *(unsigned int *)(tracked_expression + 28) = tracked_register;
        trkreg(expression_register, tracked_expression, 1, 0, 0);
        *(unsigned int *)(tracked_expression + 28) = expression_register;
      }
      result = register_masks[expression_register];
      if ( (result & registers_taken) != 0 )
        return trkreg(tracked_register, tracked_expression, 1, 0, 0);
    }
  }
  else
  {
    if ( *(unsigned char *)(tracked_expression + 10) != 19 || *(unsigned char *)(*(unsigned int *)(tracked_expression + 28) + 10) != 10 )
      return trkreg(tracked_register, tracked_expression, 1, 0, 0);
    pointer_register = *(unsigned int *)(*(unsigned int *)(tracked_expression + 28) + 28);
    copy_words8(pointed_type, *(unsigned int **)(tracked_expression + 28));
    next_entry = (unsigned int *)reuse_entries;
    while ( next_entry )
    {
      entry = next_entry;
      next_entry = (unsigned int *)*next_entry;
      if ( *((short *)entry + 4) == pointer_register && types_compatible(pointed_type, (unsigned char *)entry[3]) )
      {
        aliased_entry_copy = backend_copy_expression_node((const void *)entry[3]);
        make_pointer_type(pointed_type, pointer_type);
        copy_words8(aliased_entry_copy, pointer_type);
        aliased_indirection = backend_copy_expression_node((const void *)tracked_expression);
        *((unsigned int *)aliased_indirection + 7) = aliased_entry_copy;
        if ( (*((unsigned short *)aliased_indirection + 4) & 3) != 0 || (*((unsigned short *)aliased_indirection + 4) & 4) == 0 )
          alias_class = backend_type_class(aliased_indirection);
        else
          alias_class = *((unsigned int *)aliased_indirection + 11);
        alias_class = alias_class_merge(*((char *)entry + 10), alias_class);
        trkreg(tracked_register, (int)aliased_indirection, 0, alias_class, entry[4]);
      }
    }
    result = register_masks[pointer_register];
    if ( (result & registers_taken) != 0 )
      return trkreg(tracked_register, tracked_expression, 1, 0, 0);
  }
  return result;
}
