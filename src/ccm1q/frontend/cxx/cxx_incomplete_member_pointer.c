/* Select the representation of a member pointer whose owner is incomplete and diagnose an incompatible -Tmptr option. The sole call in parse_declarator discards EAX. */
#include "compiler_abi.h"
#include "options_file.h"
#include "cxx_parse_state.h"
extern SdsClassLookupState cxx_class_depth;
extern char cxx_incomplete_member_hint_pending;
extern char str_specified_tmptr_single_but_tmp[];
extern char str_specified_tmptr_single_but_tmp_8[];
extern char str_specified_tmptr_multiple_but_t[];
extern char str_pointer_to_member_of_incomplete_c[];
extern char str_try_using_tmptr_single_or_tmpt[];
extern int nominal_record_unflagged(void);
extern int __cdecl cxx_has_virtual_base(SdsSymbol *class_or_base);
extern SdsSymbol *__cdecl next_base_class_record(SdsSymbol *record);
extern char __cdecl report_error_with_text(char *format, int reported_text);
extern int __cdecl ccm_pragma_warning(char *message);
void __cdecl cxx_incomplete_member_pointer(SdsSymbol *owner);

void __cdecl cxx_incomplete_member_pointer(SdsSymbol *owner)
{
    int definition_open = 0;
    if (nominal_record_unflagged()) {
        for (int scope = 0; scope < cxx_class_depth.depth; ++scope) {
            if (cxx_class_depth.scopes[scope] == owner) {
                definition_open = 1;
                break;
            }
        }
    }

    if (!definition_open) {
        /* Without a definition in scope the option alone fixes the representation. */
        if (compiler_options.member_pointer_model == MEMBER_POINTER_INFER_FROM_CLASS) {
            report_error_with_text(str_pointer_to_member_of_incomplete_c, (int)owner->name);
            if (cxx_incomplete_member_hint_pending) {
                ccm_pragma_warning(str_try_using_tmptr_single_or_tmpt);
                cxx_incomplete_member_hint_pending = 0;
            }
            owner->flags |= 0x4000000;
        } else if (compiler_options.member_pointer_model == MEMBER_POINTER_MULTIPLE_INHERITANCE) {
            owner->flags |= 0x2000000;
        } else if (compiler_options.member_pointer_model != MEMBER_POINTER_SINGLE_INHERITANCE) {
            owner->flags |= 0x4000000;
        }
        return;
    }

    if (cxx_has_virtual_base(owner))
        owner->flags |= 0x4000000;
    else if (next_base_class_record(owner))
        owner->flags |= 0x2000000;

    switch (compiler_options.member_pointer_model) {
    case MEMBER_POINTER_SINGLE_INHERITANCE:
        if (owner->flags & 0x4000000)
            report_error_with_text(str_specified_tmptr_single_but_tmp, (int)owner->name);
        else if (owner->flags & 0x2000000)
            report_error_with_text(str_specified_tmptr_single_but_tmp_8, (int)owner->name);
        break;
    case MEMBER_POINTER_MULTIPLE_INHERITANCE:
        if (owner->flags & 0x4000000)
            report_error_with_text(str_specified_tmptr_multiple_but_t, (int)owner->name);
        else
            owner->flags |= 0x2000000;
        break;
    case MEMBER_POINTER_VIRTUAL_INHERITANCE:
        owner->flags &= ~0x2000000u;
        owner->flags |= 0x4000000;
        break;
    }
}
