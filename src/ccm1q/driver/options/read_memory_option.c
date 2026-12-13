#include "driver_diagnostics.h"
#include "driver_memory.h"

enum {
    POWER_OUT_OF_RANGE,
    POWER_INEXACT,
    POWER_EXPONENT = 3,
};

void __cdecl read_memory_option(int letter, char *text)
{
    char *end;
    int number = (int)lib_strtol(text, &end, 0);

    if (end != text) {
        if (*end) {
            report_fatal_error(memory_number_suffix_error);
        }
        if (number == 0) {
            pool_disk_disabled = 0;
            minimum_pool_scale = 0;
            virtual_pool_options = fixed_virtual_pool_options;
            minimum_memory_selected = 1;
            virtual_memory_limit = count_virtual_pool_bytes(virtual_pool_options);
        }
        return;
    }

    if (*text == 'M') {
        pool_disk_disabled = 0;
        virtual_pool_options = fixed_virtual_pool_options;
        return;
    }

    if (*text == '=') {
        requested_virtual_memory_limit = parse_memory_bytes(text + 1, &end, 0);
        if (*end) {
            if (*end++ != ':') {
                report_fatal_error(memory_scale_separator_error);
            }
            char *scale_text = end;
            minimum_pool_scale = (int)lib_strtol(scale_text, &end, 0);
            if (end == scale_text || *end) {
                report_fatal_error(memory_scale_suffix_error);
            }
            const int *power = power_of_two(minimum_pool_scale);
            if (power[POWER_OUT_OF_RANGE] || power[POWER_INEXACT]) {
                report_fatal_error(explicit_memory_scale_power_error);
            }
            resize_virtual_pool_options(power[POWER_EXPONENT]);
        }
    } else {
        read_option_list(letter, text, memory_option_groups);
        pool_disk_disabled = !pool_disk_option;
        if (minimum_pool_scale) {
            const int *power = power_of_two(minimum_pool_scale);
            if (power[POWER_OUT_OF_RANGE] || power[POWER_INEXACT]) {
                report_fatal_with_text(memory_scale_power_error, minimum_scale_option_name);
            }
            resize_virtual_pool_options(power[POWER_EXPONENT]);
        }
    }

    if (requested_virtual_memory_limit) {
        int previous_bytes = 0;
        int bytes = count_virtual_pool_bytes(virtual_pool_options);

        /* Stop reducing when the pools fit or no pool can shrink further. */
        while (bytes && bytes != previous_bytes) {
            previous_bytes = bytes;
            if (bytes <= requested_virtual_memory_limit) {
                break;
            }
            resize_virtual_pool_options(0);
            bytes = count_virtual_pool_bytes(virtual_pool_options);
        }
        if (bytes && bytes > requested_virtual_memory_limit) {
            report_fatal_error(memory_limit_too_low);
        }
        virtual_memory_limit = requested_virtual_memory_limit;
    }
}
