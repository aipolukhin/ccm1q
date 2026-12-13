#define _POSIX_C_SOURCE 200809L

#include <errno.h>
#include <inttypes.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "driver_options.h"
#include "driver_registers.h"
#include "options_file.h"

enum FieldKind { UNSIGNED, SIGNED, FLAG, DIALECT, MEMBER_MODEL };

struct Field {
    const char *name;
    size_t offset;
    size_t width;
    enum FieldKind kind;
    int64_t default_value;
    const char *description;
};

static const struct Field fields[] = {
#define FIELD(name, kind, value, description) \
    {#name, offsetof(OptionsFileHeader, name), sizeof(((OptionsFileHeader *)0)->name), kind, value, description},
#include "options_fields.def"
#undef FIELD
};

struct Record {
    char letter;
    const char *value;
};

struct Profile {
    unsigned char header[sizeof(OptionsFileHeader)];
    const char *output;
    const char *assembly;
    const char *listing;
    const char *target;
    bool home_frames;
    size_t record_count;
    struct Record *records;
};

static void usage(FILE *stream)
{
    fputs(
        "Usage: ccm1q-options [OPTIONS]\n"
        "       ccm1q-options --list | --help\n"
        "\n"
        "Write a compiler options file. Defaults reproduce the bundled CPU32 profile.\n"
        "  -o, --output FILE        Write binary options to FILE (default options.bin, - for stdout)\n"
        "  --target ID              Select a target (default 32 for CPU32)\n"
        "  --assembly FILE          Set assembly output name (default compiler.s)\n"
        "  --listing FILE           Request a source listing (default empty)\n"
        "  --set FIELD=VALUE        Set a header field shown by --list (repeatable)\n"
        "  --section OLD=NEW        Rename an assembler section (repeatable)\n"
        "  --memory SPEC            Add a memory configuration record\n"
        "  --reserve REG[=PURPOSE]  Reserve a target register (repeatable)\n"
        "  --header-line TEXT       Add an assembly header line (repeatable)\n"
        "  --home-frames            Include home-frame information (default)\n"
        "  --no-home-frames         Omit the home-frame record\n"
        "  --list                   List header fields, defaults, and values\n"
        "  --reference              Print the header reference as Markdown\n",
        stream);
}

static const char *field_values(const struct Field *field)
{
    switch (field->kind) {
    case FLAG:
        return "0 / off, 1 / on, or a flag byte";
    case DIALECT:
        return "0 / c, 1 / c++";
    case MEMBER_MODEL:
        return "1 / infer, 2 / single, 3 / multiple, 4 / virtual";
    case SIGNED:
        return "Signed 8-bit integer";
    case UNSIGNED:
        switch (field->width) {
        case 4: return "Unsigned 32-bit integer";
        case 2: return "Unsigned 16-bit integer";
        default: return "Unsigned 8-bit integer";
        }
    }
    return "";
}

static void list_fields(bool markdown)
{
    if (markdown) {
        puts("# Options file header reference\n");
        puts("Use each name as `--set FIELD=VALUE` with `ccm1q-options`. Offsets are byte offsets from the start of the file. The default column describes the bundled CPU32 profile. See [Options files](options.md) for the file layout and the records that follow the header.\n");
        puts("| Field | Offset | Default | Values | Effect |");
        puts("| --- | --- | --- | --- | --- |");
    }
    for (size_t i = 0; i < sizeof(fields) / sizeof(fields[0]); ++i) {
        const struct Field *field = &fields[i];
        if (markdown) {
            printf("| `%s` | `0x%02zx` | %" PRId64 " | %s | %s |\n",
                   field->name, field->offset, field->default_value,
                   field_values(field), field->description);
        } else {
            printf("%s (0x%02zx, default %" PRId64 ")\n    %s. %s\n",
                   field->name, field->offset, field->default_value,
                   field_values(field), field->description);
        }
    }
}

/* Encode explicitly so the generator uses the same file format on any host. */
static void set_bytes(unsigned char *header, size_t offset, size_t width, uint64_t value)
{
    for (size_t index = 0; index < width; ++index)
        header[offset + index] = (unsigned char)(value >> (index * 8));
}

static bool named_value(enum FieldKind kind, const char *value, int64_t *number)
{
    if (kind == FLAG) {
        if (!strcmp(value, "on") || !strcmp(value, "true") || !strcmp(value, "yes")) {
            *number = 1;
            return true;
        }
        if (!strcmp(value, "off") || !strcmp(value, "false") || !strcmp(value, "no")) {
            *number = 0;
            return true;
        }
    }
    if (kind == DIALECT) {
        if (!strcmp(value, "c")) {
            *number = 0;
            return true;
        }
        if (!strcmp(value, "c++") || !strcmp(value, "cxx")) {
            *number = 1;
            return true;
        }
    }
    if (kind == MEMBER_MODEL) {
        static const char *const names[] = {"infer", "single", "multiple", "virtual"};
        for (size_t i = 0; i < sizeof(names) / sizeof(names[0]); ++i) {
            if (!strcmp(value, names[i])) {
                *number = (int64_t)i + 1;
                return true;
            }
        }
    }
    return false;
}

static bool field_value(const struct Field *field, const char *text, int64_t *number)
{
    if (named_value(field->kind, text, number))
        return true;
    char *end;
    errno = 0;
    int64_t value = strtoimax(text, &end, 0);
    if (errno == ERANGE || end == text || *end)
        return false;

    unsigned int bits = (unsigned int)(field->width * 8);
    int64_t minimum = 0;
    int64_t maximum = (INT64_C(1) << bits) - 1;
    if (field->kind == SIGNED) {
        minimum = -(INT64_C(1) << (bits - 1));
        maximum = -minimum - 1;
    }
    if (field->kind == DIALECT)
        maximum = 1;
    if (field->kind == MEMBER_MODEL) {
        minimum = 1;
        maximum = 4;
    }
    if (value < minimum || value > maximum)
        return false;
    *number = value;
    return true;
}

static bool set_field(struct Profile *profile, const char *assignment)
{
    const char *equals = strchr(assignment, '=');
    if (!equals || equals == assignment || !equals[1]) {
        fprintf(stderr, "ccm1q-options: expected FIELD=VALUE, got '%s'\n", assignment);
        return false;
    }

    size_t name_length = (size_t)(equals - assignment);
    for (size_t i = 0; i < sizeof(fields) / sizeof(fields[0]); ++i) {
        const struct Field *field = &fields[i];
        if (strlen(field->name) != name_length || memcmp(field->name, assignment, name_length))
            continue;

        int64_t value;
        if (!field_value(field, equals + 1, &value)) {
            fprintf(stderr, "ccm1q-options: invalid value '%s' for %s (%s)\n",
                    equals + 1, field->name, field_values(field));
            return false;
        }
        set_bytes(profile->header, field->offset, field->width, (uint64_t)value);
        return true;
    }

    fprintf(stderr, "ccm1q-options: unknown field '%.*s' (see --list)\n",
            (int)name_length, assignment);
    return false;
}

struct RecordKind {
    const char *option;
    char letter;
    size_t maximum_count;
};

static const struct RecordKind record_kinds[] = {
    {"--section", 'L', 0},
    {"--memory", 'M', 0},
    {"--reserve", 'r', REGISTER_RESERVATION_LIMIT},
    {"--header-line", 'a', ASSEMBLY_HEADER_LINE_LIMIT},
};

static bool add_record(struct Profile *profile, const char *option, const char *value)
{
    for (size_t i = 0; i < sizeof(record_kinds) / sizeof(record_kinds[0]); ++i) {
        const struct RecordKind *kind = &record_kinds[i];
        if (strcmp(option, kind->option))
            continue;

        const char *equals = strchr(value, '=');
        if (!*value || (kind->letter == 'L' && (!equals || equals == value || !equals[1]))) {
            fprintf(stderr, "ccm1q-options: invalid argument '%s' for %s\n", value, option);
            return false;
        }
        if (kind->maximum_count) {
            size_t count = 0;
            for (size_t entry = 0; entry < profile->record_count; ++entry)
                count += profile->records[entry].letter == kind->letter;
            if (count == kind->maximum_count) {
                fprintf(stderr, "ccm1q-options: %s supports at most %zu records\n",
                        option, kind->maximum_count);
                return false;
            }
        }

        profile->records[profile->record_count++] = (struct Record){kind->letter, value};
        return true;
    }
    fprintf(stderr, "ccm1q-options: unknown option '%s' (see --help)\n", option);
    return false;
}

static bool parse_arguments(struct Profile *profile, int argc, char **argv)
{
    for (int i = 1; i < argc; ++i) {
        const char *option = argv[i];
        if (!strcmp(option, "--home-frames") || !strcmp(option, "--no-home-frames")) {
            profile->home_frames = !strcmp(option, "--home-frames");
            continue;
        }
        if (i + 1 == argc) {
            fprintf(stderr, "ccm1q-options: missing value after '%s' (see --help)\n", option);
            return false;
        }

        const char *value = argv[++i];
        if (!strcmp(option, "-o") || !strcmp(option, "--output")) {
            if (!*value) {
                fputs("ccm1q-options: output filename cannot be empty\n", stderr);
                return false;
            }
            profile->output = value;
        } else if (!strcmp(option, "--assembly")) {
            profile->assembly = value;
        } else if (!strcmp(option, "--listing")) {
            profile->listing = value;
        } else if (!strcmp(option, "--target")) {
            profile->target = value;
        } else if (!strcmp(option, "--set")) {
            if (!set_field(profile, value))
                return false;
        } else if (!add_record(profile, option, value)) {
            return false;
        }
    }
    return true;
}

static bool write_string(FILE *stream, const char *value)
{
    size_t length = strlen(value) + 1;
    return fwrite(value, 1, length, stream) == length;
}

static bool write_profile(FILE *stream, const struct Profile *profile)
{
    if (fwrite(profile->header, 1, sizeof(profile->header), stream) != sizeof(profile->header)
        || !write_string(stream, profile->assembly)
        || !write_string(stream, profile->listing)
        || !write_string(stream, profile->target))
        return false;

    if (profile->home_frames && (fputc('l', stream) == EOF || fputc(0, stream) == EOF))
        return false;

    for (size_t i = 0; i < profile->record_count; ++i) {
        const struct Record *record = &profile->records[i];
        if (fputc(record->letter, stream) == EOF || !write_string(stream, record->value))
            return false;
    }

    return fputc(0, stream) != EOF;
}

static bool save_profile(const struct Profile *profile)
{
    if (!strcmp(profile->output, "-")) {
        if (write_profile(stdout, profile) && fflush(stdout) == 0)
            return true;
        perror("ccm1q-options: stdout");
        return false;
    }

    static const char suffix[] = ".XXXXXX";
    size_t path_length = strlen(profile->output);
    char *temporary = malloc(path_length + sizeof(suffix));
    if (!temporary) {
        perror("ccm1q-options: cannot allocate output path");
        return false;
    }
    memcpy(temporary, profile->output, path_length);
    memcpy(temporary + path_length, suffix, sizeof(suffix));

    int descriptor = mkstemp(temporary);
    bool okay = descriptor >= 0;
    if (okay) {
        FILE *stream = fdopen(descriptor, "wb");
        if (stream) {
            okay = write_profile(stream, profile);
            if (fclose(stream) != 0)
                okay = false;
        } else {
            int error = errno;
            close(descriptor);
            errno = error;
            okay = false;
        }
        if (okay)
            okay = rename(temporary, profile->output) == 0;
        if (!okay) {
            int error = errno;
            unlink(temporary);
            errno = error;
        }
    }
    if (!okay)
        fprintf(stderr, "ccm1q-options: %s: %s\n", profile->output, strerror(errno));
    free(temporary);
    return okay;
}

int main(int argc, char **argv)
{
    if (argc == 2 && (!strcmp(argv[1], "-h") || !strcmp(argv[1], "--help"))) {
        usage(stdout);
        return EXIT_SUCCESS;
    }
    if (argc == 2 && (!strcmp(argv[1], "--list") || !strcmp(argv[1], "--reference"))) {
        list_fields(!strcmp(argv[1], "--reference"));
        return fflush(stdout) == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
    }
    struct Profile profile = {
        .output = "options.bin",
        .assembly = "compiler.s",
        .listing = "",
        .target = "32",
        .home_frames = true,
        .records = calloc((size_t)argc, sizeof(*profile.records)),
    };
    if (!profile.records) {
        perror("ccm1q-options: cannot allocate record storage");
        return EXIT_FAILURE;
    }

    for (size_t i = 0; i < sizeof(fields) / sizeof(fields[0]); ++i) {
        const struct Field *field = &fields[i];
        set_bytes(profile.header, field->offset, field->width, (uint64_t)field->default_value);
    }
    /* The default profile retains these two reserved target bytes. */
    static const unsigned char reserved_target_default[] = {2, 8};
    memcpy(profile.header + offsetof(OptionsFileHeader, reserved_target_options),
           reserved_target_default, sizeof(reserved_target_default));
    set_bytes(profile.header, offsetof(OptionsFileHeader, signature),
              sizeof(((OptionsFileHeader *)0)->signature), OPTIONS_FILE_SIGNATURE);

    bool okay = parse_arguments(&profile, argc, argv) && save_profile(&profile);
    free(profile.records);
    return okay ? EXIT_SUCCESS : EXIT_FAILURE;
}
