/* Build an expression for a member exposed by an anonymous
 * union. Its alias identifies the common backing object. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
#include "symbol_kinds.h"
extern int __cdecl get_compiler_list_entry(const SdsNameListBlock *, int, int, int);
extern SdsExpression *__cdecl make_variable_node(int);
extern int __cdecl make_address_of(unsigned char *);
extern int __cdecl make_symbol_value(int, int, int);
extern SdsExpression *__cdecl make_address_of_function(int);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *);
extern SdsSymbol **__cdecl next_member_record(SdsSymbol **, SdsSymbol **);
extern char __cdecl ccm_template_error(const char *);
extern int __cdecl lib_strcmp(const char *, const char *);
extern int __cdecl ccm_qualifier_test(SdsTypeHeader *, unsigned int, unsigned int);
extern SdsTypeHeader *__cdecl add_type_qualifier(SdsTypeHeader *, char, int);
extern SdsExpression *__cdecl cxx_make_offset_argument_pair(SdsExpression *, unsigned int, SdsTypeHeader *);
extern int __cdecl make_indirection(unsigned char *);
extern SdsNameListBlock *cxx_anonymous_member_paths;
extern int cxx_anonymous_member_path_count;
extern char identifier_text;
SdsExpression *__cdecl cxx_anonymous_union_member_expression(const SdsSymbol *);

SdsExpression *__cdecl cxx_anonymous_union_member_expression(const SdsSymbol *alias)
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
        add_type_qualifier(&member_type, 0x40, 1);
    if (ccm_qualifier_test(&union_type, 0x80, 2))
        add_type_qualifier(&member_type, (char)0x80, 2);
    SdsExpression *offset = cxx_make_offset_argument_pair(base_address, 0, &member_type);
    return (SdsExpression *)make_indirection((unsigned char *)offset);
}
