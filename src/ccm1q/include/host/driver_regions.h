#ifndef CCM1Q_DRIVER_REGIONS_H
#define CCM1Q_DRIVER_REGIONS_H

enum { REGION_NAME_COUNT = 8 };

extern const char *default_region_names[REGION_NAME_COUNT + 1];
extern const char *section_names[REGION_NAME_COUNT + 1];
extern const char *saved_section_names[REGION_NAME_COUNT + 1];

static inline const char **copy_section_names(const char **destination, const char *const *source)
{
    while ((*destination = *source)) {
        ++destination;
        ++source;
    }
    return destination;
}

const char **copy_region_names(void);
char *__cdecl set_region_name(int option, char *text);

#endif
