#ifndef CCM1Q_FLOW_LISTS_H
#define CCM1Q_FLOW_LISTS_H

typedef struct SdsLifeInfo {
    int kind;
    SdsAction **action;
    SdsSourceBinding *binding;
    unsigned int event_index;
    int **event_list;
} SdsLifeInfo;

typedef struct SdsLifeWindow {
    SdsLifeInfo previous;
    SdsLifeInfo current;
    SdsLifeInfo next;
} SdsLifeWindow;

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
    unsigned int unknown_00;
    struct SdsLoopRecord *next_sibling;
    struct SdsLoopRecord *first_child;
    SdsSourceFlowBlock *entry_block;
    SdsLoopMembers *members;
    int pending_count;
} SdsLoopRecord;

typedef struct SdsLoopMembership {
    struct SdsLoopMembership *next;
} SdsLoopMembership;

/* list_contains walks the block membership chain at +0x88. take_and_add_member removes its head. */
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
               && __builtin_offsetof(SdsLifeInfo, event_list) == 0x10, "SDS life event fields");
_Static_assert(sizeof(SdsLoopMembers) == 128 && __builtin_offsetof(SdsLoopMembers, flags) == 0x68, "SDS loop members");
_Static_assert(__builtin_offsetof(SdsLoopRecord, members) == 0x10, "SDS loop member list");
_Static_assert(__builtin_offsetof(SdsFlowListEntry, next) == 0x40
               && __builtin_offsetof(SdsFlowListEntry, previous) == 0x44, "SDS flow list links");

#endif
