#ifndef CCM1Q_FLOW_LABELS_H
#define CCM1Q_FLOW_LABELS_H

#include "../compiler_records.h"

void move_labels(SdsSourceFlowBlock *destination, SdsSourceFlowBlock *source,
                 SdsAction *from_action, int drop_user_labels);

#endif
