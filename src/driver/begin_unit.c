#include "driver_regions.h"
#include "options_file.h"
#include "driver_source.h"
#include "driver_unit.h"

enum { INCLUDE_SOURCE_SYMBOL = 110, PRIMARY_SOURCE_SYMBOL = 112 };

extern unsigned int unit_symbol;
extern char labels_used;
extern char include_unit_flag;
extern char *__cdecl path_basename(char *path);
extern unsigned int *__cdecl ccm_create_internal_symbol(unsigned int *symbol, char *name, char symbol_class, int hash_it);
extern char *__cdecl lib_strcpy(char *destination, const char *source);
extern char output_base_name[];
extern int open_assembly_output(void);
extern void reset_name_list(void);
extern int init_mode_stack(void);
extern int clear_float_constants(void);
extern int init_frame_register_nodes(void);
extern void __stdcall set_mode(void);
extern void __cdecl set_alignment_ceiling(int requested_alignment);
extern void __cdecl set_alignment_floor(int requested_alignment);
extern int __cdecl exchange_unit_flag(char unit_flag);
extern int return_label;
extern int current_function_symbol;
extern unsigned int ccm_busy_register_mask;

int __cdecl begin_unit(char *source, int include_mode)
{
    unit_symbol = 0;
    labels_used = 0;
    if (include_mode) {
        include_unit_flag = 1;
        ccm_create_internal_symbol(&unit_symbol, path_basename(source), INCLUDE_SOURCE_SYMBOL, 0);
        return note_source_directory(source);
    }

    unsigned int debug_mode = 0;
    if (compiler_options.emit_debug_info) {
        debug_mode = compiler_options.limit_debug_info ? 1 : 2;
    }
    lib_strcpy(output_base_name, source);
    unsigned int source_symbol;
    ccm_create_internal_symbol(&source_symbol, path_basename(source), PRIMARY_SOURCE_SYMBOL, 0);
    InternalSymbolHeader *symbol = (InternalSymbolHeader *)(uintptr_t)source_symbol;
    symbol->source_mode = debug_mode;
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
    int previous_unit_flag = exchange_unit_flag(0);
    return_label = 0;
    current_function_symbol = 0;
    ccm_busy_register_mask = 0;
    return previous_unit_flag;
}
