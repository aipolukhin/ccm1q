#include "driver_regions.h"
#include "assembly_output.h"
#include "symbol_kinds.h"
#include "options_file.h"
#include "driver_source.h"
#include "driver_unit.h"
#include "symbol_lookup.h"

extern char labels_used;
extern char include_unit_flag;
char *path_basename(char *path);
char *lib_strcpy(char *destination, const char *source);
extern char output_base_name[];
void reset_name_list(void);
int init_mode_stack(void);
int clear_float_constants(void);
int init_frame_register_nodes(void);
void __stdcall set_mode(void);
void set_alignment_ceiling(int requested_alignment);
void set_alignment_floor(int requested_alignment);
int exchange_unit_flag(char unit_flag);
extern SdsSymbol *return_label;
extern unsigned int ccm_busy_register_mask;

void begin_unit(char *source, int include_mode)
{
    unit_symbol = 0;
    labels_used = 0;
    if (include_mode) {
        include_unit_flag = 1;
        unit_symbol = ccm_create_internal_symbol(path_basename(source), SDS_SYMBOL_INCLUDE_SOURCE, 0);
        note_source_directory(source);
        return;
    }

    unsigned int debug_mode = 0;
    if (compiler_options.emit_debug_info) {
        debug_mode = compiler_options.limit_debug_info ? 1 : 2;
    }
    lib_strcpy(output_base_name, source);
    SdsSymbol *symbol =
        ccm_create_internal_symbol(path_basename(source), SDS_SYMBOL_PRIMARY_SOURCE, 0);
    symbol->source_debug_mode = debug_mode;
    note_source_directory(source);
    open_assembly_output();
    reset_name_list();
    init_mode_stack();
    clear_float_constants();
    init_unit_modes();
    reset_internal_labels();
    init_frame_register_nodes();
    copy_section_names(section_names, saved_section_names);
    set_mode();
    set_alignment_ceiling(0);
    set_alignment_floor(0);
    exchange_unit_flag(0);
    return_label = 0;
    current_function_symbol = 0;
    ccm_busy_register_mask = 0;
}
