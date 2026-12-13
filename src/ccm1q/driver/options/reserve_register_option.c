#include <stddef.h>

#include "driver_diagnostics.h"
#include "driver_options.h"
#include "driver_registers.h"

extern char *__cdecl lib_strchr(const char *text, int character);
extern size_t __cdecl lib_strlen(const char *text);
extern int __cdecl compare_folded_n(unsigned char *left, char *right, int count);
extern int __cdecl init_base_register_node(int register_index);
extern int __cdecl init_const_base_register_node(int register_index);

extern const char *target_register_names[];
extern unsigned int target_register_masks[TARGET_REGISTER_COUNT];
extern unsigned int reserved_register_mask;
extern char second_frame_used;
extern char third_frame_used;
extern char data_const_frame_name[];
extern char const_data_frame_name[];
extern char data_frame_name[];
extern char const_frame_name[];

int __cdecl reserve_register_option(int option, char *text)
{
    int slot = 0;
    while (reserved_register_specs[slot].register_index >= 0) {
        ++slot;
    }
    if (slot == REGISTER_RESERVATION_LIMIT) {
        report_fatal_with_value(too_many_register_options, REGISTER_RESERVATION_LIMIT - 1);
    }
    reserved_register_specs[slot + 1].register_index = -1;

    char *equals = lib_strchr(text, '=');
    size_t name_length = equals ? (size_t)(equals - text) : lib_strlen(text);
    int register_index = 0;
    while (target_register_names[register_index]) {
        const char *name = target_register_names[register_index];
        if (!compare_folded_n((unsigned char *)name, text, (int)name_length)
            && !name[name_length]) {
            break;
        }
        ++register_index;
    }
    if (!name_length || !target_register_names[register_index]) {
        report_fatal_with_two_values(invalid_register_option, (int)name_length, (int)text);
        fatal_exit(1);
    }

    unsigned int mask = target_register_masks[register_index];
    if (!mask || (mask & reserved_register_mask)) {
        report_fatal_with_two_values(register_already_busy, (int)name_length, (int)text);
        fatal_exit(1);
    }

    char *name = equals ? equals + 1 : NULL;
    reserved_register_mask |= mask;
    reserved_register_specs[slot].register_index = register_index;
    reserved_register_specs[slot].name = name;
    if (!name) {
        return slot;
    }

    if (!lib_strcmp(name, data_const_frame_name) || !lib_strcmp(name, const_data_frame_name)) {
        second_frame_used = 1;
        init_const_base_register_node(register_index);
        third_frame_used = 1;
        init_base_register_node(register_index);
    }
    if (!lib_strcmp(name, data_frame_name)) {
        third_frame_used = 1;
        init_base_register_node(register_index);
    }
    int result = lib_strcmp(name, const_frame_name);
    if (!result) {
        second_frame_used = 1;
        return init_const_base_register_node(register_index);
    }
    return result;
}
