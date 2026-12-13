#include <stddef.h>

#include "driver_streams.h"
#include "driver_unit.h"
#include "options_file.h"

enum { CODE_SECTION = 0, NO_SECTION = 8, INTERNAL_SYMBOL_SUPPRESS_OUTPUT = 8 };

struct SdsBasicBlock;
struct SdsSymbol;

extern int current_function_symbol;
extern struct SdsSymbol *cxx_current_class;
extern int function_block_scope;
extern void __cdecl cxx_begin_unit(void);
extern char frame_pointer_mode;
extern int __cdecl declaration_statement(int scope_kind, int initializer_flags);
extern void __cdecl cxx_finalize_translation_unit(void);
extern int __cdecl genblk(struct SdsBasicBlock *first_block);
extern struct SdsBasicBlock *unit_block;
extern int __cdecl init_generation(struct SdsBasicBlock *resume_block);
extern char __cdecl ccm_template_error(char *message);
extern char duplicate_expressions_message[];
extern int duplicate_expression_detected;
extern int __cdecl select_section(int section);
extern int current_section;
extern int __cdecl lib_fputs(const char *text, CompilerStream *stream);
extern char *option_directive;
extern CompilerStream *asm_output;
extern char list_off_directive[];
extern unsigned int *__cdecl tosssym(void);
extern InternalSymbolHeader *internal_symbol_head;
extern int __cdecl toobj(int symbol, int second_pass);
extern CompilerStream *final_output;
extern CompilerStream debug_output_file;
extern int __cdecl stream_close_checked(CompilerStream *stream);

uintptr_t compile_unit(void)
{
    current_function_symbol = 0;
    cxx_current_class = NULL;
    function_block_scope = 0;
    if (compiler_options.dialect) {
        cxx_begin_unit();
    }
    frame_pointer_mode = 0;
    declaration_statement(1, 0);
    if (compiler_options.dialect) {
        cxx_finalize_translation_unit();
    }
    genblk(unit_block);
    init_generation(unit_block);
    if (duplicate_expression_detected &&
        !compiler_options.suppress_duplicate_expression_diagnostic) {
        ccm_template_error(duplicate_expressions_message);
    }
    if (current_section == NO_SECTION) {
        select_section(CODE_SECTION);
    }
    if (!compiler_options.skip_code_and_symbol_output) {
        lib_fputs(option_directive, asm_output);
        lib_fputs(list_off_directive, asm_output);
        tosssym();
        for (InternalSymbolHeader *symbol = internal_symbol_head; symbol; symbol = symbol->next) {
            if (!(symbol->flags & INTERNAL_SYMBOL_SUPPRESS_OUTPUT)) {
                toobj((int)(intptr_t)symbol, 0);
            }
        }
    }

    CompilerStream *closing_output = final_output;
    final_output = NULL;
    asm_output = NULL;
    if (closing_output != &debug_output_file) {
        return (uintptr_t)stream_close_checked(closing_output);
    }
    return (uintptr_t)&debug_output_file;
}
