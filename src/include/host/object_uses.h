#ifndef CCM1Q_OBJECT_USES_H
#define CCM1Q_OBJECT_USES_H

#include "../compiler_records.h"
#include "inline_assembly.h"

enum SdsOperandAccessCost {
    SDS_ACCESS_COST_COMPUTED = 16,
    SDS_ACCESS_COST_PARENT = 18,
    SDS_ACCESS_COST_ARRAY_ADDRESS = 19,
};

extern const SdsCostPair operand_cost_by_class[21];

SdsSourceScopeOwner *object_owner(SdsExpression *node);
SdsSourceScopeOwner *get_expression_owner(SdsExpression *expression, signed char flags, void *source_record);
SdsSourceScopeOwner *variable_owner(signed char flags, SdsSymbol *symbol);

int find_obj_an(SdsSourceFlowBlock *block, SdsAction *action);
void find_block_objects(SdsSourceFlowBlock *block);
void note_asm_operands(SdsSourceStatement *statement, const SdsAsmTextRecord *pieces);
void note_variable_use(SdsSourceStatement *statement, SdsSymbol *symbol);
int is_variable_address(const SdsExpression *tree, SdsSymbol **symbol_out);
void set_expression_use(SdsExpression *expression, SdsSourceUseRecord *source_use);
void set_owner_access(SdsSourceScopeOwner *owner, signed char access_kind, const SdsCostPair *cost,
                      SdsExpression *expression, const SdsCostPair *inner_cost);

#ifndef CCM1Q_DATA_SECTION
extern SdsSourceStatement *current_use_context;
extern SdsSourceRewriteUse *rewrite_use_free_list;
#endif
void clear_use_list(SdsSourceStatement *statement);
int refind_item_objects(SdsSourceStatement *statement, SdsExpression *expression);
SdsSourceRewriteUse *new_rewrite_use(void);
void free_rewrite_use(SdsSourceRewriteUse *use);
void free_objdef(const SdsSourceScopeOwner *owner, unsigned int definition_index);

#endif
