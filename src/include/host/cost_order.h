#ifndef CCM1Q_COST_ORDER_H
#define CCM1Q_COST_ORDER_H

#include "../compiler_records.h"

extern SdsSourceBinding *ccm1q_cost_head;

void ccm1q_cost_prepend(SdsSourceBinding *binding, SdsSourceBinding *previous);
void cost_order_unlink(SdsSourceBinding *binding);
void enqueue_owner_bindings(void);

void allocfreq(signed char already_placed);
void make_lifetimes(SdsSourceFlowBlock *first_block);

#endif
