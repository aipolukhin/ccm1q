#ifndef CCM1Q_LIVENESS_ACTIONS_H
#define CCM1Q_LIVENESS_ACTIONS_H

#include "../compiler_records.h"

void lv_repair_action(SdsSourceStatement *statement);
void refresh_moved_objects(SdsSourceFlowBlock *block, SdsSourceStatement *previous,
                           SdsSourceStatement *moved);

#endif
