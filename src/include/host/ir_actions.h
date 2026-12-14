#ifndef CCM1Q_IR_ACTIONS_H
#define CCM1Q_IR_ACTIONS_H

#include "../compiler_records.h"

typedef struct SdsActionContext {
    int listing_line;
    SdsBasicBlock *block;
    SdsAction *tail;
} SdsActionContext;

SdsAction *bb_iexp(SdsSourceFlowBlock *block, SdsExpression *expression);
SdsAction *bb_iexp_an(SdsSourceFlowBlock *block, SdsAction *anchor, SdsExpression *expression);
SdsSourceStatement *new_item(SdsSourceFlowBlock *block, SdsAction *action);

int insert_action_at_head(SdsBasicBlock *block, SdsAction *action, unsigned short flags);
int insert_action_before(SdsBasicBlock *block, SdsAction *before, SdsAction *action,
                         unsigned short flags);
int insert_action_before_tail(SdsBasicBlock *block, SdsAction *action, unsigned short flags);
int save_action_context(SdsBasicBlock *block, SdsActionContext *context);
int restore_action_context(SdsBasicBlock *block, const SdsActionContext *context);

#endif
