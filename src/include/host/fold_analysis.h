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

#endif
