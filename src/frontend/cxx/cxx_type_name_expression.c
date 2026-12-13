/* Recognize a type name followed by parentheses, then build a scalar conversion or a class temporary through the original initialization helpers. */
#include "compiler_abi.h"
#include "symbol_kinds.h"
extern const int cxx_simple_cast_token_count;
extern const signed char cxx_simple_cast_tokens[];
extern const unsigned char cxx_simple_cast_type_kinds[];
extern char str_too_many_arguments_for_simple_ty[];
extern int next_token(void);
extern int unget_token(void);
extern unsigned int __cdecl copy_words8(unsigned int *destination, const unsigned int *source);
extern int __cdecl make_tagged_type(int type_header, int descriptor);
extern SdsExpression *__cdecl parse_expression(int parser_flags);
extern SdsExpression *__cdecl decay_operand(SdsExpression *operand);
extern int __cdecl expect_token(int token);
extern int __cdecl cxx_argument_tree_count(const SdsExpression *arguments);
extern int __cdecl is_struct_or_union_type(const SdsTypeHeader *source_type);
extern SdsExpression *__cdecl backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
extern SdsSymbol *__cdecl cxx_make_object_temporary(SdsTypeHeader *object_type);
extern SdsExpression *__cdecl make_variable_node(int symbol_entry);
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *type_header);
extern SdsExpression *__cdecl cxx_build_constructor_call(SdsSymbol *class_record, SdsExpression *object_address, SdsExpression *arguments, unsigned int virtual_base_argument, int check_access);
extern SdsExpression *__cdecl make_int_constant(unsigned int value);
extern SdsExpression *__cdecl cxx_complete_temporary_initialization(SdsSymbol *temporary, SdsExpression *initialization);
extern char __cdecl ccm_raw_template_message(char *message);
int __cdecl cxx_type_name_expression(SdsExpression **result, int token, SdsSymbol *type_name, int parser_flags);

int __cdecl cxx_type_name_expression(SdsExpression **result, int token, SdsSymbol *type_name, int parser_flags)
{
    enum { TOKEN_OPEN_PAREN = 13, TOKEN_CLOSE_PAREN = 14, TOKEN_IDENTIFIER = 57 };

    int builtin = 0;
    if (token != TOKEN_IDENTIFIER) {
        while (builtin < cxx_simple_cast_token_count && cxx_simple_cast_tokens[builtin] != token)
            ++builtin;
        if (builtin == cxx_simple_cast_token_count)
            return 0;
    }
    if (next_token() != TOKEN_OPEN_PAREN) {
        unget_token();
        return 0;
    }

    SdsTypeHeader type = {0};
    if (token == TOKEN_IDENTIFIER) {
        if (type_name->record_class == SDS_SYMBOL_TYPEDEF)
            copy_words8((unsigned int *)&type, (const unsigned int *)&type_name->type_header);
        else
            make_tagged_type((int)&type, (int)type_name);
    } else {
        type.kind_qualifiers = cxx_simple_cast_type_kinds[builtin];
    }

    SdsExpression *arguments = 0;
    if (next_token() != TOKEN_CLOSE_PAREN) {
        unget_token();
        arguments = decay_operand(parse_expression(parser_flags | 2));
        expect_token(TOKEN_CLOSE_PAREN);
    }

    int argument_count = cxx_argument_tree_count(arguments);
    if (is_struct_or_union_type(&type)) {
        if (argument_count == 1) {
            *result = backend_convert_expression_type(arguments, &type);
        } else {
            SdsSymbol *temporary = cxx_make_object_temporary(&type);
            SdsExpression *destination = make_variable_node((int)temporary);
            SdsSymbol *owner = (SdsSymbol *)struct_descriptor(&type);
            SdsExpression *initialization = cxx_build_constructor_call(owner, destination, arguments, 0, 1);
            if (!initialization)
                initialization = make_int_constant(0);
            *result = cxx_complete_temporary_initialization(temporary, initialization);
        }
    } else {
        if (argument_count == 0) {
            arguments = make_int_constant(0);
        } else if (argument_count != 1) {
            ccm_raw_template_message(str_too_many_arguments_for_simple_ty);
            arguments = (SdsExpression *)arguments->high_word_or_right;
        }
        *result = backend_convert_expression_type(arguments, &type);
    }
    return 1;
}
