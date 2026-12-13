/* Look up the current identifier in its hash bucket and lexical scope. */
#include "compiler_abi.h"
#include "frontend_scope.h"
#include "symbol_lookup.h"
#include "cxx_parse_state.h"
#include "symbol_kinds.h"

extern char identifier_text;
extern ccm1q_symbol_view *identifier_buckets[256];
int identifier_hash(const char *identifier);
extern SdsScopeEntry *scope_stack_top;
int lib_strncmp(const char *Str1, const char *Str2, size_t MaxCount);
extern unsigned short symbol_length_limit;
int ccm_find_internal_symbol(char lookup_flags)
{
    if (!identifier_text)
        return 0;

    for (ccm1q_symbol_view *record = identifier_buckets[identifier_hash(&identifier_text)];
         record; record = record->hash_next)
    {
        unsigned short scope = record->scope_id;
        if ((scope_stack_top->lookup_floor > scope && (lookup_flags & SDS_LOOKUP_AT_OR_ABOVE_FLOOR))
            || ((lookup_flags & SDS_LOOKUP_STOP_AT_FILE_SCOPE) && !scope))
            return 0;

        if (lookup_flags & SDS_LOOKUP_FILE_SCOPE_ONLY)
        {
            if (scope)
                continue;
        }
        else
        {
            const SdsScopeEntry *frame = scope_stack_top;
            while (frame->scope_number != scope && frame->scope_number)
                ++frame;
            if (frame->scope_number != scope)
                continue;
        }

        if (!lib_strncmp(record->name, &identifier_text, symbol_length_limit))
        {
            int record_class = record->record_class;
            int is_tag = record_class == SDS_SYMBOL_STRUCT_TAG || record_class == SDS_SYMBOL_UNION_TAG || record_class == SDS_SYMBOL_ENUM_TAG;
            if (!!(lookup_flags & SDS_LOOKUP_TAG) == is_tag)
                return (int)record;
        }
    }
    return 0;
}
