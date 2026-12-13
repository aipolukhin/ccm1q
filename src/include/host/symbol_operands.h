#ifndef CCM1Q_SYMBOL_OPERANDS_H
#define CCM1Q_SYMBOL_OPERANDS_H

#include "../compiler_records.h"

enum SdsSymbolOperand {
    SDS_NO_SYMBOL_OPERAND,
    SDS_DIRECT_SYMBOL_OPERAND,
    SDS_INDIRECT_SYMBOL_OPERAND
};

enum SdsSymbolOperand find_flagged_symbol(const SdsExpression *node, SdsSymbol **symbol_out,
                                          unsigned int flags_mask);

#endif
