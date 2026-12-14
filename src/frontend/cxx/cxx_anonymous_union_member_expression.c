/* Build an expression for a member exposed by an anonymous
 * union. Its alias identifies the common backing object. */
#include "compiler_abi.h"
#include "type_queries.h"
#include "expression_operands.h"
#include "cxx_parse_state.h"
#include "symbol_kinds.h"

int get_compiler_list_entry(const SdsNameListBlock *, int, int, int);
SdsExpression *make_variable_node(int);
int make_address_of(unsigned char *);
int make_symbol_value(int, int, int);
SdsExpression *make_address_of_function(int);
unsigned int ccm_function_descriptor(SdsTypeHeader *);
SdsSymbol **next_member_record(SdsSymbol **, SdsSymbol **);
char ccm_template_error(const char *);
int lib_strcmp(const char *, const char *);
int ccm_qualifier_test(SdsTypeHeader *, unsigned int, unsigned int);
SdsExpression *cxx_make_offset_argument_pair(SdsExpression *, unsigned int, SdsTypeHeader *);
extern SdsNameListBlock *cxx_anonymous_member_paths;
extern int cxx_anonymous_member_path_count;
extern char identifier_text;
SdsExpression *cxx_anonymous_union_member_expression(const SdsSymbol *);

SdsExpression *cxx_anonymous_union_member_expression(const SdsSymbol *alias)
{
    unsigned short path_index;
    __builtin_memcpy(&path_index, &alias->anonymous_union_path, sizeof(path_index));
    SdsSymbol *backing = (SdsSymbol *)get_compiler_list_entry(
        cxx_anonymous_member_paths, path_index, cxx_anonymous_member_path_count, 0);
    SdsTypeHeader union_type = backing->type_header;
    SdsExpression *base_address;
    if (backing->record_class == SDS_SYMBOL_FRAME_OBJECT) {
        backing->flags |= 2u;
        base_address = (SdsExpression *)make_address_of((unsigned char *)make_variable_node((int)backing));
    } else {
        base_address = make_address_of_function(make_symbol_value((int)backing, (int)&union_type, 0));
    }

    SdsSymbol *member = (SdsSymbol *)ccm_function_descriptor(&union_type);
    do {
        next_member_record(&member, &member);
        if (!member || member->record_class != SDS_SYMBOL_MEMBER) {
            ccm_template_error("anonref");
            return 0;
        }
    } while (lib_strcmp(&identifier_text, member->name));

    SdsTypeHeader member_type = member->type_header;
    if (ccm_qualifier_test(&union_type, 0x40, 1))
        add_type_qualifier(&member_type, CCM1Q_TYPE_CONST, SDS_DERIVATION_CONST);
    if (ccm_qualifier_test(&union_type, 0x80, 2))
        add_type_qualifier(&member_type, CCM1Q_TYPE_VOLATILE, SDS_DERIVATION_VOLATILE);
    SdsExpression *offset = cxx_make_offset_argument_pair(base_address, 0, &member_type);
    return (SdsExpression *)make_indirection((unsigned char *)offset);
}
