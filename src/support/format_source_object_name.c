/* Render a source object's symbol, constant, or unnamed ordinal. */
#include "compiler_abi.h"
#include "label_text.h"
#include "compiler_operators.h"

int lib_sprintf(char *, const char *, ...);
char *constant_text(char *, SdsTypeHeader *, int);
const char *format_source_object_name(const SdsSourceScopeOwner *, char *);

const char *format_source_object_name(const SdsSourceScopeOwner *owner, char *buffer)
{
    const SdsSymbol *symbol = owner->source_analysis_or_payload;
    SdsExpression *expression = owner->promotion_expression;
    if (!symbol) {
        if (expression->opcode == EXPR_CONSTANT)
            constant_text(buffer, &expression->type_header, 1);
        else
            lib_sprintf(buffer, "no_name, ndx=%ld", (long)owner->ordinal);
        return buffer;
    }
    if (expression->opcode != EXPR_SYMBOL)
        return symbol->name;
    const long displacement = (long)expression->high_word_or_right;
    const char *symbol_text = ccm_symbol_text(symbol);
    lib_sprintf(buffer, "_%s%s%ld", symbol_text, displacement >= 0 ? "+" : "", displacement);
    return buffer;
}
