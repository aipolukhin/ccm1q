#ifndef CCM1Q_FLOW_BLOCKS_H
#define CCM1Q_FLOW_BLOCKS_H

#include "../compiler_records.h"

extern SdsSourceFlowBlock *current_block;

SdsAction *bb_aen_blk(SdsSourceFlowBlock *block, SdsExpression *expression,
                      int split_effects);

#endif
