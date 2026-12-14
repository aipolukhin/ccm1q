#include <stddef.h>
#include "symbol_kinds.h"
#include "driver_diagnostics.h"
#include "frontend_scope.h"
#include "symbol_lookup.h"

#include "driver_streams.h"
#include "driver_unit.h"
#include "function_codegen.h"
#include "options_file.h"

enum { CODE_SECTION = 0, NO_SECTION = 8 };

struct SdsBasicBlock;
struct SdsSymbol;

extern struct SdsSymbol *cxx_current_class;
void cxx_begin_unit(void);
int declaration_statement(int scope_kind, int initializer_flags);
void cxx_finalize_translation_unit(void);
int genblk(struct SdsBasicBlock *first_block);
extern struct SdsBasicBlock *unit_block;
int init_generation(struct SdsBasicBlock *resume_block);
extern char duplicate_expressions_message[];
extern int duplicate_expression_detected;
int select_section(int section);
extern int current_section;
int lib_fputs(const char *text, CompilerStream *stream);
extern char *option_directive;
extern char list_off_directive[];
unsigned int *tosssym(void);
int toobj(int symbol, int second_pass);
extern CompilerStream *final_output;
extern CompilerStream debug_output_file;
int stream_close_checked(CompilerStream *stream);

void compile_unit(void)
{
    current_function_symbol = 0;
    cxx_current_class = NULL;
    function_block_scope = 0;
    if (compiler_options.dialect) {
        cxx_begin_unit();
    }
    frame_pointer_mode = SDS_FRAME_UNDECIDED;
    declaration_statement(1, 0);
    if (compiler_options.dialect) {
        cxx_finalize_translation_unit();
    }
    genblk(unit_block);
    init_generation(unit_block);
    if (duplicate_expression_detected &&
        !compiler_options.suppress_duplicate_expression_diagnostic) {
        report_internal_error(duplicate_expressions_message);
    }
    if (current_section == NO_SECTION) {
        select_section(CODE_SECTION);
    }
    if (!compiler_options.skip_code_and_symbol_output) {
        lib_fputs(option_directive, asm_output);
        lib_fputs(list_off_directive, asm_output);
        tosssym();
        for (SdsSymbol *symbol = internal_symbol_head; symbol; symbol = symbol->next) {
            if (!(symbol->flags & SDS_SYMBOL_SUPPRESS_OUTPUT)) {
                toobj((int)symbol, 0);
            }
        }
    }

    CompilerStream *closing_output = final_output;
    final_output = NULL;
    asm_output = NULL;
    if (closing_output != &debug_output_file) {
        stream_close_checked(closing_output);
    }
}
