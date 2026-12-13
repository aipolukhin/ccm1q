/* Bind a typedef to a named tag or install a descriptor for an anonymous tag. */
#include "compiler_abi.h"
#include "options_file.h"
extern int nominal_record_unflagged();
extern SdsSymbol *__cdecl cxx_find_nested_tag(SdsSymbol *cursor, char);
extern SdsSymbol *cxx_current_class;
extern int __cdecl ccm_find_internal_symbol(char);
extern int __cdecl report_error_with_text(char *Format, int);
extern char str_type_already_defined[];
extern char identifier_text;
extern unsigned int __cdecl plain_tagged_type(SdsTypeHeader *);
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *type_header);
extern unsigned int *__cdecl ccm_create_internal_symbol(unsigned int *, char *Source, char, int);
extern int *__cdecl new_scoped_symbol(int *, char *Source, char);
extern unsigned int __cdecl copy_words8(unsigned int *destination, const unsigned int *source);
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2);
extern int active_tag_slot_address;
extern char __cdecl ccm_template_error(char *Source);
extern char str_tag_not_found_for_typd[];
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
extern char anonymous_typedef_tag_prefix[];
extern char *__cdecl lib_strcat(char *Destination, const char *Source);
extern unsigned int __cdecl replace_descriptor(int, int, int);
extern unsigned int __cdecl set_derivation_at(int, unsigned int, unsigned int, int);
extern int internal_symbol_tail;
int __cdecl typedef_tag_type(unsigned int *typedef_record, SdsTypeHeader *type_header);

int __cdecl typedef_tag_type(unsigned int *typedef_record, SdsTypeHeader *type_header)
{
    enum {
        MEMBER_RECORD = 98, STRUCT_TAG = 't', STRUCT_END = 'u',
        UNION_TAG = 'v', UNION_END = 'w', ENUM_TAG = 'x', RELATED_TYPE = 'y',
    };
    if (!plain_tagged_type(type_header))
    {
        if (compiler_options.dialect)
        {
            int existing = nominal_record_unflagged()
                ? (int)cxx_find_nested_tag(cxx_current_class, 1) : ccm_find_internal_symbol(5);
            if (existing)
                report_error_with_text(str_type_already_defined, (int)&identifier_text);
        }
        return 0;
    }

    ccm1q_symbol_view *original = (ccm1q_symbol_view *)struct_descriptor(type_header);
    if (original->name[0])
    {
        if (lib_strcmp(original->name, &identifier_text))
        {
            char record_class = original->record_class;
            int existing = nominal_record_unflagged()
                ? (int)cxx_find_nested_tag(cxx_current_class, 1) : ccm_find_internal_symbol(5);
            if (existing)
                report_error_with_text(str_type_already_defined, (int)&identifier_text);
            unsigned int alias_address;
            if (cxx_current_class)
                ccm_create_internal_symbol(&alias_address, &identifier_text, record_class, 0);
            else
                new_scoped_symbol((int *)&alias_address, &identifier_text, record_class);
            ccm1q_symbol_view *alias = (ccm1q_symbol_view *)alias_address;
            alias->payload = 0;
            alias->flags |= 0x4008u;
            copy_words8((unsigned int *)&alias->type_header, (const unsigned int *)type_header);
        }
        return 0;
    }
    if (original->flags & 0x01000000u)
        return 0;

    int *active_tag_slot = (int *)active_tag_slot_address;
    ccm1q_symbol_view *previous = (ccm1q_symbol_view *)*active_tag_slot;
    if (original != previous)
        ccm_template_error(str_tag_not_found_for_typd);

    int replacement_address;
    if (compiler_options.dialect)
        new_scoped_symbol(&replacement_address, &identifier_text, 0);
    else
    {
        char internal_name[260];
        lib_strcpy(internal_name, anonymous_typedef_tag_prefix);
        lib_strcat(internal_name, &identifier_text);
        new_scoped_symbol(&replacement_address, internal_name, 0);
    }
    ccm1q_symbol_view *replacement = (ccm1q_symbol_view *)replacement_address;
    replace_descriptor(active_tag_slot_address, replacement_address, (int)previous);
    *(int *)active_tag_slot_address = replacement_address;
    replacement->next = previous->next;
    replacement->payload = previous->payload;
    replacement->scope_id = previous->scope_id;
    replacement->record_class = previous->record_class;
    replacement->flags = previous->flags;
    if (!compiler_options.dialect)
    {
        replacement->name[0] = 0;
        replacement->flags |= 0x01000000u;
    }

    set_derivation_at((int)type_header, 0, 0, replacement_address);
    ccm1q_symbol_view *alias = (ccm1q_symbol_view *)typedef_record;
    *typedef_record = 0;
    internal_symbol_tail = (int)typedef_record;
    copy_words8((unsigned int *)&alias->type_header, (const unsigned int *)type_header);

    ccm1q_symbol_view *record = replacement->next;
    if (replacement->record_class == ENUM_TAG)
    {
        if (record->record_class == MEMBER_RECORD)
            set_derivation_at((int)&record->type_header, 0, 0, replacement_address);
    }
    else if (compiler_options.dialect)
    {
        int terminal_class = replacement->record_class == STRUCT_TAG ? STRUCT_END : UNION_END;
        int nesting_depth = 0;
        while (nesting_depth || record->record_class != terminal_class)
        {
            int record_class = record->record_class;
            if ((record_class == STRUCT_TAG || record_class == UNION_TAG) && !(record->flags & 0x4000u))
                ++nesting_depth;
            else if (record_class == STRUCT_END || record_class == UNION_END)
                --nesting_depth;
            if (!nesting_depth && (record_class == STRUCT_END || record_class == UNION_END || record_class == RELATED_TYPE)
                && *(const unsigned char *)&record->type_header)
                set_derivation_at((int)&record->type_header, 0, 0, replacement_address);
            record = record->next;
        }
    }
    return 1;
}
