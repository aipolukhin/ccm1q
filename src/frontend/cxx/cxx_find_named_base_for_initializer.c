/* Search direct bases in declaration order, descending into each base after comparing its name to the current identifier. */
#include "compiler_abi.h"
extern char identifier_text[];
extern SdsSymbol *__cdecl next_base_class_record(SdsSymbol *record);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern int __cdecl lib_strcmp(const char *left, const char *right);
SdsSymbol *__cdecl cxx_find_named_base_for_initializer(SdsSymbol *class_record);

SdsSymbol *__cdecl cxx_find_named_base_for_initializer(SdsSymbol *class_record)
{
    /* Inspect each direct base's name before descending into that base. */
    SdsSymbol *entry = next_base_class_record(class_record);
    while (entry) {
        SdsSymbol *base = (SdsSymbol *)ccm_function_descriptor(&entry->type_header);
        if (!lib_strcmp(identifier_text, base->name))
            return base;
        SdsSymbol *match = cxx_find_named_base_for_initializer(base);
        if (match)
            return match;
        entry = next_base_class_record(entry);
    }
    return 0;
}
