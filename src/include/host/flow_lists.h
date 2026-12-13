#ifndef CCM1Q_FLOW_LISTS_H
#define CCM1Q_FLOW_LISTS_H

enum SdsLifeState {
    SDS_LIFE_HAS_LOCATION,
    SDS_LIFE_NO_EVENT,
    SDS_LIFE_LOCATION_END,
    SDS_LIFE_MARKED_FUNCTION_END,
    SDS_LIFE_PAST_FUNCTION_END
};

enum {
    SDS_LOCATION_KIND_SHIFT = 28,
    SDS_LOCATION_KIND_MASK = 7,
    SDS_LOCATION_VALUE_MASK = (1u << SDS_LOCATION_KIND_SHIFT) - 1,
    SDS_LOCATION_FUNCTION_END = 0x40000,
};

typedef struct SdsLifeInfo {
    enum SdsLifeState kind;
    SdsSourceLocationRecord *event;
    SdsSourceBinding *binding;
    unsigned int event_index;
    SdsSourceVariableAnalysis *variable;
} SdsLifeInfo;

typedef struct SdsLifeWindow {
    SdsLifeInfo previous;
    SdsLifeInfo current;
    SdsLifeInfo next;
} SdsLifeWindow;

SdsSourceBinding *get_life_info(SdsLifeInfo *info, SdsSourceVariableAnalysis *variable,
                                unsigned int position, SdsSourceScopeOwner *owner,
                                SdsSourceLocationRecord *start);
SdsSourceBinding *slide_life_window(SdsLifeWindow *window, SdsSourceVariableAnalysis *variable,
                                    unsigned int position, SdsSourceScopeOwner *owner);
void *set_record_event(SdsSourceLocationRecord *record, unsigned int position);
SdsSourceLocationRecord *allocate_location_symbol(void);
SdsSourceLocationRecord *add_sclife(SdsSourceVariableAnalysis *variable, int location_kind,
                                  int location_bits, unsigned int event_index, int record_label);

enum { SDS_LOOP_MEMBERS_PER_CHUNK = 24 };

enum {
    SDS_IDENTITY_HASH_MODULUS = 251,
    SDS_IDENTITY_HASH_CAPACITY = 256
};
extern SdsSourceScopeOwner *expression_identity_buckets[SDS_IDENTITY_HASH_CAPACITY];


typedef struct SdsLoopMembers {
    struct SdsLoopMembers *next;
    unsigned int count;
    SdsSourceFlowBlock *blocks[SDS_LOOP_MEMBERS_PER_CHUNK];
    unsigned char flags[SDS_LOOP_MEMBERS_PER_CHUNK];
} SdsLoopMembers;

typedef struct SdsLoopRecord {
    struct SdsLoopRecord *parent;
    struct SdsLoopRecord *next_sibling;
    struct SdsLoopRecord *first_child;
    SdsSourceFlowBlock *entry_block;
    SdsLoopMembers *members;
    int pending_count;
    unsigned char entry_flags;
} SdsLoopRecord;

typedef struct SdsLoopMembership {
    struct SdsLoopMembership *next;
} SdsLoopMembership;

/* Loop membership uses a separate chain for each flow block. */
_Static_assert(__builtin_offsetof(SdsSourceFlowBlock, loop_membership) == 0x88,
               "loop membership head in a source flow block");

/* O(1) time and space. */
static inline SdsLoopMembership *block_loop_membership_head(const SdsSourceFlowBlock *block)
{
    return block->loop_membership;
}

/* O(1) time and space. */
static inline void set_block_loop_membership_head(SdsSourceFlowBlock *block, SdsLoopMembership *head)
{
    block->loop_membership = head;
}

/* The loop code queues both flow blocks and expression records at these offsets. */
typedef struct SdsFlowListEntry {
    unsigned char prefix[0x40];
    struct SdsFlowListEntry *next;
    struct SdsFlowListEntry *previous;
} SdsFlowListEntry;

typedef struct SdsFlowList {
    SdsFlowListEntry *head;
    SdsFlowListEntry *tail;
} SdsFlowList;

_Static_assert(sizeof(SdsLifeInfo) == 20 && sizeof(SdsLifeWindow) == 60, "SDS life window");
_Static_assert(__builtin_offsetof(SdsLifeInfo, event_index) == 0x0c
               && __builtin_offsetof(SdsLifeInfo, variable) == 0x10, "SDS life event fields");
_Static_assert(sizeof(SdsLoopMembers) == 128 && __builtin_offsetof(SdsLoopMembers, flags) == 0x68, "SDS loop members");
_Static_assert(__builtin_offsetof(SdsLoopRecord, members) == 16
               && __builtin_offsetof(SdsLoopRecord, entry_flags) == 24
               && sizeof(SdsLoopRecord) == 28, "SDS loop record layout");
_Static_assert(__builtin_offsetof(SdsFlowListEntry, next) == 0x40
               && __builtin_offsetof(SdsFlowListEntry, previous) == 0x44, "SDS flow list links");

#endif
