#include <stddef.h>

#include "driver_regions.h"

extern char *__cdecl lib_strchr(const char *text, int character);
extern int __cdecl lib_strcmp(const char *left, const char *right);
extern int __cdecl lib_strncmp(const char *left, const char *right, size_t count);
extern char *__cdecl duplicate_string(char *text);
extern char invalid_region_name[];

char *__cdecl set_region_name(int option, char *text)
{
    char *equals = lib_strchr(text, '=');
    if (!equals || !equals[1]) {
        return invalid_region_name;
    }
    size_t region_length = (size_t)(equals - text);
    while (region_length && (text[region_length - 1] == ' ' || text[region_length - 1] == '\t')) {
        --region_length;
    }
    if (!region_length) {
        return invalid_region_name;
    }

    unsigned int region = 0;
    for (; region < REGION_NAME_COUNT; ++region) {
        const char *name = default_region_names[region];
        if (!lib_strncmp(name, text, region_length) && !name[region_length]) {
            break;
        }
    }
    char *name = equals + 1;
    while (*name == ' ' || *name == '\t') {
        ++name;
    }
    if (!*name || region == REGION_NAME_COUNT) {
        return invalid_region_name;
    }

    section_names[region] = duplicate_string(name);
    for (unsigned int i = 0; i < REGION_NAME_COUNT; ++i) {
        if (i != region && !lib_strcmp(section_names[region], section_names[i])) {
            return invalid_region_name;
        }
    }
    return NULL;
}
