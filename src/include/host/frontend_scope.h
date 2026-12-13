#ifndef CCM1Q_FRONTEND_SCOPE_H
#define CCM1Q_FRONTEND_SCOPE_H

typedef struct SdsScopeEntry {
    unsigned short scope_number;
    unsigned short lookup_floor;
} SdsScopeEntry;

_Static_assert(sizeof(SdsScopeEntry) == 4, "SDS scope stack stride");

struct SdsBitmapChunk;
struct SdsBasicBlock;

typedef struct SdsBlockScope {
    struct SdsBlockScope *parent;
    struct SdsBlockScope *first_child;
    struct SdsBlockScope *next_sibling;
    struct SdsBlockScope *next_child;
    struct SdsBitmapChunk *statements;
    unsigned int statement_count;
    unsigned short scope_number;
} SdsBlockScope;

_Static_assert(sizeof(SdsBlockScope) == 28 &&
               __builtin_offsetof(SdsBlockScope, scope_number) == 24,
               "block scope record layout");

#ifndef CCM1Q_DATA_SECTION
extern SdsBlockScope *function_block_scope;
extern SdsBlockScope *current_block_scope;
#endif

SdsBlockScope *allocate_block_scope(void);
SdsBlockScope *begin_function_scope(void);
SdsBlockScope *enter_block_scope(int number_it);
SdsBlockScope *outer_of_function_scope(SdsBlockScope *scope);
void copy_first_child_links(SdsBlockScope *scope);
struct SdsBasicBlock *find_scopes(struct SdsBasicBlock *first_block);

void __stdcall advance_counter(void);
void leave_block_scope(int advance);

#endif
