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

char *allocate_action_text(int byte_count);
void add_or_note_expression(SdsExpression *tree);
SdsAction *add_statement_expression(SdsExpression *tree);
#ifndef CCM1Q_DATA_SECTION
extern SdsExpression *single_expression_record;
#endif
SdsAction *add_home_reg(unsigned int home_register, const char *home_name);
void return_memory_without_value(SdsSourceFlowBlock *block);

#endif
