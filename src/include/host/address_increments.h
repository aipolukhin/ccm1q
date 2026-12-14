#ifndef CCM1Q_ADDRESS_INCREMENTS_H
#define CCM1Q_ADDRESS_INCREMENTS_H

typedef struct SdsPendingAddressIncrement {
  SdsSourceFlowBlock *block;
  SdsSourceStatement *increment_item;
  SdsSourceScopeOwner *owner;
  SdsSourceStatement *use_item;
  SdsSourceUseRecord *use;
  SdsExpression *indirection;
  struct SdsPendingAddressIncrement *next;
  int step;
  unsigned char flags;
} SdsPendingAddressIncrement;

enum {
  SDS_INCREMENT_BACKWARD = 1,
  SDS_INCREMENT_MATCHED = 2,
  SDS_INCREMENT_EXPANDED = 4,
};

int absorb_increment(SdsSourceFlowBlock *block, SdsSourceStatement *item, SdsSourceScopeOwner *owner,
                     int step, int backward, SdsExpression *step_tree);
int scrub_expressions(SdsSourceFlowBlock *first_block);

_Static_assert(sizeof(SdsPendingAddressIncrement) == 36 &&
               __builtin_offsetof(SdsPendingAddressIncrement, use_item) == 12 &&
               __builtin_offsetof(SdsPendingAddressIncrement, indirection) == 20 &&
               __builtin_offsetof(SdsPendingAddressIncrement, next) == 24 &&
               __builtin_offsetof(SdsPendingAddressIncrement, flags) == 32,
               "SDS pending address increment layout");

#endif
