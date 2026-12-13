/* Extract the member name from the qualified definition spelling and match its type in the class member list. */
#include "compiler_abi.h"
#include "symbol_kinds.h"
extern char cxx_deferred_destructor_name[];
extern char *__cdecl lib_strcpy(char *destination, const char *source);
extern int __cdecl lib_strcmp(const char *left, const char *right);
extern size_t __cdecl lib_strlen(const char *text);
extern SdsSymbol **__cdecl next_member_record(SdsSymbol **cursor, SdsSymbol **start);
extern int __cdecl types_assignable(unsigned int *target_header, unsigned int *source_header, int mode);
SdsSymbol *__cdecl cxx_find_deferred_member_definition(SdsSymbol *owner, SdsSymbol *function_record);

SdsSymbol *__cdecl cxx_find_deferred_member_definition(SdsSymbol *owner, SdsSymbol *function_record)
{
    char spelling[256];
    lib_strcpy(spelling, function_record->name);
    int separator = (int)lib_strlen(spelling) - 1;
    while (separator > 0 && (spelling[separator] != ':' || spelling[separator - 1] != ':'))
        --separator;
    if (!separator)
        return 0;

    const char *member_name = spelling + separator + 1;
    if (!lib_strcmp(member_name, owner->name))
        member_name = "";
    else if (*member_name == '~')
        member_name = cxx_deferred_destructor_name;

    SdsSymbol *member = owner;
    for (;;) {
        next_member_record(&member, &member);
        if (!member || member->record_class != SDS_SYMBOL_MEMBER)
            return 0;
        if (!lib_strcmp(member_name, member->name) &&
            types_assignable((unsigned int *)&member->type_header, (unsigned int *)&function_record->type_header, 1))
            return member;
    }
}
