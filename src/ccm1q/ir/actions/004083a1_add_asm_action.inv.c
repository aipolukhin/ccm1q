/* Inverse of add_asm_action (004083a1), from its code: the inline asm flag DAT_004be87c set;
   a new action (alloc_action) of kind 4 with the two words given at +0x18 and +0x1c, its
   item (new_item of the block given and it) at +0x0c, put before the block's tail with
   flags 56 (insert_action_before_tail); the value it.  So the block is the item's, the
   words the action's (inv_add_asm_action: 1 and them in out[3] when the value is such an
   action linked so and the flag set, 0 not; alloc_action's other words +0x10 0, the item
   taking +0x0c). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char has_inline_asm_action __asm__("DAT_004be87c");
int inv_add_asm_action(const unsigned int *value, unsigned int *out)
{
  const void *item_block, *item_action;
  const unsigned int *previous;
  unsigned int position;
  if ( has_inline_asm_action != 1 || !value || value[4] || ((const unsigned char *)value)[21] != 4
       || inv_new_item((const unsigned int *)value[3], &item_block, &item_action, &position) != 1 || item_action != value
       || !inv_insert_action_before_tail((const unsigned int *)item_block, value, 56, &previous) )
    return 0;
  out[0] = (unsigned int)item_block, out[1] = value[6], out[2] = value[7];
  return 1;
}

/* (the operand list names the status register, its condition code half or the user stack pointer: SR, CCR, USP as an
   operand of its own.  O(the operands)) */
static int special_register_operand(const char *operands)
{
  const char *comma = strrchr(operands, ',');
  static const char *names[] = {"SR", "CCR", "USP", 0};
  int k;
  for ( k = 0; names[k]; ++k )
    if ( (comma && (!strcmp(comma + 1, names[k]) || (!strncmp(operands, names[k], strlen(names[k])) && operands[strlen(names[k])] == ',')))
         || !strcmp(operands, names[k]) )
      return 1;
  return 0;
}

/* The generating direction (the decompiler, Phase 12 task 12): inline assembly at the lines.  add_asm_action makes an
   action (kind 4) of an asm statement's text record, which genblk 004479d4 prints as it is: a line no C construct
   prints is the source's own assembly.  A jump to a symbol (JMP _name: no C jumps out of a function to a label; the
   user's approval of 2026-10-21) is read so, as the statement C1 itself writes, asm(" JMP _name"); and a line naming
   the status register (SR, CCR, USP: no inst rule's template names one, analysis/phase12/inst-table/rules.txt, so no
   C construct prints it; `MOVE.W #0x2700,SR`, switch add_asm_special_register; the user 2026-11-06: "все можно делать
   ... запрет на костыли, эвристику и подгонку"); a call or jump to an assembler label (JSR ZERO_RAM: SDS debug records's
   symbol without the "_" every C external's linker name has; switch add_asm_label_call); a branch to a C external
   (BRA _name, the adapter's target outside the function: switch add_asm_branch_out); a mnemonic alone but endfrm's
   (RESET: switch add_asm_bare_mnemonic); an interrupt function's line writing a register the prologue does not save
   (inv_add_asm_action_saves the saves: switch add_asm_interrupt_unsaved).  1 with the statement's
   text, else 0.  O(the line) */
unsigned int inv_add_asm_action_saves = ~0u;   /* (the function's prologue saves when known: the core's CONTEXT row as
                                                  given, save_registers' mask in a live test; ~0 none known) */
extern int current_function_symbol_aa __asm__("DAT_004bd6a8");
extern unsigned int interrupt_saved_registers_aa __asm__("DAT_004bc788");
extern unsigned int scratch_registers_aa __asm__("DAT_004bc780");
int inv_add_asm_action_generate(const char *line, char *text, int size)
{
  char name[INV_LINE], op[16], operands[INV_LINE];
  unsigned int length, read, written, read_parts, written_parts;
  int load, call;
  if ( sscanf(line, "\t%15[A-Z.]\t%255[^\n]", op, operands) == 2 && special_register_operand(operands)
       && !inv_rules_off("add_asm_special_register") )
    return snprintf(text, (unsigned int)size, "asm(\" %s %s\")", op, operands) < size;
  if ( sscanf(line, "\t%15[A-Z]", op) == 1 && line[1 + strlen(op)] == '\n' && strcmp(op, "RTS") && strcmp(op, "RTE")
       && !inv_rules_off("add_asm_bare_mnemonic") )
    return snprintf(text, (unsigned int)size, "asm(\" %s\")", op) < size;   /* (a mnemonic alone, `RESET`: the code generator
                                     prints one only in endfrm 0041f9d5, RTE and RTS (83, 126); every template line has
                                     operands (analysis/phase12/inst-table/rules.txt), so genasm 00405f4c's text;
                                     the recorded example, the recorded example; the original compiler trace
                                     analysis/phase12/traces/trap-int-v1.txt) */
  if ( current_function_symbol_aa && (*(const unsigned int *)(current_function_symbol_aa + 8) & 0x20000000u)
       && sscanf(line, "\t%15[A-Z.]\t%255[^\n]", op, operands) == 2
       && inv_split_calls_line_registers(line, &read, &written, &read_parts, &written_parts, &load, &call) >= 0 && !call
       && (written & 0x7fffu & ~inv_add_asm_action_saves & (interrupt_saved_registers_aa | ~scratch_registers_aa))
       && !inv_rules_off("add_asm_interrupt_unsaved") )
    return snprintf(text, (unsigned int)size, "asm(\" %s %s\")", op, operands) < size;   /* (an interrupt function's line
                                     writing a register its prologue does not save: dofunc 00445424 marks an interrupt
                                     function (774) and saves every scratch register its code uses (913-917:
                                     scratch_registers_used into registers_taken, but the scratch ones outside
                                     interrupt_saved_registers: A0's interrupt functions save D0/D1/A0/A1), so no C
                                     wrote it, the asm statement's text (genasm's: `LEA _trap,A0 / MOVE.L (A6),(A0)+`,
                                     the recorded example with no save); inv_add_asm_action_saves the prologue's saves
                                     (the core's CONTEXT as given: its registers_taken drops the scratch registers,
                                     the recorded example saving D0) */
  if ( !strncmp(line, "\tJMP\t0x", 7) && strspn(line + 7, "0123456789ABCDEF") && line[7 + strspn(line + 7, "0123456789ABCDEF")] == '\n'
       && !inv_rules_off("add_asm_absolute_jump") )
    return snprintf(text, (unsigned int)size, "asm(\" JMP %.*s\")", (int)strcspn(line + 5, "\n"), line + 5) < size;   /* (a jump to an
                                     absolute address, the recorded example's JMP 0x277000: a call through the address is JSR) */
  if ( sscanf(line, "\t%15[A-Z]\t%255[A-Za-z0-9_]", op, name) == 2 && (!strcmp(op, "JSR") || !strcmp(op, "JMP"))
       && name[0] != '_' && !strchr("0123456789", name[0]) && strchr("\n", line[2 + strlen(op) + strlen(name)])
       && !inv_rules_off("add_asm_label_call") )
    return snprintf(text, (unsigned int)size, "asm(\" %s %s\")", op, name) < size;   /* (a call or jump to an assembler
                                     label: a C external's linker name is "_" and its name (genasm 00405f4c,
                                     DAT_004a16bc), so a name without it no C names, the recorded example's JSR ZERO_RAM;
                                     its war_on saved in D7 as the asm statement's has_inline_asm allocates every local,
                                     traced: the original compiler trace analysis/phase12/traces/
                                     asm-label-call-v1.txt) */
  if ( sscanf(line, "\t%15[A-Z]\t_%255[A-Za-z0-9_]", op, name) != 2
       || (strcmp(op, "JMP") && (strcmp(op, "BRA") || strchr("0123456789", name[0]) || inv_rules_off("add_asm_branch_out"))) )
    return 0;   /* (a branch to a C external, BRA _Task_Mngr: the adapter names a branch target outside the function by its
                   symbol, so the source's own asm statement jumped there, the recorded example's last line, no goto leaves a function;
                   the code generator's own labels "_<number>" are no C name; the original compiler trace
                   analysis/phase12/traces/asm-branch-out-v1.txt) */
  length = strspn(line + 6, "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789_");
  if ( line[6 + length] && line[6 + length] != '\n' )
    return 0;   /* (another operand form: no symbol alone) */
  return snprintf(text, (unsigned int)size, "asm(\" %s _%s\")", op, name) < size;
}
