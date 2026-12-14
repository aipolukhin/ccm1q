#ifndef CCM1Q_CXX_PARSE_STATE_H
#define CCM1Q_CXX_PARSE_STATE_H

#include "frontend_scope.h"
#include "scanner_text.h"

enum {
    CXX_CLASS_SCOPE_LIMIT = 16,
    CXX_CALL_ARGUMENT_LIMIT = 64,
    CXX_OVERLOAD_CANDIDATE_LIMIT = 32,
    CXX_CONVERSION_RANK_BYTES = 68,
};

/* Records for C++ qualified lookup and token lookahead. */
typedef struct SdsClassLookupState {
    short depth;
    unsigned short reserved;
    SdsSymbol *scopes[CXX_CLASS_SCOPE_LIMIT];
} SdsClassLookupState;

typedef struct SdsFunctionNameState {
    int explicit_scope;
    int lookup_pending;
    SdsClassLookupState lookup_cache;
    int scope_qualifier;
    int operator_symbol;
    SdsTypeHeader operator_type;
    char *identifier;
} SdsFunctionNameState;

_Static_assert(sizeof(SdsFunctionNameState) == 96
               && __builtin_offsetof(SdsFunctionNameState, lookup_cache) == 8
               && __builtin_offsetof(SdsFunctionNameState, operator_type) == 84
               && __builtin_offsetof(SdsFunctionNameState, identifier) == 92, "SDS saved function name");

typedef struct SdsSavedToken {
    struct SdsSavedToken *next;
    signed char code;
    char presumed_name_known;
    unsigned short reserved;
    int position;
    char *text;
} SdsSavedToken;

typedef struct SdsTokenReplay {
    SdsSavedToken *first;
    SdsSavedToken *last;
    SdsSavedToken *current;
    SdsSavedToken *previous;
    char *text;
} SdsTokenReplay;

typedef struct SdsDeclaratorLookahead {
    SdsSymbol *symbol_tail;
    unsigned int reserved[3];
    SdsTokenReplay *replay;
    SdsTokenReplay *recorder;
    SdsSavedToken *current;
    char *identifier;
} SdsDeclaratorLookahead;

typedef struct SdsNameListBlock {
    struct SdsNameListBlock *next;
    short count;
    short reserved;
    SdsSymbol *records[];
} SdsNameListBlock;

extern SdsSymbol *initializer_symbol;
extern SdsSymbol *initializer_aggregate;
extern SdsSymbol *local_static_guard_symbol;
extern SdsNameListBlock *pending_initializer_expressions;

typedef struct SdsVirtualCastThunk {
    int kind;
    SdsSymbol *definition;
    unsigned int reserved;
    SdsSymbol *original_method;
} SdsVirtualCastThunk;

typedef struct SdsVirtualCastThunkGroup {
    SdsVirtualCastThunk entries[4];
} SdsVirtualCastThunkGroup;

_Static_assert(sizeof(SdsClassLookupState) == 68, "class lookup state size");

int cxx_copy_lookup_state(SdsClassLookupState *destination, const SdsClassLookupState *source);
SdsClassLookupState *cxx_push_class_scope(SdsClassLookupState *lookup_state, SdsSymbol *class_record);
SdsSymbol *cxx_find_in_lookup_scopes(SdsTypeHeader **path_out, int *status_out, int *access_out,
                                   SdsClassLookupState *lookup_state, char lookup_mode);
int cxx_lookup_scope_name(SdsClassLookupState *lookup_state, int *token_out, int lookup_flags);
int cxx_lookup_scope_name_with_unqualified_token(SdsClassLookupState *lookup_state, int *token_out,
                                                int lookup_flags, int *unqualified_token_out);
_Static_assert(sizeof(SdsSavedToken) == 16, "saved token size");
_Static_assert(sizeof(SdsTokenReplay) == 20, "token replay size");
_Static_assert(sizeof(SdsDeclaratorLookahead) == 32, "declarator lookahead size");
_Static_assert(sizeof(SdsNameListBlock) == 8, "SDS list record array offset");
_Static_assert(sizeof(SdsVirtualCastThunk) == 16, "virtual cast thunk size");
_Static_assert(sizeof(SdsVirtualCastThunkGroup) == 64, "virtual cast thunk group size");

#endif
