#ifndef CCM1Q_CXX_PARSE_STATE_H
#define CCM1Q_CXX_PARSE_STATE_H

enum {
    CXX_CALL_ARGUMENT_LIMIT = 64,
    CXX_OVERLOAD_CANDIDATE_LIMIT = 32,
    CXX_CONVERSION_RANK_BYTES = 68,
};

/* Original x86 layouts used by the C++ name lookup and token lookahead code. */
typedef struct SdsClassLookupState {
    short depth;
    unsigned short reserved;
    SdsNominalRecordCandidate *scopes[16];
} SdsClassLookupState;

typedef struct SdsScopeEntry {
    unsigned short scope_number;
    unsigned short lookup_floor;
} SdsScopeEntry;

typedef struct SdsFunctionNameState {
    int explicit_scope;
    int lookup_pending;
    SdsClassLookupState lookup_cache;
    int scope_qualifier;
    int operator_symbol;
    SdsTypeHeaderCandidate operator_type;
    char *identifier;
} SdsFunctionNameState;

_Static_assert(sizeof(SdsScopeEntry) == 4, "SDS scope stack stride");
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
    SdsNominalRecordCandidate *symbol_tail;
    unsigned int reserved[3];
    SdsTokenReplay *replay;
    SdsTokenReplay *recorder;
    SdsSavedToken *current;
    char *identifier;
} SdsDeclaratorLookahead;

typedef struct SdsTokenTextFragment {
    const struct SdsTokenTextFragment *next;
    char text[];
} SdsTokenTextFragment;

typedef struct SdsScannedTokenText {
    unsigned short code;
    unsigned short text_length;
    int position;
    unsigned short starts_line;
    unsigned short unknown_0a;
    const SdsTokenTextFragment *suffix;
    char text[];
} SdsScannedTokenText;

typedef struct SdsNameListBlock {
    struct SdsNameListBlock *next;
    short count;
    short reserved;
    SdsNominalRecordCandidate *records[];
} SdsNameListBlock;

typedef struct SdsVirtualCastThunk {
    int kind;
    SdsNominalRecordCandidate *definition;
    unsigned int reserved;
    SdsNominalRecordCandidate *original_method;
} SdsVirtualCastThunk;

typedef struct SdsVirtualCastThunkGroup {
    SdsVirtualCastThunk entries[4];
} SdsVirtualCastThunkGroup;

_Static_assert(sizeof(SdsClassLookupState) == 68, "class lookup state size");
_Static_assert(sizeof(SdsSavedToken) == 16, "saved token size");
_Static_assert(sizeof(SdsTokenReplay) == 20, "token replay size");
_Static_assert(sizeof(SdsDeclaratorLookahead) == 32, "declarator lookahead size");
_Static_assert(__builtin_offsetof(SdsScannedTokenText, text_length) == 2, "SDS token text length");
_Static_assert(__builtin_offsetof(SdsScannedTokenText, starts_line) == 8, "SDS token line flag");
_Static_assert(__builtin_offsetof(SdsScannedTokenText, suffix) == 12, "SDS token text continuation");
_Static_assert(sizeof(SdsScannedTokenText) == 16, "SDS token inline text offset");
_Static_assert(sizeof(SdsNameListBlock) == 8, "SDS list record array offset");
_Static_assert(sizeof(SdsVirtualCastThunk) == 16, "virtual cast thunk size");
_Static_assert(sizeof(SdsVirtualCastThunkGroup) == 64, "virtual cast thunk group size");

#endif
