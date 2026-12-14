#ifndef CCM1Q_REGISTER_REUSE_H
#define CCM1Q_REGISTER_REUSE_H

#include "../compiler_records.h"

enum SdsReuseLookupMode {
    SDS_REUSE_USE_REGISTER,
    SDS_REUSE_CHECK_REGISTER,
    SDS_REUSE_FIND_FREE_REGISTER,
};

int reads_volatile(SdsExpression *tree);
int find_reused_register(SdsExpression *tree, int skip_search, enum SdsReuseLookupMode mode,
                         int context_opcode, int operand_in_place);
int reuse_register_matches(SdsExpression *tree, int wanted_register);
void track_register_expression(int tracked_register, SdsExpression *tree);
void ccm_bind_special_temporary(int special_register, SdsExpression *tree);
void copy_register_reuse_entries(int destination_register, int source_register);
void trkadd(int tracked_register, SdsExpression *tree);
void trkreg(int tracked_register, SdsExpression *tree, int copy, char memory_class, unsigned int dependency_mask);

SdsReuseSnapshot *allocate_reuse_snapshot(void);
void close_call_spills(SdsExpression *tree);
void claim_reused_registers_in_tree(SdsExpression *tree, int skip_search, int parent_opcode,
                                    int operand_in_place);

void reuse_entries_clear(int reset_pool);
void reuse_register_value(SdsExpression *node);
void invalidate_reuse_of(const SdsExpression *expression);
void invalidate_flagged_expressions(unsigned short node_flags);
void spill_temporary_register(SdsInstructionRule *rule);
void invalidate_reuse_through(const SdsExpression *expression);

#endif
