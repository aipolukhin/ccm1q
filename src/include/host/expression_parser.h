#ifndef CCM1Q_EXPRESSION_PARSER_H
#define CCM1Q_EXPRESSION_PARSER_H

#include "../compiler_records.h"

enum SdsExpressionParseFlags {
  SDS_EXPRESSION_HAVE_IDENTIFIER = 0x01,
  SDS_EXPRESSION_KEEP_ARGUMENT_COMMAS = 0x02,
  SDS_EXPRESSION_PRIMARY_ONLY = 0x10
};

SdsExpression *parse_expression(int flags);
SdsExpression *parse_nested(int minimum_precedence, int flags);
SdsExpression *parse_operator(int minimum_precedence, int flags, unsigned char *pending_indirection);
SdsExpression *parse_comma_expression(int flags, unsigned char *pending_indirection);
SdsExpression *parse_unary(int flags, unsigned char *pending_indirection);
SdsExpression *parse_postfix_expression(int flags, unsigned char *pending_indirection, int after_scope_operator);
SdsExpression *parse_unary_value(int flags);
SdsExpression *parse_postfix_value(int flags);
SdsExpression *parse_initializer_element(void);
SdsExpression *apply_pending_indirection(SdsExpression *node, unsigned char *pending_indirection);

#endif
