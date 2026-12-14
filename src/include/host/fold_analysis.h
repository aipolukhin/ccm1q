#ifndef CCM1Q_FOLD_ANALYSIS_H
#define CCM1Q_FOLD_ANALYSIS_H

#include "../compiler_records.h"

enum SdsFoldUseKind {
    SDS_FOLD_USE_REJECTED = 0,
    SDS_FOLD_ONE_USE = 1,
    SDS_FOLD_BRANCH_USE = 4
};

enum SdsFoldUseKind find_fold_use(SdsSourceStatement *definition_item,
                                 SdsSourceUseRecord *definition_use,
                                 SdsSourceRewriteUse **use_out, int live_test);
int is_fold_inter(SdsSourceFlowBlock *fold_block, SdsSourceStatement *definition_item,
                  SdsExpression *assignment, SdsExpression **fold_target);

int can_fold_complex(SdsSourceFlowBlock *block, SdsSourceStatement *definition,
                     SdsExpression *assignment, SdsExpression **operand_out);
int fold_constants(SdsSourceStatement *definition, const SdsSourceUseRecord *definition_use,
                   const SdsExpression *assignment, unsigned int *changed);
int fold_exp(SdsSourceStatement *definition, const SdsSourceUseRecord *use);
int fold_last(SdsSourceFlowBlock *block, SdsSourceStatement *definition,
              const SdsSourceUseRecord *use);
int fold_intermediate(SdsSourceFlowBlock *block, SdsSourceStatement *definition,
                      SdsExpression *assignment, SdsExpression *destination,
                      unsigned int *changed);
int fold_complex(SdsSourceFlowBlock *block, SdsSourceStatement *definition,
                 SdsExpression *assignment, SdsExpression *destination,
                 unsigned int *changed);
SdsSourceUseRecord *sole_definition_reference(SdsSourceStatement *definition);
const SdsSourceUseRecord *first_live_use(const SdsSourceStatement *definition);
void mark_label_flag2(SdsSourceFlowBlock *block, const SdsSourceStatement *definition);

int has_temporary_binding_between(const SdsSourceStatement *first,
                                  const SdsSourceStatement *last);
int statements_alias(const SdsSourceStatement *first, const SdsSourceStatement *second);
int foldable_constant_definition(const SdsSourceStatement *statement,
                                 const SdsSourceUseRecord *definition);
int is_foldable_leaf(const SdsExpression *node);

int is_flagged_variable_indirection(const SdsExpression *node);
int assigns_memory_result(const SdsExpression *assignment);

#endif
