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

void push_numbered_scope(void);
void push_scope_same(short number);
void reset_scope_stack(void);

SdsBlockScope *allocate_block_scope(void);
SdsBlockScope *begin_function_scope(void);
SdsBlockScope *enter_block_scope(int number_it);
SdsBlockScope *outer_of_function_scope(SdsBlockScope *scope);
void copy_first_child_links(SdsBlockScope *scope);
struct SdsBasicBlock *find_scopes(struct SdsBasicBlock *first_block);

typedef struct SdsFunctionModeFrame {
    struct SdsFunctionModeFrame *previous;
    unsigned int mode;
} SdsFunctionModeFrame;

enum SdsFunctionMode {
    SDS_FUNCTION_MODE_INVALID = -1,
    SDS_FUNCTION_MODE_DEFAULT = 0,
    SDS_FUNCTION_MODE_ARGUMENT_BYTES = 2
};

#ifndef CCM1Q_DATA_SECTION
extern SdsFunctionModeFrame *mode_stack_top;
#endif

SdsFunctionModeFrame **allocate_mode_stack_cell(SdsFunctionModeFrame **allocation);
int stack_top_mode(void);
int function_mode_code(const unsigned char *name);
int push_stack_mode(const unsigned char *name);
int pop_stack_mode(void);

void __stdcall advance_counter(void);
void leave_block_scope(int advance);

#endif
