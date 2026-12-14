#ifndef CCM1Q_CXX_PARSE_STATE_H
#define CCM1Q_CXX_PARSE_STATE_H

#include "../compiler_records.h"
#include "frontend_scope.h"
#include "scanner_text.h"

#ifndef CCM1Q_DATA_SECTION
extern SdsExpression *cxx_call_object;
extern SdsSymbol *cxx_call_base_path;
#endif

enum {
    CXX_CLASS_SCOPE_LIMIT = 16,
    CXX_VISITED_BASE_LIMIT = 64,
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

#ifndef CCM1Q_DATA_SECTION
extern SdsSymbol *cxx_access_symbol;
#endif

void save_function_name(SdsFunctionNameState *saved);
void restore_function_name(const SdsFunctionNameState *saved);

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
struct CxxLookupPath;
int cxx_find_member_in_base_graph(SdsSymbol *scope_class, int is_virtual_edge,
                                 SdsSymbol **member_out, SdsSymbol **path_out, int *access_out,
                                 char lookup_mode, const struct CxxLookupPath *parent_path,
                                 SdsSymbol **virtual_owner_out);
int cxx_lookup_unqualified_member(SdsSymbol *scope_class, SdsSymbol **member_out,
                                  SdsSymbol **path_out, int *access_out, char lookup_mode, int next_token_code);
int cxx_find_member_in_class(SdsSymbol *class_record, SdsSymbol **member_out,
                             SdsSymbol **path_out, int *access_out, char lookup_mode);
char cxx_report_ambiguous_lookup(const SdsSymbol *lookup_class, const SdsSymbol *base_class);
int cxx_class_base_relationship(const SdsSymbol *target_class, SdsSymbol *base_scan);
char cxx_check_member_access(SdsSymbol *member_record, int qualified_lookup, SdsSymbol *declaring_class,
                             SdsSymbol *base_path, int inherited_access, SdsTypeHeader *receiver_type,
                             int check_static_context);
SdsSymbol *cxx_find_member(int member_token, SdsTypeHeader *object_type, SdsSymbol **path_out, int *access_out);
SdsSymbol *cxx_lookup_name(int initial_token, int force_unqualified, SdsClassLookupState *lookup_scope,
                           SdsSymbol **path_out, int *access_out);

extern SdsSymbol *cxx_operator_new_base_path;
extern SdsSymbol *cxx_access_class;
extern SdsSymbol *cxx_deferred_base_path;
extern SdsSymbol *cxx_conflicting_base_path;
extern SdsSymbol *tag_definition_predecessor;
void replace_descriptor(SdsSymbol *symbols, SdsSymbol *replacement, const SdsSymbol *previous);

SdsSymbol *cxx_find_in_lookup_scopes(SdsSymbol **path_out, int *status_out, int *access_out,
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

void cxx_append_identifier_component(const char *component);
void cxx_prefix_scope_to_identifier(const SdsClassLookupState *scope);
typedef int (*SdsConversionRanker)(SdsSymbol *candidate);

int cxx_visit_base_once(SdsSymbol *base, SdsSymbol **visited, int *count);
SdsSymbol *find_conversion_operator(SdsSymbol *class_record, SdsConversionRanker rank,
                                    int *ambiguous_out, SdsSymbol **visited, int *visited_count);
int convert_by_conversion_operator(SdsSymbol *class_record, SdsConversionRanker rank,
                                   SdsExpression **node, unsigned char *reference_flag);

int cxx_type_has_outermost_scope(SdsSymbol *descriptor, const SdsClassLookupState *scope);
void cxx_parse_default_argument(SdsSymbol *formal_parameter, int argument_position);

int symbol_list_contains(const SdsSymbol *symbol, SdsNameListBlock *const *head);
void cxx_bind_member_function(SdsTypeHeader *source, SdsTypeHeader *target, SdsSymbol *owner);

void *get_compiler_list_entry(const SdsNameListBlock *list, int index, int count, int forward);

#endif
