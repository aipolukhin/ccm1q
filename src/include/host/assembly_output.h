#ifndef CCM1Q_ASSEMBLY_OUTPUT_H
#define CCM1Q_ASSEMBLY_OUTPUT_H

#include "../compiler_records.h"
#include "driver_streams.h"

void select_section(int section);
void begin_frame(int needs_frame_link);
void emit_flow_blocks(SdsBasicBlock *first_block);
void save_registers(int mask);

void put_data_directive(int size_bytes);
void put_number(unsigned int number);
void put_signed_number(int number);
void put_label(const char *name);
void put_label_line(const char *name);
void put_stmt_label(unsigned int number);
void put_stmt_label_line(unsigned int number);
void put_internal_label(unsigned int number);
void put_internal_label_line(unsigned int number);
void put_export_line(const char *name);
void put_function_label(const char *name, int emit_stack_adjustment);
void emit_bit_field_fill(unsigned int count);
void emit_labelled_block(const char *name, int alignment, unsigned int size);
void emit_data_word(int section, unsigned int value, int size);

void emit_jump_to_label(int condition, unsigned int target, const char *comment);
void emit_target_options(void);
void open_assembly_output(void);
void listing_note_label(const char *name, int is_definition);
void peep_flush_pending_label(void);
void peep_flush_pending_text(void);
void rputs(const char *text, CompilerStream *stream);

void emit_internal_code_label(unsigned int label);
unsigned int emit_pending_label(unsigned int current_label, unsigned int label, int statement_label);
void emit_conditional_branch(SdsExpression *condition, unsigned int target_label, const char *comment);
void emit_folded_exit(SdsSymbol *statement, SdsExpression *condition, unsigned int target_label, char *comment);

#endif
