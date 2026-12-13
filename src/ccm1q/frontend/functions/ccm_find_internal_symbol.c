/* Look up the current identifier in its hash bucket and lexical scope. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"

extern char identifier_text;
extern ccm1q_symbol_view *identifier_buckets[256];
extern int __cdecl identifier_hash(const char *identifier);
extern SdsScopeEntry *scope_stack_top;
extern int __cdecl lib_strncmp(const char *Str1, const char *Str2, size_t MaxCount);
extern unsigned short symbol_length_limit;
int __cdecl ccm_find_internal_symbol(char lookup_flags);

int __cdecl ccm_find_internal_symbol(char lookup_flags)
{
    enum {
        LOOKUP_TAG = 1, STOP_BELOW_LOOKUP_FLOOR = 4,
        STOP_AT_FILE_SCOPE = 8, FILE_SCOPE_ONLY = 16,
        RECORD_STRUCT = 't', RECORD_UNION = 'v', RECORD_ENUM = 'x',
    };
    if (!identifier_text)
        return 0;

    for (ccm1q_symbol_view *record = identifier_buckets[identifier_hash(&identifier_text)];
         record; record = record->hash_next)
    {
        unsigned short scope = record->scope_id;
        if ((scope_stack_top->lookup_floor > scope && (lookup_flags & STOP_BELOW_LOOKUP_FLOOR))
            || ((lookup_flags & STOP_AT_FILE_SCOPE) && !scope))
            return 0;

        if (lookup_flags & FILE_SCOPE_ONLY)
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
            int is_tag = record_class == RECORD_STRUCT || record_class == RECORD_UNION || record_class == RECORD_ENUM;
            if (!!(lookup_flags & LOOKUP_TAG) == is_tag)
                return (int)record;
        }
    }
    return 0;
}
