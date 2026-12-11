/* Inverse of alloc_reg_scope (00403013), from its code: a variable's register scope
   (+0x2c) not enabled (+0x14 0): 0; else its bitmap's (+0x10) avail_asn (event flags
   reset) gives the frame size (DAT_004bdc20) and the registers taken (DAT_004bdc24), a
   register of the variable's type class allocated (allocate_rule_register, none wanted:
   it is taken); none: 0; else the variable (class 96, else the template error) class 97
   with the register (+4), the allocation noted (record_allocation without a binding: its
   opt_5b line only), its lives marked in the register (mark_register_lives without a
   variable: the mask in each flagged entry), 1.  So the state after gives: (0) the scope
   off, or on with the globals avail_asn's and no free rule for the class; (1) the register
   the variable's, its class 96 before and its value any, the registers taken before the
   allocation the globals' without the mask (inv_allocate_rule_register: the class among
   its classes), avail_asn read with the mask ignored in the entries (it was ORed after),
   the entries' flags before without the mask.  1 when the state is the value's, else 0. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int frame_size_scope __asm__("DAT_004bdc20");
extern unsigned int registers_taken_scope __asm__("DAT_004bdc24");
extern unsigned int register_masks_scope[24] __asm__("DAT_004bc490");
extern int __cdecl backend_type_class_scope(const void *header) __asm__("FUN_00486135");
extern unsigned int busy_registers_scope __asm__("DAT_004bdc48");

int inv_alloc_reg_scope(const unsigned char *variable, int value)
{
  const unsigned char *scope = *(const unsigned char *const *)(variable + 44);
  int registers[24], n, k, taken_before, class_bit = 1 << (backend_type_class_scope(variable + 24) & 31), hit = 0;
  unsigned int free_bits, mask;
  if ( !*(const unsigned int *)(scope + 20) )
    return !value;
  if ( !value )
    return inv_avail_asn(*(const unsigned int *const *)(scope + 16), 1, frame_size_scope, registers_taken_scope)
           && (inv_allocate_rule_register(-1, -1, &taken_before) & (unsigned int)class_bit);
  if ( (signed char)variable[20] != 97 || *(const unsigned int *)(variable + 4) >= 24 )
    return 0;
  mask = register_masks_scope[*(const unsigned int *)(variable + 4)];
  if ( !(inv_allocate_rule_register((int)*(const unsigned int *)(variable + 4), -1, &taken_before) & (unsigned int)class_bit)
       || !inv_avail_asn_masked(*(const unsigned int *const *)(scope + 16), 1, frame_size_scope, (unsigned int)taken_before, mask) )
    return 0;
  for ( n = inv_mark_register_lives(0, registers, 24, &free_bits), k = 0; k < n; ++k )
    hit |= registers[k] == (int)*(const unsigned int *)(variable + 4);
  return hit;
}

/* The generating direction (Phase 12.2 task 12): an unreferenced local's block read back from its register.  In a
   function with inline assembly opt_freq 00401cb0 (at 107-123) gives a local no binding allocated alloc_reg_scope's
   register: the first rule allocate_rule_register 004340d0 finds free (busy | taken) under avail_asn 00406726 of the
   variable's scope's statements, the lives the allocation marked there; mark_register_lives then holds it over the
   scope.  SDS debug records keeps the register, not the block (lossy point: the original compiler trace alloc_reg_scope): over the
   statements in order, taken[s] the registers the allocation's lives hold at s, the scope read back is the `order`-th
   maximal run of statements free of `reg` whose union leaves `reg` the first free rule of `type_class` (a run's union
   only grows with it: a maximal run failing the test has no sub-run passing it), the variables of one register taking
   the runs in their declarations' order (each holds its register over its run).  Traced: the original compiler trace
   scope_register.c, analysis/phase12/traces/scope-register-v1.txt (the recorded example's two unreferenced block-scoped `i`
   in D7 where `w` is dead; at function scope D4, the first register free over the whole body).  1 with *first, *last
   (statement indices), else 0.  O(statements + runs x rules) */
int inv_alloc_reg_scope_generate(int type_class, int reg, const unsigned int *taken, int statements, int order, int *first, int *last)
{
  int s = 0, e, k = 0;
  if ( reg < 0 || reg >= 24 || type_class < 0 || type_class >= 32 || inv_rules_off("alloc_reg_scope_block") )
    return 0;
  while ( s < statements )
  {
    unsigned int all = 0;
    if ( taken[s] >> reg & 1 )
    {
      ++s;
      continue;
    }
    for ( e = s; e < statements && !(taken[e] >> reg & 1); ++e )
      all |= taken[e];
    if ( (inv_allocate_rule_register_classes(reg, -1, busy_registers_scope | all) >> type_class & 1) && k++ == order )
    {
      *first = s, *last = e - 1;
      return 1;
    }
    s = e;
  }
  return 0;
}
