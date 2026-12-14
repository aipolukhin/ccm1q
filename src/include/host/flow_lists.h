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
    SDS_LOCATION_NO_HOME = 0,
    SDS_LOCATION_KIND_SHIFT = 28,
    SDS_LOCATION_KIND_MASK = 7,
    SDS_LOCATION_VALUE_MASK = (1u << SDS_LOCATION_KIND_SHIFT) - 1,
    SDS_LOCATION_VALUE_SIGN = 1u << (SDS_LOCATION_KIND_SHIFT - 1),
    SDS_LOCATION_FUNCTION_END = 0x40000,
};

static inline unsigned int sds_location_kind(unsigned int location)
{
    return (location >> SDS_LOCATION_KIND_SHIFT) & SDS_LOCATION_KIND_MASK;
}

static inline unsigned int sds_location_value(unsigned int location)
{
    unsigned int value = location & SDS_LOCATION_VALUE_MASK;
    return (value ^ SDS_LOCATION_VALUE_SIGN) - SDS_LOCATION_VALUE_SIGN;
}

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
void set_record_event(SdsSourceLocationRecord *record, unsigned int position);
SdsSourceLocationRecord *allocate_location_symbol(void);
SdsSourceLocationRecord *add_sclife(SdsSourceVariableAnalysis *variable, int location_kind,
                                  int location_bits, unsigned int event_index, int record_label);

SdsSourceBinding *binding_or_lookup(const SdsSourceFlowBlock *block, SdsSourceScopeOwner *owner,
                                    SdsSourceBinding *existing);
SdsSourceBinding *successor_binding(const SdsSourceFlowBlock *block, const SdsSourceStatement *statement,
                                    SdsSourceScopeOwner *owner);
SdsSourceBinding *common_binding_of_sources(const SdsSourceFlowBlock *block,
                                            const SdsSourceStatement *preceding,
                                            SdsSourceScopeOwner *owner);
int home_unused_by_sources(const SdsSourceFlowBlock *block, const SdsEventHandleRecord *use,
                           SdsSourceScopeOwner *owner, int home_kind, int home_location);
int alloc_reg_scope(SdsSourceVariableAnalysis *variable);
SdsSourceScopeOwner *find_source_object_owner(SdsSourceVariableAnalysis *variable);

enum {
    SDS_LOOP_MEMBERS_PER_CHUNK = 24,
    SDS_LOOP_EDGE_TO_SELF = 1,
    SDS_LOOP_BACK_EDGE_MEMBER = 1,
    SDS_LOOP_MEMBER_HAS_EXIT = 2
};

enum {
    SDS_IDENTITY_HASH_MODULUS = 251,
    SDS_IDENTITY_HASH_CAPACITY = 256
};
extern SdsSourceScopeOwner *expression_identity_buckets[SDS_IDENTITY_HASH_CAPACITY];
SdsSourceScopeOwner *allocate_expression_owner(void);
unsigned int assign_owner_ordinal(SdsSourceScopeOwner *owner);
unsigned int assign_owner_membership(SdsSourceScopeOwner *owner);
SdsSourceScopeOwner *expression_owner_bucket(unsigned int identity);
void link_expression_owner(SdsSourceScopeOwner *owner, unsigned int identity);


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
    int depth;
    unsigned char entry_flags;
} SdsLoopRecord;

_Static_assert(__builtin_offsetof(SdsSourceFlowBlock, innermost_loop) == 0x88,
               "innermost loop in a source flow block");

#ifndef CCM1Q_DATA_SECTION
extern SdsLoopRecord *loop_roots;
extern SdsLoopRecord *last_natural_loop;
extern SdsSourceFlowBlock *loop_member_worklist;
#endif

void find_loops(SdsSourceFlowBlock *first);
void add_natural_loop(SdsSourceFlowBlock *header, SdsSourceFlowBlock *back_edge);
int list_contains(const SdsLoopRecord *loop, const SdsSourceFlowBlock *block);
void add_member_marked(SdsLoopRecord *loop, SdsSourceFlowBlock *block, unsigned char flags);
void add_member(SdsLoopRecord *loop, SdsSourceFlowBlock *block, unsigned char flags);
void dump_natural_loop_tree(FILE *stream, const SdsLoopRecord *first_loop);

enum SdsInvariantState {
    SDS_INVARIANT_UNCLASSIFIED,
    SDS_INVARIANT_WAITING,
    SDS_INVARIANT_CANDIDATE,
    SDS_INVARIANT_FIXED,
    SDS_INVARIANT_SOLE_DEFINITION,
    SDS_INVARIANT_QUEUED
};

typedef struct SdsInvariantWorkItem {
    SdsSourceStatement statement;
    struct SdsInvariantWorkItem *next;
    struct SdsInvariantWorkItem *previous;
    unsigned char state;
    unsigned char reserved[3];
} SdsInvariantWorkItem;

_Static_assert(__builtin_offsetof(SdsInvariantWorkItem, next) == 64 &&
               __builtin_offsetof(SdsInvariantWorkItem, state) == 72 &&
               sizeof(SdsInvariantWorkItem) == 76, "loop invariant work item layout");


SdsAction *add_lifetime_label(SdsSourceLocationRecord *location, int home_kind, int home_value,
                              SdsSourceVariableAnalysis *binding);
SdsSourceStatement *allocate_item(void);

void mark_items_one(SdsSourceFlowBlock *block);
void requeue_def_class_one(SdsSourceFlowBlock *block);
int queue_by_def_class(SdsInvariantWorkItem *item);
void loop_invariants(SdsLoopRecord *loop);
void invariants_over_loops(SdsLoopRecord *loop);
void rd_repair_block(SdsSourceFlowBlock *block);
void move_invariant(SdsSourceFlowBlock *preheader, SdsSourceStatement *invariant_item);
void move_invar_temp(SdsSourceFlowBlock *preheader, SdsSourceStatement *invariant_item);

typedef struct SdsInvariantQueue {
    SdsInvariantWorkItem *head;
    SdsInvariantWorkItem *tail;
} SdsInvariantQueue;

_Static_assert(sizeof(SdsInvariantQueue) == 8, "loop invariant queue layout");

void append_invariant_work(SdsInvariantQueue *queue, SdsInvariantWorkItem *item);
void unlink_invariant_work(SdsInvariantQueue *queue, SdsInvariantWorkItem *item);

_Static_assert(sizeof(SdsLifeInfo) == 20 && sizeof(SdsLifeWindow) == 60, "SDS life window");
_Static_assert(__builtin_offsetof(SdsLifeInfo, event_index) == 0x0c
               && __builtin_offsetof(SdsLifeInfo, variable) == 0x10, "SDS life event fields");
_Static_assert(sizeof(SdsLoopMembers) == 128 && __builtin_offsetof(SdsLoopMembers, flags) == 0x68, "SDS loop members");
_Static_assert(__builtin_offsetof(SdsLoopRecord, members) == 16
               && __builtin_offsetof(SdsLoopRecord, entry_flags) == 24
               && sizeof(SdsLoopRecord) == 28, "SDS loop record layout");

int fold_expressions_all(void *first_block, int fold_mode, unsigned int *changed);

typedef int (*SdsFlowBlockFilter)(const SdsSourceFlowBlock *block);
extern SdsFlowBlockFilter liveness_block_filter;
extern SdsFlowBlockFilter reaching_definitions_block_filter;
int block_in_liveness_sweep(const SdsSourceFlowBlock *block);
int block_in_reaching_definitions_sweep(const SdsSourceFlowBlock *block);

enum SdsInvariantState classify_reaching_definitions(const SdsSourceStatement *statement,
                                                       const SdsSourceScopeOwner *owner);
enum SdsInvariantState classify_invariant_statement(const SdsSourceStatement *statement,
                                                      const SdsSourceUseRecord *uses);
int bit_exclusive(const SdsSourceScopeOwner *owner, unsigned int bit,
                  const SdsSourceFlowBlock *target);
void copy_definition_ranges(SdsSourceFlowBlock *first_block);
void remove_location_record(SdsSourceVariableAnalysis *variable, SdsSourceLocationRecord *record);

void dump_invariant_frequencies(const SdsSourceFlowBlock *block);
void dump_variant_frequencies(const SdsSourceFlowBlock *block);
void dump_live_variables_actions(const SdsSourceFlowBlock *block);
void dump_live_variables_sweep(const SdsSourceFlowBlock *block, int sweep);
void dump_reaching_definitions_actions(const SdsSourceFlowBlock *block);
void dump_reaching_definitions_sweep(const SdsSourceFlowBlock *block, int sweep);
void lv_propagate(SdsSourceFlowBlock *first_block);
void lv_solve_loop(SdsLoopRecord *loop, SdsSourceFlowBlock *header);
void rd_propagate(SdsSourceFlowBlock *first_block);
void rd_solve_loop(SdsLoopRecord *loop, SdsSourceFlowBlock *header);

int successor_has_bit(const SdsSourceFlowBlock *block, unsigned int membership_index);
int live_at_exit(const SdsSourceStatement *statement);
int is_mem_exit(const SdsSourceFlowBlock *block);
void set_location_encoding(SdsSourceLocationRecord *record, char kind, int value);
void assign_indexed_action_indexes(SdsSourceFlowBlock *first);
unsigned int action_event_index(SdsSourceStatement *statement);
void records_forward(SdsSourceFlowBlock *block);
void lv_local_sets(SdsSourceFlowBlock *first_block);
void rd_local_sets(SdsSourceFlowBlock *first_block);
void statement_record_masks(SdsSourceStatement *statement, SdsBitmapChunk *accumulated,
                            SdsBitmapChunk *block_mask);

#endif
