/* JSON Lines copy of the emitted assembly. */
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

static int trace_fd = -2;
static unsigned long line_sequence;
static const void *assembly_stream;
static char assembly_line[8192];
static size_t assembly_length;
static int assembly_overflow;

int ccm_trace_enabled(void)
{
    if (trace_fd == -2) {
        const char *path = getenv("CCM1Q_TRACE_PATH");
        trace_fd = path && *path ? open(path, O_CREAT | O_TRUNC | O_WRONLY, 0644) : -1;
    }
    return trace_fd >= 0;
}

/* Return the number of source bytes represented in the JSON string. */
static size_t escape_text(char *destination, size_t capacity,
                          const char *source, size_t length)
{
    size_t i = 0;
    size_t written = 0;
    for (; i < length && written + 7 < capacity; ++i) {
        unsigned char byte = (unsigned char)source[i];
        if (byte == '"' || byte == '\\') {
            destination[written++] = '\\';
            destination[written++] = byte;
        } else if (byte == '\t') {
            destination[written++] = '\\';
            destination[written++] = 't';
        } else if (byte < 32 || byte >= 127) {
            int encoded = snprintf(destination + written, capacity - written,
                                   "\\u%04x", (unsigned)byte);
            written += (size_t)encoded;
        } else {
            destination[written++] = byte;
        }
    }
    destination[written] = 0;
    return i;
}

static void record_assembly_line(void)
{
    char escaped[10500];
    char event[12288];
    size_t consumed = escape_text(escaped, sizeof(escaped), assembly_line, assembly_length);
    int length = snprintf(event, sizeof(event),
        "{\"seq\":%lu,\"event\":\"asm_line\",\"function\":\"%s\",\"line\":0,"
        "\"text\":\"%s\",\"truncated\":%s}\n",
        ++line_sequence, __func__, escaped,
        assembly_overflow || consumed < assembly_length ? "true" : "false");
    if (length > 0 && (size_t)length < sizeof(event))
        (void)write(trace_fd, event, (size_t)length);
    assembly_length = 0;
    assembly_overflow = 0;
}

void ccm_trace_set_asm_stream(const void *stream)
{
    assembly_stream = stream;
}

void ccm_trace_asm_char(const void *stream, int character)
{
    if (!stream || stream != assembly_stream)
        return;
    if (character == '\n') {
        record_assembly_line();
    } else if (assembly_length < sizeof(assembly_line)) {
        assembly_line[assembly_length++] = (char)character;
    } else {
        assembly_overflow = 1;
    }
}

void ccm_trace_asm_close(const void *stream)
{
    if (stream == assembly_stream) {
        if (assembly_length)
            record_assembly_line();
        assembly_stream = NULL;
    }
}
