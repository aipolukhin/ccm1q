/* 0047338d. Render a source object's symbol, constant, or unnamed ordinal. */
#include "ccm1q_raw.h"
extern _BYTE *__cdecl ccm_symbol_text(int) __asm__("FUN_00454d09");
extern int lib_sprintf(char *, const char *, ...) __asm__("_sprintf");
extern char *__cdecl constant_text(char *, SdsTypeHeaderCandidate *, int) __asm__("FUN_00471302");
const char *__cdecl format_source_object_name(const SdsSourceScopeOwnerCandidate *, char *) __asm__("FUN_0047338d");

const char *__cdecl format_source_object_name(const SdsSourceScopeOwnerCandidate *owner, char *buffer)
{
    const SdsNominalRecordCandidate *symbol = owner->source_analysis_or_payload_24;
    SdsNodeCandidate *expression = owner->promotion_expression_0c;
    if (!symbol) {
        if (expression->opcode == 8)
            constant_text(buffer, &expression->type_header, 1);
        else
            lib_sprintf(buffer, "no_name, ndx=%ld", (long)owner->opaque_ordinal_1c);
        return buffer;
    }
    if (expression->opcode != 12)
        return symbol->name_prefix_30;
    const long displacement = (long)expression->value_hi_or_right_20;
    const char *symbol_text = (const char *)ccm_symbol_text((int)symbol);
    lib_sprintf(buffer, "_%s%s%ld", symbol_text, displacement >= 0 ? "+" : "", displacement);
    return buffer;
}
