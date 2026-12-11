/* 0042d495 cxx_type_name_expression (READ: IDA. Recognize a type name followed by parentheses, then build a scalar conversion or a class temporary through the original initialization helpers.) */
#include "ccm1q_raw.h"
extern const int cxx_simple_cast_token_count __asm__("DAT_004a56b8");
extern const signed char cxx_simple_cast_tokens[] __asm__("DAT_004a56c0");
extern const unsigned char cxx_simple_cast_type_kinds[] __asm__("DAT_004a56d0");
extern char str_too_many_arguments_for_simple_ty[] __asm__("s_too_many_arguments_for_simple_ty_004a57dc");
extern int next_token(void) __asm__("FUN_0041a750");
extern int unget_token(void) __asm__("FUN_0041a869");
extern unsigned int __cdecl copy_words8(unsigned int *destination, const unsigned int *source) __asm__("FUN_004291da");
extern int __cdecl make_tagged_type(int type_header, int descriptor) __asm__("FUN_0045528d");
extern SdsNodeCandidate *__cdecl parse_expression(int parser_flags) __asm__("FUN_00441093");
extern SdsNodeCandidate *__cdecl decay_operand(SdsNodeCandidate *operand) __asm__("FUN_004899a0");
extern int __cdecl expect_token(int token) __asm__("FUN_0045519a");
extern int __cdecl cxx_argument_tree_count(const SdsNodeCandidate *arguments) __asm__("FUN_004149d0");
extern int __cdecl is_struct_or_union_type(const SdsTypeHeaderCandidate *source_type) __asm__("FUN_0042f647");
extern SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c3c");
extern SdsNominalRecordCandidate *__cdecl cxx_make_object_temporary(SdsTypeHeaderCandidate *object_type) __asm__("FUN_0043be14");
extern SdsNodeCandidate *__cdecl make_variable_node(int symbol_entry) __asm__("FUN_004555cf");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
extern SdsNodeCandidate *__cdecl cxx_build_constructor_call(SdsNominalRecordCandidate *class_record, SdsNodeCandidate *object_address, SdsNodeCandidate *arguments, unsigned int virtual_base_argument, int check_access) __asm__("FUN_00426824");
extern SdsNodeCandidate *__cdecl make_int_constant(unsigned int value) __asm__("FUN_0045535c");
extern SdsNodeCandidate *__cdecl cxx_complete_temporary_initialization(SdsNominalRecordCandidate *temporary, SdsNodeCandidate *initialization) __asm__("FUN_0043beda");
extern char __cdecl ccm_raw_template_message(char *message) __asm__("FUN_0048e2a0");
int __cdecl cxx_type_name_expression(SdsNodeCandidate **result, int token, SdsNominalRecordCandidate *type_name, int parser_flags) __asm__("FUN_0042d495");

int __cdecl cxx_type_name_expression(SdsNodeCandidate **result, int token, SdsNominalRecordCandidate *type_name, int parser_flags)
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

    SdsTypeHeaderCandidate type = {0};
    if (token == TOKEN_IDENTIFIER) {
        if (type_name->record_class_14 == 'c')
            copy_words8((unsigned int *)&type, (const unsigned int *)&type_name->type_header_18);
        else
            make_tagged_type((int)&type, (int)type_name);
    } else {
        type.kind_qualifiers = cxx_simple_cast_type_kinds[builtin];
    }

    SdsNodeCandidate *arguments = nullptr;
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
            SdsNominalRecordCandidate *temporary = cxx_make_object_temporary(&type);
            SdsNodeCandidate *destination = make_variable_node((int)temporary);
            SdsNominalRecordCandidate *owner = (SdsNominalRecordCandidate *)struct_descriptor(&type);
            SdsNodeCandidate *initialization = cxx_build_constructor_call(owner, destination, arguments, 0, 1);
            if (!initialization)
                initialization = make_int_constant(0);
            *result = cxx_complete_temporary_initialization(temporary, initialization);
        }
    } else {
        if (argument_count == 0) {
            arguments = make_int_constant(0);
        } else if (argument_count != 1) {
            ccm_raw_template_message(str_too_many_arguments_for_simple_ty);
            arguments = (SdsNodeCandidate *)arguments->value_hi_or_right_20;
        }
        *result = backend_convert_expression_type(arguments, &type);
    }
    return 1;
}
