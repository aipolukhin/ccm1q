#ifndef CCM1Q_FLOW_LABELS_H
#define CCM1Q_FLOW_LABELS_H

#include "../compiler_records.h"

SdsSymbol *new_label_symbol(int symbol_class);
SdsSymbol *place_new_label(int symbol_class);
SdsAction *add_label_action(SdsSourceFlowBlock *block, SdsSymbol *symbol);
SdsAction *add_label_action_at_head(SdsSourceFlowBlock *block, SdsSymbol *symbol);

void move_labels(SdsSourceFlowBlock *destination, SdsSourceFlowBlock *source,
                 SdsAction *from_action, int drop_user_labels);

#endif
