/* 0042a96e. Bind a typedef to a named tag or install a descriptor for an anonymous tag. */
#include "ccm1q_raw.h"
extern BOOL nominal_record_unflagged() __asm__("FUN_0042a0a9");
extern SdsNominalRecordCandidate *__cdecl cxx_find_nested_tag(SdsNominalRecordCandidate *cursor, char) __asm__("FUN_004308cc");
extern SdsNominalRecordCandidate *cxx_current_class __asm__("DAT_004bcc74");
extern int __cdecl ccm_find_internal_symbol(char) __asm__("FUN_0047b644");
extern int __cdecl report_error_with_text(char *Format, int) __asm__("FUN_0048e270");
extern char str_type_already_defined[] __asm__("s_type_'%s'_already_defined_004a52a8");
extern char identifier_text __asm__("DAT_004be4e0");
extern char opt_50_dialect __asm__("DAT_004be690");
extern _DWORD __cdecl plain_tagged_type(SdsTypeHeaderCandidate *) __asm__("FUN_0042f5ed");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
extern _DWORD *__cdecl ccm_create_internal_symbol(_DWORD *, char *Source, char, int) __asm__("FUN_004291f5");
extern int *__cdecl new_scoped_symbol(int *, char *Source, char) __asm__("FUN_00429400");
extern unsigned int __cdecl copy_words8(unsigned int *destination, const unsigned int *source) __asm__("FUN_004291da");
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2) __asm__("_strcmp");
extern int active_tag_slot_address __asm__("DAT_004bc3f8");
extern char __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_tag_not_found_for_typd[] __asm__("s_tag_not_found_for_typd_004a555c");
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern char ccm1q_ref_004a5574[] __asm__("DAT_004a5574");
extern char *__cdecl lib_strcat(char *Destination, const char *Source) __asm__("FUN_00496ef0");
extern _DWORD __cdecl replace_descriptor(int, int, int) __asm__("FUN_0042adb9");
extern _DWORD __cdecl set_derivation_at(int, _DWORD, _DWORD, int) __asm__("FUN_0048587c");
extern int internal_symbol_tail __asm__("DAT_004bc81c");
int __cdecl typedef_tag_type(_DWORD *typedef_record, SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042a96e");

int __cdecl typedef_tag_type(_DWORD *typedef_record, SdsTypeHeaderCandidate *type_header)
{
    enum {
        MEMBER_RECORD = 98, STRUCT_TAG = 't', STRUCT_END = 'u',
        UNION_TAG = 'v', UNION_END = 'w', ENUM_TAG = 'x', RELATED_TYPE = 'y',
    };
    if (!plain_tagged_type(type_header))
    {
        if (opt_50_dialect)
        {
            int existing = nominal_record_unflagged()
                ? (int)cxx_find_nested_tag(cxx_current_class, 1) : ccm_find_internal_symbol(5);
            if (existing)
                report_error_with_text(str_type_already_defined, (int)&identifier_text);
        }
        return 0;
    }

    ccm1q_source_symbol_candidate *original = (ccm1q_source_symbol_candidate *)struct_descriptor(type_header);
    if (original->name_30[0])
    {
        if (lib_strcmp(original->name_30, &identifier_text))
        {
            char record_class = original->record_class_14;
            int existing = nominal_record_unflagged()
                ? (int)cxx_find_nested_tag(cxx_current_class, 1) : ccm_find_internal_symbol(5);
            if (existing)
                report_error_with_text(str_type_already_defined, (int)&identifier_text);
            _DWORD alias_address;
            if (cxx_current_class)
                ccm_create_internal_symbol(&alias_address, &identifier_text, record_class, 0);
            else
                new_scoped_symbol((int *)&alias_address, &identifier_text, record_class);
            ccm1q_source_symbol_candidate *alias = (ccm1q_source_symbol_candidate *)alias_address;
            alias->payload_04 = 0;
            alias->flags_08 |= 0x4008u;
            copy_words8((unsigned int *)&alias->type_18, (const unsigned int *)type_header);
        }
        return 0;
    }
    if (original->flags_08 & 0x01000000u)
        return 0;

    int *active_tag_slot = (int *)active_tag_slot_address;
    ccm1q_source_symbol_candidate *previous = (ccm1q_source_symbol_candidate *)*active_tag_slot;
    if (original != previous)
        ccm_template_error(str_tag_not_found_for_typd);

    int replacement_address;
    if (opt_50_dialect)
        new_scoped_symbol(&replacement_address, &identifier_text, 0);
    else
    {
        char internal_name[260];
        lib_strcpy(internal_name, ccm1q_ref_004a5574);
        lib_strcat(internal_name, &identifier_text);
        new_scoped_symbol(&replacement_address, internal_name, 0);
    }
    ccm1q_source_symbol_candidate *replacement = (ccm1q_source_symbol_candidate *)replacement_address;
    replace_descriptor(active_tag_slot_address, replacement_address, (int)previous);
    *(int *)active_tag_slot_address = replacement_address;
    replacement->next_00 = previous->next_00;
    replacement->payload_04 = previous->payload_04;
    replacement->scope_id_10 = previous->scope_id_10;
    replacement->record_class_14 = previous->record_class_14;
    replacement->flags_08 = previous->flags_08;
    if (!opt_50_dialect)
    {
        replacement->name_30[0] = 0;
        replacement->flags_08 |= 0x01000000u;
    }

    set_derivation_at((int)type_header, 0, 0, replacement_address);
    ccm1q_source_symbol_candidate *alias = (ccm1q_source_symbol_candidate *)typedef_record;
    *typedef_record = 0;
    internal_symbol_tail = (int)typedef_record;
    copy_words8((unsigned int *)&alias->type_18, (const unsigned int *)type_header);

    ccm1q_source_symbol_candidate *record = replacement->next_00;
    if (replacement->record_class_14 == ENUM_TAG)
    {
        if (record->record_class_14 == MEMBER_RECORD)
            set_derivation_at((int)&record->type_18, 0, 0, replacement_address);
    }
    else if (opt_50_dialect)
    {
        int terminal_class = replacement->record_class_14 == STRUCT_TAG ? STRUCT_END : UNION_END;
        int nesting_depth = 0;
        while (nesting_depth || record->record_class_14 != terminal_class)
        {
            int record_class = record->record_class_14;
            if ((record_class == STRUCT_TAG || record_class == UNION_TAG) && !(record->flags_08 & 0x4000u))
                ++nesting_depth;
            else if (record_class == STRUCT_END || record_class == UNION_END)
                --nesting_depth;
            if (!nesting_depth && (record_class == STRUCT_END || record_class == UNION_END || record_class == RELATED_TYPE)
                && *(const unsigned char *)&record->type_18)
                set_derivation_at((int)&record->type_18, 0, 0, replacement_address);
            record = record->next_00;
        }
    }
    return 1;
}
