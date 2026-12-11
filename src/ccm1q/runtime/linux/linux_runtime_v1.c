/* Private ILP32 compatibility candidate. Corpus qualification is mandatory.
 * Recovered C sees Win32 FILE storage; only this layer uses glibc FILE. */
#define _GNU_SOURCE
/* Query host metadata and time past 2038 before narrowing to the CRT ABI. */
#define _FILE_OFFSET_BITS 64
#define _TIME_BITS 64
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <ctype.h>
#include <stdarg.h>
#include <stdint.h>
#include <signal.h>
#include <unistd.h>
#include <errno.h>
#include <dirent.h>
#include <stddef.h>
#include <fpu_control.h>
#include <malloc.h>
#include <fcntl.h>
#include <limits.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <sys/uio.h>
#include <sys/wait.h>
#include <spawn.h>
#include <iconv.h>
#include <poll.h>
#include <termios.h>
#include <sys/stat.h>
#include <search.h>
#include <time.h>
#include "linux_console_tables.h"
#include "linux_seh_abi.h"
#include "linux_time32_abi.h"

typedef struct {
 char *ptr; int cnt; char *base; int flag, file, charbuf, bufsiz; char *tmpfname;
} WinFile;
_Static_assert(sizeof(WinFile)==32 && sizeof(void*)==4,"Win32 storage required");
enum {
    CRT_STREAM_READ = 0x1,
    CRT_STREAM_WRITE = 0x2,
    CRT_STREAM_UNBUFFERED = 0x4,
    CRT_STREAM_OWN_BUFFER = 0x8,
    CRT_STREAM_EOF = 0x10,
    CRT_STREAM_ERROR = 0x20,
    CRT_STREAM_STRING = 0x40,
    CRT_STREAM_UPDATE = 0x80,
    CRT_STREAM_USER_BUFFER = 0x100,
    CRT_STREAM_BUFFER_FIXED = 0x400,
    CRT_STREAM_FORMAT_BUFFER = 0x1000,
    CRT_STREAM_TEXT_EOF = 0x2000,
    CRT_STREAM_COMMIT = 0x4000,

    CRT_STREAM_DIRECTION = CRT_STREAM_READ | CRT_STREAM_WRITE,
    CRT_STREAM_OPEN = CRT_STREAM_DIRECTION | CRT_STREAM_UPDATE,
    CRT_STREAM_BUFFER = CRT_STREAM_OWN_BUFFER | CRT_STREAM_USER_BUFFER,
    CRT_STREAM_BUFFER_STATE = CRT_STREAM_BUFFER | CRT_STREAM_UNBUFFERED,
};
enum { CRT_DESCRIPTOR_BLOCK = 32, CRT_DESCRIPTOR_LIMIT = 2048, CRT_INITIAL_STREAMS = 20, CRT_STREAM_LIMIT = 512 };
enum { CRT_BINARY_MODE = 0x8000, CRT_TEXT_MODE = 0x4000 };
typedef struct OpenFile OpenFile;
typedef struct {
    int host_fd;
    OpenFile *file;
    unsigned char text, eof_marker, first_raw_lf, device, pipe;
    unsigned char append, has_lookahead, lookahead;
} CrtDescriptor;

static CrtDescriptor descriptors[CRT_DESCRIPTOR_LIMIT];
extern unsigned int descriptor_limit __asm__("ccm_4441545f3030346265656430");
static uint32_t occupied_descriptors[CRT_DESCRIPTOR_LIMIT / CRT_DESCRIPTOR_BLOCK];
static uint64_t full_descriptor_blocks;
extern WinFile **windows_streams __asm__("ccm_4441545f3030346265656534");
extern size_t crt_stream_count __asm__("ccm_4441545f3030346266656630");

static void init_descriptor_input(CrtDescriptor *descriptor)
{
    struct stat status;
    if (fstat(descriptor->host_fd, &status) == 0) {
        descriptor->device = S_ISCHR(status.st_mode);
        descriptor->pipe = S_ISFIFO(status.st_mode) || S_ISSOCK(status.st_mode);
    }
}

static int valid_descriptor(int descriptor)
{
    unsigned int index = descriptor;
    return index < descriptor_limit &&
        (occupied_descriptors[index / CRT_DESCRIPTOR_BLOCK] &
         (UINT32_C(1) << (index % CRT_DESCRIPTOR_BLOCK)));
}

/* O(1) time and space. One mask selects the first block with a vacant slot. */
static void mark_descriptor_open(unsigned int index)
{
    unsigned int block = index / CRT_DESCRIPTOR_BLOCK;
    occupied_descriptors[block] |= UINT32_C(1) << (index % CRT_DESCRIPTOR_BLOCK);
    if (occupied_descriptors[block] == UINT32_MAX)
        full_descriptor_blocks |= UINT64_C(1) << block;
}

static void mark_descriptor_closed(unsigned int index)
{
    unsigned int block = index / CRT_DESCRIPTOR_BLOCK;
    occupied_descriptors[block] &= ~(UINT32_C(1) << (index % CRT_DESCRIPTOR_BLOCK));
    full_descriptor_blocks &= ~(UINT64_C(1) << block);
}

extern WinFile crt_initial_streams[CRT_INITIAL_STREAMS] __asm__("ccm_5054525f4441545f3030346236303830");
#define native_stdin  (crt_initial_streams[0])
#define native_stdout (crt_initial_streams[1])
#define native_stderr (crt_initial_streams[2])
extern int compiler_entry(int,const char **,const char **) __asm__("ccm_46554e5f3030343138323832");
extern int native_errno __asm__("ccm_4441545f3030346236353330");   /* (the MSVC runtime's errno, DAT_004b6530) */
extern int native_doserrno __asm__("ccm_4441545f3030346236353334"); /* Win32 error number */
extern int native_buffer_allocations __asm__("ccm_4441545f3030346236333030");
extern char *native_stdio_buffers[2] __asm__("ccm_4441545f3030346236626430");
/* Translate the errno values whose Win32 CRT numbers differ from glibc. */
static int msvc_errno(int host_errno)
{
    switch (host_errno) {
    case EDEADLK: return 36;
    case ENAMETOOLONG: return 38;
    case ENOLCK: return 39;
    case ENOSYS: return 40;
    case ENOTEMPTY: return 41;
    case EILSEQ: return 42;
    default: return host_errno;
    }
}
#ifdef CCM1Q_TRACE
static const WinFile *traced_assembly_stream;
static size_t traced_assembly_bytes;
extern int ccm_trace_enabled(void);
extern void ccm_trace_set_asm_stream(const void *);
extern void ccm_trace_asm_char(const void *, int);
extern void ccm_trace_asm_close(const void *);

/* The compiler passes its assembly output after choosing the file or stdout. */
void ccm_trace_register_assembly(const void *stream)
{
    if (stream == traced_assembly_stream || !ccm_trace_enabled())
        return;
    if (traced_assembly_stream)
        ccm_trace_asm_close(traced_assembly_stream);
    traced_assembly_stream = stream;
    traced_assembly_bytes = 0;
    ccm_trace_set_asm_stream(stream);
}
#endif

__attribute__((noreturn)) void ccm_trap(const char *name) {
 fprintf(stderr,"CCM_LINUX_TRAP:%s\n",name);fflush(stderr);_exit(125);
}
static const char *path(const char *s,char *buffer) {
 if (s[0]=='Z' && s[1]==':')s+=2;
 size_t n=strlen(s);if(n>=4096)ccm_trap("path-too-long");
 for(size_t i=0;i<=n;i++)buffer[i]=s[i]=='\\'?'/':s[i];return buffer;
}
int rt_sopen(const char *name, int flags, int sharing, ...);
int rt_close(int descriptor);

enum {
    CRT_OPEN_APPEND = 0x8,
    CRT_OPEN_RANDOM = 0x10,
    CRT_OPEN_SEQUENTIAL = 0x20,
    CRT_OPEN_DELETE = 0x40,
    CRT_OPEN_NOINHERIT = 0x80,
    CRT_OPEN_CREATE = 0x100,
    CRT_OPEN_TRUNCATE = 0x200,
    CRT_OPEN_EXCLUSIVE = 0x400,
    CRT_OPEN_SHORT_LIVED = 0x1000,
    CRT_SHARE_DENY_NONE = 0x40,
};

/* 0049b1d0 indexes FILE slots separately from the descriptor table. */
WinFile *rt_getstream(void)
{
    for (size_t i = 0; i < crt_stream_count; ++i) {
        WinFile *stream = windows_streams[i];
        if (stream && (stream->flag & CRT_STREAM_OPEN))
            continue;
        if (!stream) {
            stream = calloc(1, sizeof(*stream));
            if (!stream)
                return NULL;
            windows_streams[i] = stream;
        }
        stream->cnt = stream->flag = 0;
        stream->ptr = stream->base = stream->tmpfname = NULL;
        stream->file = -1;
        return stream;
    }
    return NULL;
}

/* 0049afc0 accepts the valid prefix of a mode. Duplicate or unrecognized
 * modifiers stop parsing. They leave the flags accumulated so far intact. */
WinFile *rt_openfile(const char *name, const char *mode, int sharing, WinFile *stream)
{
    extern int default_commit_mode __asm__("ccm_4441545f3030346236656530");
    int stream_flags = default_commit_mode;
    int flags;
    switch (*mode) {
    case 'r':
        flags = 0;
        stream_flags |= CRT_STREAM_READ;
        break;
    case 'w':
        flags = 1 | CRT_OPEN_CREATE | CRT_OPEN_TRUNCATE;
        stream_flags |= CRT_STREAM_WRITE;
        break;
    case 'a':
        flags = 1 | CRT_OPEN_CREATE | CRT_OPEN_APPEND;
        stream_flags |= CRT_STREAM_WRITE;
        break;
    default:
        return NULL;
    }

    int commit_explicit = 0;
    for (const char *modifier = mode + 1; *modifier; ++modifier) {
        int added;
        switch (*modifier) {
        case '+':
            if (flags & 2)
                goto parsed;
            flags = (flags & ~3) | 2;
            stream_flags = (stream_flags & ~CRT_STREAM_DIRECTION) | CRT_STREAM_UPDATE;
            continue;
        case 'c':
        case 'n':
            if (commit_explicit)
                goto parsed;
            commit_explicit = 1;
            stream_flags &= ~CRT_STREAM_COMMIT;
            if (*modifier == 'c')
                stream_flags |= CRT_STREAM_COMMIT;
            continue;
        case 'b':
        case 't':
            if (flags & (CRT_BINARY_MODE | CRT_TEXT_MODE))
                goto parsed;
            added = *modifier == 'b' ? CRT_BINARY_MODE : CRT_TEXT_MODE;
            break;
        case 'R':
        case 'S':
            if (flags & (CRT_OPEN_RANDOM | CRT_OPEN_SEQUENTIAL))
                goto parsed;
            added = *modifier == 'R' ? CRT_OPEN_RANDOM : CRT_OPEN_SEQUENTIAL;
            break;
        case 'D': added = CRT_OPEN_DELETE; break;
        case 'T': added = CRT_OPEN_SHORT_LIVED; break;
        default: goto parsed;
        }
        if (flags & added)
            goto parsed;
        flags |= added;
    }

parsed:;
    int descriptor = rt_sopen(name, flags, sharing, 0644);
    if (descriptor < 0)
        return NULL;

    ++native_buffer_allocations;
    stream->flag = stream_flags;
    stream->cnt = 0;
    stream->ptr = stream->base = stream->tmpfname = NULL;
    stream->file = descriptor;

    return stream;
}

/* 004976f0 takes a FILE slot before opening the descriptor. */
WinFile *rt_fsopen(const char *name, const char *mode, int sharing)
{
    WinFile *stream = rt_getstream();
    return stream ? rt_openfile(name, mode, sharing, stream) : NULL;
}

WinFile *rt_fopen(const char *name, const char *mode)
{
    return rt_fsopen(name, mode, CRT_SHARE_DENY_NONE);
}
int rt_read(int descriptor, void *buffer, unsigned int size);
int32_t rt_lseek(int descriptor, int32_t offset, int origin);

/* 0049af40 allocates a 4096-byte stream buffer, with an in-structure
 * two-byte fallback when allocating the ordinary buffer fails. */
char *rt_getbuf(WinFile *stream)
{
    ++native_buffer_allocations;
    stream->base = malloc(4096);
    if (stream->base) {
        stream->flag |= CRT_STREAM_OWN_BUFFER;
        stream->bufsiz = 4096;
    } else {
        stream->flag |= CRT_STREAM_UNBUFFERED;
        stream->base = (char *)&stream->charbuf;
        stream->bufsiz = 2;
    }
    stream->ptr = stream->base;
    stream->cnt = 0;
    return stream->base;
}

int rt_filbuf(WinFile *stream)
{
    if (!(stream->flag & CRT_STREAM_OPEN) || (stream->flag & CRT_STREAM_STRING))
        return EOF;
    if (stream->flag & CRT_STREAM_WRITE) {
        stream->flag |= CRT_STREAM_ERROR;
        return EOF;
    }

    stream->flag |= CRT_STREAM_READ;
    if (stream->flag & CRT_STREAM_BUFFER_STATE)
        stream->ptr = stream->base;
    else
        rt_getbuf(stream);
    int descriptor = stream->file;
    int received = rt_read(descriptor, stream->base, stream->bufsiz);
    if (received <= 0) {
        stream->cnt = 0;
        stream->flag |= received == 0 ? CRT_STREAM_EOF : CRT_STREAM_ERROR;
        return EOF;
    }

    if (!(stream->flag & (CRT_STREAM_UPDATE | CRT_STREAM_WRITE)) && descriptors[descriptor].text && descriptors[descriptor].eof_marker)
        stream->flag |= CRT_STREAM_TEXT_EOF;
    if (stream->bufsiz == 512 && (stream->flag & CRT_STREAM_OWN_BUFFER) && !(stream->flag & CRT_STREAM_BUFFER_FIXED))
        stream->bufsiz = 4096;
    stream->cnt = received - 1;
    return (unsigned char)*stream->ptr++;
}
/* Match the compiler's inlined count test before refilling the Win32 stream. */
int rt_fgetc(WinFile *stream)
{
    if (--stream->cnt < 0)
        return rt_filbuf(stream);
    return (unsigned char)*stream->ptr++;
}
int rt_write(int descriptor, const void *buffer, unsigned int size);

/* The recovered compiler also writes through inlined putc. Include those
 * bytes when the next character, flush, or close makes the cursor visible. */
static void trace_buffer_until(const WinFile *stream, const char *end)
{
#ifdef CCM1Q_TRACE
    if (stream == traced_assembly_stream && stream->base &&
        end >= stream->base) {
        size_t used = end - stream->base;
        while (traced_assembly_bytes < used)
            ccm_trace_asm_char(stream, (unsigned char)stream->base[traced_assembly_bytes++]);
    }
#else
    (void)stream;
    (void)end;
#endif
}

static void reset_assembly_trace_cursor(const WinFile *stream)
{
#ifdef CCM1Q_TRACE
    if (stream == traced_assembly_stream)
        traced_assembly_bytes = 0;
#else
    (void)stream;
#endif
}

static int write_stream_bytes(WinFile *stream, const unsigned char *data, unsigned int size)
{
    int written = rt_write(stream->file, data, size);
#ifdef CCM1Q_TRACE
    if (stream == traced_assembly_stream)
        for (int i = 0; i < written; ++i)
            ccm_trace_asm_char(stream, data[i]);
#endif
    return written;
}

int rt_flsbuf(int c, WinFile *stream)
{
    unsigned char byte = c;
    if (!(stream->flag & (CRT_STREAM_UPDATE | CRT_STREAM_WRITE)) || (stream->flag & CRT_STREAM_STRING)) {
        stream->flag |= CRT_STREAM_ERROR;
        return EOF;
    }
    if (stream->flag & CRT_STREAM_READ) {
        stream->cnt = 0;
        if (!(stream->flag & CRT_STREAM_EOF)) {
            stream->flag |= CRT_STREAM_ERROR;
            return EOF;
        }
        stream->ptr = stream->base;
        stream->flag &= ~CRT_STREAM_READ;
    }
    stream->flag = (stream->flag | CRT_STREAM_WRITE) & ~CRT_STREAM_EOF;
    stream->cnt = 0;
    if (!(stream->flag & CRT_STREAM_BUFFER_STATE) &&
        ((stream != &native_stdout && stream != &native_stderr) ||
         !isatty(descriptors[stream->file].host_fd)))
        rt_getbuf(stream);

    if (stream->flag & CRT_STREAM_BUFFER) {
        int pending = stream->ptr - stream->base;
        trace_buffer_until(stream, stream->ptr);
        reset_assembly_trace_cursor(stream);
        stream->ptr = stream->base + 1;
        stream->cnt = stream->bufsiz - 1;
        int written = 0;
        if (pending > 0)
            written = rt_write(stream->file, stream->base, pending);
        else if (descriptors[stream->file].append)
            rt_lseek(stream->file, 0, SEEK_END);
        *stream->base = byte;
        trace_buffer_until(stream, stream->ptr);
        if (written == pending)
            return byte;
    } else if (write_stream_bytes(stream, &byte, 1) == 1) {
        return byte;
    }
    stream->flag |= CRT_STREAM_ERROR;
    return EOF;
}

int rt_fputc(int c, WinFile *stream)
{
    if (--stream->cnt < 0)
        return rt_flsbuf(c, stream);
    unsigned char byte = c;
    *stream->ptr++ = byte;
    trace_buffer_until(stream, stream->ptr);
    return byte;
}

/* A formatting write may put any byte into a FILE, including NUL.
 * The count is shared with the formatter and becomes -1 on failure. */
int *rt_write_format_character(int character, WinFile *stream, int *written)
{
    if (rt_fputc(character, stream) == EOF)
        *written = -1;
    else
        *written = (int)((unsigned int)*written + 1);
    return written;
}

uintptr_t rt_write_format_padding(int character, int length, WinFile *stream, int *written)
{
    for (; length > 0; --length) {
        rt_write_format_character(character, stream, written);
        if (*written == -1)
            return (uintptr_t)written;
    }
    return (uintptr_t)length;
}

uintptr_t rt_write_format_string(const char *text, int length, WinFile *stream, int *written)
{
    for (; length > 0; --length, ++text) {
        rt_write_format_character((unsigned char)*text, stream, written);
        if (*written == -1)
            return (uintptr_t)written;
    }
    return (uintptr_t)length;
}

size_t rt_fread(void *p,size_t size,size_t count,WinFile *s){
 if(size && count>SIZE_MAX/size)return 0;size_t bytes=size*count,n=0;int c;
 for(;n<bytes && (c=rt_fgetc(s))!=EOF;n++)((unsigned char*)p)[n]=(unsigned char)c;
 return size?n/size:0;
}
void rt_dos_map_error(unsigned int dos_error);

static void report_descriptor_error(int error)
{
    switch (error) {
    case ENOSPC:
    case EFBIG:
        rt_dos_map_error(112);
        break;
    case EPIPE:
        rt_dos_map_error(109);
        break;
    case EBADF:
    case EACCES:
    case EPERM:
        native_errno = msvc_errno(EBADF);
        native_doserrno = 5;
        break;
    default:
        rt_dos_map_error(87);
        break;
    }
}

/* 0049ac50. Text mode sends up to 1025 translated bytes per host write. */
int rt_write(int descriptor, const void *buffer, unsigned int size)
{
    if (!valid_descriptor(descriptor)) {
        native_errno = msvc_errno(EBADF);
        native_doserrno = 0;
        return -1;
    }
    if (!size)
        return 0;

    int host_fd = descriptors[descriptor].host_fd;
    size_t written = 0, inserted = 0;
    int error = 0;
    if (!descriptors[descriptor].text) {
        ssize_t result = write(host_fd, buffer, size);
        if (result < 0)
            error = errno;
        else
            written = result;
    } else {
        const unsigned char *input = buffer;
        size_t used = 0;
        while (used < size) {
            unsigned char translated[1025];
            size_t length = 0;
            do {
                unsigned char byte = input[used++];
                if (byte == '\n') {
                    translated[length++] = '\r';
                    ++inserted;
                }
                translated[length++] = byte;
            } while (used < size && length < 1024);
            ssize_t result = write(host_fd, translated, length);
            if (result < 0) {
                error = errno;
                break;
            }
            written += result;
            if ((size_t)result < length)
                break;
        }
    }

    if (written)
        return (int)(written - inserted);
    if (error) {
        report_descriptor_error(error);
    } else {
        struct stat status;
        if (*(const unsigned char *)buffer == 26 &&
            fstat(host_fd, &status) == 0 && S_ISCHR(status.st_mode))
            return 0;
        native_errno = msvc_errno(ENOSPC);
        native_doserrno = 0;
    }
    return -1;
}

/* The equivalent of the Win32 handle in this runtime is its host descriptor. */
intptr_t rt_get_osfhandle(int descriptor)
{
    if (valid_descriptor(descriptor))
        return descriptors[descriptor].host_fd;
    native_errno = msvc_errno(EBADF);
    native_doserrno = 0;
    return -1;
}

int32_t rt_lseek(int descriptor, int32_t offset, int origin)
{
    int host_fd = rt_get_osfhandle(descriptor);
    if (host_fd == -1) {
        native_errno = msvc_errno(EBADF);
        return -1;
    }
    if (origin != SEEK_SET && origin != SEEK_CUR && origin != SEEK_END) {
        rt_dos_map_error(87);
        return -1;
    }

    off_t device_base = 0;
    if (descriptors[descriptor].device && origin != SEEK_SET) {
        if (origin == SEEK_CUR) {
            device_base = lseek(host_fd, 0, SEEK_CUR);
        } else {
            struct stat status;
            device_base = fstat(host_fd, &status) == 0 ? status.st_size : -1;
        }
    }
    off_t position = lseek(host_fd, offset, origin);
    if (position == (off_t)-1) {
        rt_dos_map_error(errno == EINVAL ? 131 : 87);
        return -1;
    }
    /* Wine returns the requested position for seekable character devices
     * whose host driver reports zero for every successful seek. */
    if (!position && descriptors[descriptor].device && !device_base) {
        if (offset < 0) {
            rt_dos_map_error(131);
            return -1;
        }
        position = offset;
    }
    descriptors[descriptor].eof_marker = 0;
    return (int32_t)(uint32_t)position;
}

int rt_setmode(int descriptor, int mode)
{
    if (!valid_descriptor(descriptor)) {
        native_errno = msvc_errno(EBADF);
        return -1;
    }
    if (mode != CRT_BINARY_MODE && mode != CRT_TEXT_MODE) {
        native_errno = msvc_errno(EINVAL);
        return -1;
    }
    int previous = descriptors[descriptor].text ? CRT_TEXT_MODE : CRT_BINARY_MODE;
    descriptors[descriptor].text = mode == CRT_TEXT_MODE;
    return previous;
}

/* 0049b3e0. Translate the bytes already read, including the CR lookahead
 * that may move the descriptor or be retained for a pipe or device. */
int rt_read(int descriptor, void *buffer, unsigned int size)
{
    int host_fd = rt_get_osfhandle(descriptor);
    if (host_fd == -1)
        return -1;
    CrtDescriptor *state = &descriptors[descriptor];
    if (!size || state->eof_marker)
        return 0;

    unsigned char *data = buffer;
    size_t initial = 0;
    if (state->has_lookahead) {
        data[initial++] = state->lookahead;
        state->has_lookahead = 0;
    }
    ssize_t received = read(host_fd, data + initial, size - initial);
    if (received < 0) {
        if (errno == EPIPE)
            return 0;
        report_descriptor_error(errno);
        return -1;
    }

    size_t total = initial + (size_t)received;
    if (!descriptors[descriptor].text)
        return (int)total;

    state->first_raw_lf = received && *data == '\n';
    size_t output = 0;
    for (size_t input = 0; input < total; ++input) {
        unsigned char byte = data[input];
        if (byte == 26) {
            if (!state->device)
                state->eof_marker = 1;
            break;
        }
        if (byte == '\r') {
            if (input + 1 < total) {
                if (data[input + 1] == '\n') {
                    ++input;
                    byte = '\n';
                }
            } else {
                unsigned char next;
                if (read(host_fd, &next, 1) == 1) {
                    if (state->pipe || state->device) {
                        if (next == '\n') {
                            byte = '\n';
                        } else {
                            state->lookahead = next;
                            state->has_lookahead = 1;
                        }
                    } else if (output == 0 && next == '\n') {
                        byte = '\n';
                    } else {
                        rt_lseek(descriptor, -1, SEEK_CUR);
                        if (next == '\n')
                            continue;
                    }
                }
            }
        }
        data[output++] = byte;
    }
    return (int)output;
}

/* 0049e2e0. Preserve the cursor and use binary writes to extend with zeros. */
int rt_chsize(int descriptor, int32_t size)
{
    if (!valid_descriptor(descriptor)) {
        native_errno = msvc_errno(EBADF);
        return -1;
    }

    int32_t saved = rt_lseek(descriptor, 0, SEEK_CUR);
    if (saved == -1)
        return -1;
    int32_t end = rt_lseek(descriptor, 0, SEEK_END);
    if (end == -1)
        return -1;

    int result = 0;
    int32_t difference = (int32_t)((uint32_t)size - (uint32_t)end);
    if (difference > 0) {
        static const unsigned char zeros[4096];
        int mode = rt_setmode(descriptor, CRT_BINARY_MODE);
        while (difference > 0) {
            unsigned int count = difference < (int)sizeof(zeros) ? (unsigned int)difference : sizeof(zeros);
            int sent = rt_write(descriptor, zeros, count);
            if (sent <= 0) {
                if (native_doserrno == 5)
                    native_errno = msvc_errno(EACCES);
                result = -1;
                break;
            }
            difference -= sent;
        }
        rt_setmode(descriptor, mode);
    } else if (difference < 0) {
        rt_lseek(descriptor, size, SEEK_SET);
        int host_fd = descriptors[descriptor].host_fd;
        off_t truncate_at = lseek(host_fd, 0, SEEK_CUR);
        if (truncate_at < 0 || ftruncate(host_fd, truncate_at) != 0) {
            native_errno = msvc_errno(EACCES);
            native_doserrno = errno == EACCES || errno == EPERM ? 5 : 87;
            result = -1;
        }
    }
    rt_lseek(descriptor, saved, SEEK_SET);
    return result;
}

/* 00497f50. Reset the CRT cursor after attempting to send pending output. */
int rt_flush(WinFile *stream)
{
    int result = 0;
    if ((stream->flag & CRT_STREAM_DIRECTION) == CRT_STREAM_WRITE && (stream->flag & CRT_STREAM_BUFFER)) {
        int pending = stream->ptr - stream->base;
        if (pending > 0) {
            trace_buffer_until(stream, stream->ptr);
            if (rt_write(stream->file, stream->base, pending) == pending) {
                if (stream->flag & CRT_STREAM_UPDATE)
                    stream->flag &= ~CRT_STREAM_WRITE;
            } else {
                stream->flag |= CRT_STREAM_ERROR;
                result = -1;
            }
        }
    }
    reset_assembly_trace_cursor(stream);
    stream->ptr = stream->base;
    stream->cnt = 0;
    return result;
}

size_t rt_fwrite(const void *buffer, size_t size, size_t count, WinFile *stream)
{
    if (!size || !count || count > SIZE_MAX / size)
        return 0;

    const unsigned char *input = buffer;
    size_t written = 0, bytes = size * count;
    size_t block_size = stream->flag & CRT_STREAM_BUFFER_STATE ? (size_t)stream->bufsiz : 4096;
    while (written < bytes) {
        size_t left = bytes - written;
        if ((stream->flag & CRT_STREAM_BUFFER) && stream->cnt > 0) {
            size_t available = stream->cnt;
            if (available > left)
                available = left;
            memcpy(stream->ptr, input + written, available);
            stream->ptr += available;
            stream->cnt -= available;
            trace_buffer_until(stream, stream->ptr);
            written += available;
        } else if (left >= block_size) {
            if ((stream->flag & CRT_STREAM_BUFFER) && rt_flush(stream))
                break;
            size_t direct = block_size ? left - left % block_size : left;
            int sent = write_stream_bytes(stream, input + written, direct);
            if (sent > 0)
                written += sent;
            if (sent < 0 || (size_t)sent < direct) {
                stream->flag |= CRT_STREAM_ERROR;
                break;
            }
        } else {
            if (rt_flsbuf(input[written], stream) == EOF)
                break;
            ++written;
            block_size = stream->bufsiz > 0 ? (size_t)stream->bufsiz : 1;
        }
    }
    return written / size;
}
/* The MSVC CRT temporarily buffers its standard device output. Each
 * stream retains its buffer allocation for the next operation. */
int rt_start_stdio_buffer(WinFile *stream)
{
    enum { TEMPORARY_BUFFER_SIZE = 4096 };
    int descriptor = stream->file;
    if (!valid_descriptor(descriptor) || !descriptors[descriptor].device)
        return 0;
    if (stream != &native_stdout && stream != &native_stderr)
        return 0;

    ++native_buffer_allocations;
    if (stream->flag & CRT_STREAM_BUFFER_STATE)
        return 0;

    char **buffer = &native_stdio_buffers[stream == &native_stderr];
    if (!*buffer) {
        *buffer = malloc(TEMPORARY_BUFFER_SIZE);
        if (!*buffer)
            return 0;
    }
    stream->base = stream->ptr = *buffer;
    stream->bufsiz = stream->cnt = TEMPORARY_BUFFER_SIZE;
    stream->flag |= CRT_STREAM_FORMAT_BUFFER | CRT_STREAM_USER_BUFFER | CRT_STREAM_WRITE;
    return 1;
}

void rt_finish_stdio_buffer(int release, WinFile *stream)
{
    if (!(stream->flag & CRT_STREAM_FORMAT_BUFFER))
        return;

    rt_flush(stream);
    if (release) {
        stream->flag &= ~(CRT_STREAM_FORMAT_BUFFER | CRT_STREAM_USER_BUFFER);
        stream->bufsiz = 0;
        stream->ptr = stream->base = NULL;
    }
}

int rt_fputs(const char *text, WinFile *stream)
{
    size_t length = strlen(text);
    int temporary = rt_start_stdio_buffer(stream);
    size_t written = rt_fwrite(text, 1, length, stream);
    rt_finish_stdio_buffer(temporary, stream);
    return written == length ? 0 : EOF;
}

/* Retain the newline and reserve one byte for the terminator. This CRT
 * returns NULL when it consumed no characters, including with capacity 1. */
char *rt_fgets(char *buffer, int capacity, WinFile *stream)
{
    int length = 0;
    int character;
    while (length < capacity - 1 && (character = rt_fgetc(stream)) != EOF) {
        buffer[length++] = (char)character;
        if (character == '\n')
            break;
    }
    if (!length)
        return NULL;
    buffer[length] = 0;
    return buffer;
}
/* 00497d20 puts the byte back into the FILE buffer that inline getc sees. */
int rt_ungetc(int c, WinFile *stream)
{
    if (c == EOF)
        return EOF;
    if (!(stream->flag & CRT_STREAM_READ) &&
        (!(stream->flag & CRT_STREAM_UPDATE) || (stream->flag & CRT_STREAM_WRITE)))
        return EOF;

    if (!stream->base)
        rt_getbuf(stream);
    if (stream->ptr == stream->base) {
        if (stream->cnt)
            return EOF;
        ++stream->ptr;
    }

    unsigned char byte = c;
    if (stream->flag & CRT_STREAM_STRING) {
        if ((unsigned char)stream->ptr[-1] != byte)
            return EOF;
        --stream->ptr;
    } else {
        *--stream->ptr = byte;
    }
    ++stream->cnt;
    stream->flag = (stream->flag & ~CRT_STREAM_EOF) | CRT_STREAM_READ;
    return byte;
}
int rt_fflush(WinFile *stream);

/* 0049b700. The CRT returns EBADF for both invalid descriptors and
 * host flush failures, with the Win32 code only for the latter. */
int rt_commit(int descriptor)
{
    if (!valid_descriptor(descriptor)) {
        native_errno = msvc_errno(EBADF);
        return -1;
    }

    int host_fd = descriptors[descriptor].host_fd;
    int flags = fcntl(host_fd, F_GETFL);
    if (flags != -1 && (flags & O_ACCMODE) != O_RDONLY && fsync(host_fd) == 0)
        return 0;
    native_errno = msvc_errno(EBADF);
    native_doserrno = flags == -1 ? 6 : (flags & O_ACCMODE) == O_RDONLY ? 5 : 87;
    return -1;
}

int rt_flsall(int mode)
{
    int result = 0;
    for (size_t descriptor = 0; descriptor < crt_stream_count; ++descriptor) {
        WinFile *stream = windows_streams[descriptor];
        if (!stream)
            continue;
        if (mode == 1 && (stream->flag & CRT_STREAM_OPEN)) {
            if (rt_fflush(stream) != -1)
                ++result;
        } else if (mode == 0 && (stream->flag & CRT_STREAM_WRITE) && rt_fflush(stream) == -1) {
            result = -1;
        }
    }
    return result;
}

int rt_flushall(void)
{
    return rt_flsall(1);
}

int rt_fflush(WinFile *stream)
{
    if (!stream)
        return rt_flsall(0);
    if (rt_flush(stream))
        return -1;
    return stream->flag & CRT_STREAM_COMMIT ? rt_commit(stream->file) : 0;
}
static size_t count_buffer_newlines(const char *buffer, size_t length)
{
    size_t newlines = 0;
    const char *end = buffer + length;
    while (buffer < end) {
        const char *newline = memchr(buffer, '\n', end - buffer);
        if (!newline)
            break;
        ++newlines;
        buffer = newline + 1;
    }
    return newlines;
}

long rt_ftell(WinFile *stream)
{
    if (!stream)
        ccm_trap("invalid-Win32-FILE");
    if (stream->cnt < 0)
        stream->cnt = 0;
    int descriptor = stream->file;
    int32_t position = rt_lseek(descriptor, 0, SEEK_CUR);
    if (position < 0)
        return -1;
    if (!(stream->flag & CRT_STREAM_BUFFER))
        return position - stream->cnt;
    if (!(stream->flag & CRT_STREAM_OPEN)) {
        native_errno = msvc_errno(EINVAL);
        return -1;
    }
    size_t used = stream->ptr - stream->base;
    size_t consumed = used;
    if ((stream->flag & CRT_STREAM_DIRECTION) && descriptors[descriptor].text)
        consumed += count_buffer_newlines(stream->base, used);
    if (!position)
        return consumed;
    if (!(stream->flag & CRT_STREAM_READ))
        return (int32_t)((uint32_t)position + consumed);
    if (!stream->cnt)
        return position;

    size_t buffer_extent = used + stream->cnt;
    if (descriptors[descriptor].text) {
        if (rt_lseek(descriptor, 0, SEEK_END) == position) {
            buffer_extent += count_buffer_newlines(stream->base, buffer_extent);
            buffer_extent += (stream->flag & CRT_STREAM_TEXT_EOF) != 0;
        } else {
            rt_lseek(descriptor, position, SEEK_SET);
            if (buffer_extent > 512 || !(stream->flag & CRT_STREAM_OWN_BUFFER) || (stream->flag & CRT_STREAM_BUFFER_FIXED))
                buffer_extent = stream->bufsiz;
            else
                buffer_extent = 512;
            buffer_extent += descriptors[descriptor].first_raw_lf;
        }
    }
    return (int32_t)((uint32_t)position + consumed - buffer_extent);
}

int rt_fseek(WinFile *stream, long offset, int origin)
{
    if (!stream)
        ccm_trap("invalid-Win32-FILE");
    if (!(stream->flag & CRT_STREAM_OPEN) || (unsigned int)origin > SEEK_END) {
        native_errno = msvc_errno(EINVAL);
        return -1;
    }
    stream->flag &= ~CRT_STREAM_EOF;
    if (origin == SEEK_CUR) {
        offset += rt_ftell(stream);
        origin = SEEK_SET;
    }
    rt_flush(stream);
    if (stream->flag & CRT_STREAM_UPDATE)
        stream->flag &= ~CRT_STREAM_DIRECTION;
    else if ((stream->flag & CRT_STREAM_READ) && (stream->flag & CRT_STREAM_OWN_BUFFER) && !(stream->flag & CRT_STREAM_BUFFER_FIXED))
        stream->bufsiz = 512;
    return rt_lseek(stream->file, offset, origin) == -1 ? -1 : 0;
}

/* 0049c0e0 releases only buffers allocated by the CRT. */
void rt_freebuf(WinFile *stream)
{
    if ((stream->flag & CRT_STREAM_OPEN) && (stream->flag & CRT_STREAM_OWN_BUFFER)) {
        free(stream->base);
        stream->ptr = stream->base = NULL;
        stream->cnt = 0;
        stream->flag &= ~(CRT_STREAM_BUFFER_FIXED | CRT_STREAM_OWN_BUFFER);
    }
}

int rt_fclose(WinFile *stream)
{
    if (!stream)
        ccm_trap("invalid-Win32-FILE");
    int result = -1;
    if (!(stream->flag & CRT_STREAM_STRING) && (stream->flag & CRT_STREAM_OPEN)) {
        result = rt_flush(stream);
#ifdef CCM1Q_TRACE
        if (stream == traced_assembly_stream) {
            ccm_trace_asm_close(stream);
            traced_assembly_stream = NULL;
        }
#endif
        rt_freebuf(stream);
        if (rt_close(stream->file) < 0) {
            result = -1;
        } else {
            free(stream->tmpfname);
            stream->tmpfname = NULL;
        }
    }
    stream->flag = 0;
    return result;
}

int rt_fcloseall(void)
{
    int closed = 0;
    for (size_t descriptor = 3; descriptor < crt_stream_count; ++descriptor) {
        WinFile *stream = windows_streams[descriptor];
        if (stream && (stream->flag & CRT_STREAM_OPEN) && rt_fclose(stream) != -1)
            ++closed;
    }
    return closed;
}
void rt_clearerr(WinFile *s){s->flag &= ~(CRT_STREAM_EOF | CRT_STREAM_ERROR);}
int rt_feof(WinFile *s){return (s->flag& CRT_STREAM_EOF)!=0;}
int rt_ferror(WinFile *s){return (s->flag&32)!=0;}
/* The format reader advances the Win32 i386 argument cursor by its slot
 * width. A short argument occupies one promoted int slot and returns AX. */
int rt_read_format_int(va_list *arguments)
{
    return va_arg(*arguments, int);
}

long long rt_read_format_int64(va_list *arguments)
{
    return va_arg(*arguments, long long);
}

short rt_read_format_short(va_list *arguments)
{
    return (short)va_arg(*arguments, int);
}

/* MSVC's unsigned long long helpers return EDX:EAX and pop both operands.
 * A nonzero divisor is supplied by the numeric printf conversion. */
unsigned long long __attribute__((stdcall))
rt_unsigned_divide64(unsigned long long dividend, unsigned long long divisor)
{
    return dividend / divisor;
}

unsigned long long __attribute__((stdcall))
rt_unsigned_remainder64(unsigned long long dividend, unsigned long long divisor)
{
    return dividend % divisor;
}

/* The original CRT packs a character class in the low nibble and a
 * transition in the high nibble of each byte in this read-only table. */
extern const unsigned char crt_format_table[89] __asm__("ccm_4441545f3030346130363138");
extern const uint16_t *native_ctype_table __asm__("ccm_5054525f4441545f3030346236333130");
extern const char *crt_null_text __asm__("ccm_5054525f4441545f3030346236626438");
extern const uint16_t *crt_null_wide_text __asm__("ccm_5054525f4441545f3030346236626463");

_Noreturn void rt_fptrap(void);

enum CrtFormatState {
    FORMAT_LITERAL, FORMAT_PERCENT, FORMAT_FLAGS, FORMAT_WIDTH,
    FORMAT_PRECISION_START, FORMAT_PRECISION, FORMAT_LENGTH, FORMAT_VALUE,
};

enum CrtFormatFlags {
    FORMAT_PLUS = 1 << 0,
    FORMAT_SPACE = 1 << 1,
    FORMAT_LEFT = 1 << 2,
    FORMAT_ZERO = 1 << 3,
    FORMAT_LONG = 1 << 4,
    FORMAT_SHORT = 1 << 5,
    FORMAT_ALTERNATE = 1 << 7,
    FORMAT_WIDE = 1 << 11,
    FORMAT_INT64 = 1 << 15,
};

typedef struct CrtFormatField {
    const void *text;
    int length;
    int width;
    int precision;
    int digit_padding;
    unsigned int flags;
    int wide;
} CrtFormatField;

int rt_wctomb(char *destination, uint16_t unit);

static void emit_format_field(WinFile *stream, const CrtFormatField *field,
                              const char *prefix, int prefix_length, int *written)
{
    int padding = (int)((unsigned int)field->width - prefix_length - field->digit_padding - field->length);
    if (!(field->flags & (FORMAT_LEFT | FORMAT_ZERO)))
        rt_write_format_padding(' ', padding, stream, written);
    rt_write_format_string(prefix, prefix_length, stream, written);
    if ((field->flags & (FORMAT_LEFT | FORMAT_ZERO)) == FORMAT_ZERO)
        rt_write_format_padding('0', padding, stream, written);
    rt_write_format_padding('0', field->digit_padding, stream, written);

    if (field->wide && field->length > 0) {
        const uint16_t *wide = field->text;
        for (int i = 0; i < field->length; ++i) {
            char encoded[4] = {0};
            int bytes = rt_wctomb(encoded, wide[i]);
            if (bytes <= 0)
                break;
            rt_write_format_string(encoded, bytes, stream, written);
            /* The PE counts bytes here and can step past the wide
             * NUL when LC_CTYPE is forced to a multibyte locale. */
            if (!wide[i])
                break;
        }
    } else {
        rt_write_format_string(field->text, field->length, stream, written);
    }

    if (field->flags & FORMAT_LEFT)
        rt_write_format_padding(' ', padding, stream, written);
}

static void format_number(WinFile *stream, CrtFormatField *field, int conversion,
                          va_list *args, char *digits, int *written)
{
    int is_signed = conversion == 'd' || conversion == 'i';
    unsigned long long value;
    int negative = 0;
    if (is_signed) {
        long long signed_value = field->flags & FORMAT_INT64 ? rt_read_format_int64(args)
                               : field->flags & FORMAT_SHORT ? rt_read_format_short(args)
                               : rt_read_format_int(args);
        value = (unsigned long long)signed_value;
        negative = signed_value < 0;
        if (negative)
            value = 0 - value;
    } else if (field->flags & FORMAT_INT64) {
        value = va_arg(*args, unsigned long long);
    } else if (conversion == 'p') {
        value = (uintptr_t)va_arg(*args, const void *);
        if (field->flags & FORMAT_SHORT)
            value &= UINT16_MAX;
    } else {
        unsigned int word = va_arg(*args, unsigned int);
        value = field->flags & FORMAT_SHORT ? (unsigned short)word : word;
    }

    int precision = conversion == 'p' ? 8 : field->precision;
    if (precision >= 0)
        field->flags &= ~FORMAT_ZERO;
    else
        precision = 1;

    const char *number_format = conversion == 'o' ? "%llo" :
                                conversion == 'x' ? "%llx" :
                                conversion == 'X' || conversion == 'p' ? "%llX" : "%llu";
    field->length = value || precision ? snprintf(digits, 24, number_format, value) : 0;
    field->text = digits;
    field->wide = 0;
    field->digit_padding = precision > field->length ? precision - field->length : 0;
    char prefix[2];
    int prefix_length = 0;
    if (is_signed) {
        if (negative)
            prefix[prefix_length++] = '-';
        else if (field->flags & FORMAT_PLUS)
            prefix[prefix_length++] = '+';
        else if (field->flags & FORMAT_SPACE)
            prefix[prefix_length++] = ' ';
    } else if (field->flags & FORMAT_ALTERNATE) {
        if (conversion == 'o' && !field->digit_padding && (!field->length || digits[0] != '0')) {
            field->digit_padding = 1;
        } else if (value && (conversion == 'x' || conversion == 'X' || conversion == 'p')) {
            prefix[prefix_length++] = '0';
            prefix[prefix_length++] = conversion == 'x' ? 'x' : 'X';
        }
    }
    emit_format_field(stream, field, prefix, prefix_length, written);
}

/* 00499bf0. Apply the original grammar and field widths. Use libc only
 * for the unpadded magnitude, after reading the Win32 argument type. */
int rt_format_output(WinFile *stream, const char *format, va_list arguments)
{
    enum CrtFormatState state = FORMAT_LITERAL;
    int written = 0;
    CrtFormatField field = {.precision = -1};
    char digits[24];
    char byte_text[4] = {0};
    va_list args;
    va_copy(args, arguments);
    for (const unsigned char *cursor = (const unsigned char *)format; *cursor && written >= 0;) {
        unsigned int byte = *cursor++;
        unsigned int category = byte >= 32 && byte <= 'x' ? crt_format_table[byte - 32] & 15 : 0;
        state = crt_format_table[category * 8 + state] >> 4;
        switch (state) {
        case FORMAT_LITERAL:
        emit_literal:
            field.wide = 0;
            if (native_ctype_table[byte] & 0x8000) {
                rt_write_format_character(byte, stream, &written);
                byte = *cursor++;
            }
            rt_write_format_character(byte, stream, &written);
            break;
        case FORMAT_PERCENT:
            field.width = 0;
            field.precision = -1;
            field.flags = 0;
            field.wide = 0;
            break;
        case FORMAT_FLAGS:
            switch (byte) {
            case '+': field.flags |= FORMAT_PLUS; break;
            case ' ': field.flags |= FORMAT_SPACE; break;
            case '-': field.flags |= FORMAT_LEFT; break;
            case '0': field.flags |= FORMAT_ZERO; break;
            case '#': field.flags |= FORMAT_ALTERNATE; break;
            }
            break;
        case FORMAT_WIDTH:
            if (byte == '*') {
                field.width = rt_read_format_int(&args);
                if (field.width < 0) {
                    field.flags |= FORMAT_LEFT;
                    field.width = (int)(0U - (unsigned int)field.width);
                }
            } else {
                field.width = (int)((unsigned int)field.width * 10 + byte - '0');
            }
            break;
        case FORMAT_PRECISION_START:
            field.precision = 0;
            break;
        case FORMAT_PRECISION:
            if (byte == '*') {
                field.precision = rt_read_format_int(&args);
                if (field.precision < 0)
                    field.precision = -1;
            } else {
                field.precision = (int)((unsigned int)field.precision * 10 + byte - '0');
            }
            break;
        case FORMAT_LENGTH:
            switch (byte) {
            case 'l': field.flags |= FORMAT_LONG; break;
            case 'h': field.flags |= FORMAT_SHORT; break;
            case 'w': field.flags |= FORMAT_WIDE; break;
            case 'I':
                if (cursor[0] != '6' || cursor[1] != '4') {
                    state = FORMAT_LITERAL;
                    goto emit_literal;
                }
                field.flags |= FORMAT_INT64;
                cursor += 2;
                break;
            }
            break;
        case FORMAT_VALUE:
            switch (byte) {
            case 'd': case 'i': case 'u': case 'o': case 'x': case 'X': case 'p':
                format_number(stream, &field, byte, &args, digits, &written);
                break;
            case 'e': case 'E': case 'f': case 'g': case 'G':
                /* The three floating conversion callbacks all point to R6002. */
                rt_fptrap();
            case 'n':
                if (field.flags & FORMAT_SHORT)
                    *va_arg(args, short *) = (short)written;
                else
                    *va_arg(args, int *) = written;
                break;
            case 'C': case 'c': {
                int wide = (field.flags & (FORMAT_LONG | FORMAT_WIDE)) ||
                           (byte == 'C' && !(field.flags & FORMAT_SHORT));
                int length = 1;
                if (wide)
                    length = rt_wctomb(byte_text, (uint16_t)rt_read_format_short(&args));
                else
                    byte_text[0] = (unsigned char)rt_read_format_int(&args);
                if (length >= 0) {
                    field.text = byte_text;
                    field.length = length;
                    field.digit_padding = 0;
                    field.wide = 0;
                    emit_format_field(stream, &field, NULL, 0, &written);
                }
                break;
            }
            case 'S': case 's': {
                const void *text = va_arg(args, const void *);
                int limit = field.precision < 0 ? INT_MAX : field.precision;
                field.digit_padding = 0;
                field.wide = (field.flags & (FORMAT_LONG | FORMAT_WIDE)) ||
                             (byte == 'S' && !(field.flags & FORMAT_SHORT));
                if (field.wide) {
                    const uint16_t *wide = text ? text : crt_null_wide_text;
                    field.text = wide;
                    field.length = 0;
                    while (field.length < limit && *wide) {
                        char encoded[4] = {0};
                        int length = rt_wctomb(encoded, *wide++);
                        if (!length)
                            break;
                        field.length += length;
                    }
                } else {
                    field.text = text ? text : crt_null_text;
                    field.length = strnlen(field.text, limit);
                }
                emit_format_field(stream, &field, NULL, 0, &written);
                break;
            }
            default:
                /* Class 8 also contains B. It keeps the previous text
                 * pointer and length, which are live after a value conversion. */
                emit_format_field(stream, &field, NULL, 0, &written);
                break;
            }
            break;
        }
    }
    va_end(args);
    return written;
}

static int vformat_stream(WinFile *stream, const char *format, va_list args)
{
    int temporary = rt_start_stdio_buffer(stream);
    int written = rt_format_output(stream, format, args);
    rt_finish_stdio_buffer(temporary, stream);
    return written;
}

int rt_printf(const char *format, ...)
{
    va_list args;
    va_start(args, format);
    int written = vformat_stream(&native_stdout, format, args);
    va_end(args);
    return written;
}

int rt_fprintf(WinFile *stream, const char *format, ...)
{
    va_list args;
    va_start(args, format);
    int written = vformat_stream(stream, format, args);
    va_end(args);
    return written;
}

int rt_sprintf(char *destination, const char *format, ...)
{
    WinFile output = {.ptr = destination, .base = destination, .cnt = INT_MAX,
                      .flag = CRT_STREAM_STRING | CRT_STREAM_WRITE};
    va_list args;
    va_start(args, format);
    int written = rt_format_output(&output, format, args);
    va_end(args);
    rt_fputc(0, &output);
    return written;
}

int rt_getdrive(void){return 26;}
/* The compiler creates one CRT heap at startup. The allocation retained
 * here represents its opaque handle while libc manages the allocations. */
extern void *native_heap __asm__("ccm_4441545f3030346265646334");
extern int native_new_mode __asm__("ccm_4441545f3030346236643263");
extern int (*native_new_handler)(size_t) __asm__("ccm_4441545f3030346263333263");

#define CRT_MAX_ALLOCATION (UINT32_MAX - 31)

void *rt_init_heap(void)
{
    native_heap = malloc(4096);
    return native_heap;
}

void *rt_allocate_heap(size_t bytes)
{
    return native_heap ? malloc(bytes ? bytes : 1) : NULL;
}

int rt_call_new_handler(size_t bytes)
{
    return native_new_handler && native_new_handler(bytes);
}

void *rt_allocate_with_new_handler(size_t bytes, int invoke_handler)
{
    if (bytes > CRT_MAX_ALLOCATION)
        return NULL;
    if (!bytes)
        bytes = 1;

    void *block;
    do {
        block = rt_allocate_heap(bytes);
    } while (!block && invoke_handler && rt_call_new_handler(bytes));
    return block;
}

void *rt_malloc(size_t bytes)
{
    return rt_allocate_with_new_handler(bytes, native_new_mode);
}

void *rt_calloc(size_t count, size_t size)
{
    size_t bytes;
    /* Retain the checked product at the Linux allocator boundary. */
    if (__builtin_mul_overflow(count, size, &bytes))
        return NULL;
    if (!bytes)
        bytes = 1;

    void *block;
    do {
        block = native_heap && bytes <= CRT_MAX_ALLOCATION ? calloc(1, bytes) : NULL;
    } while (!block && native_new_mode && rt_call_new_handler(bytes));
    return block;
}

char *rt_strdup(const char *text)
{
    return strdup(text);
}

char *rt_strpbrk(const char *text, const char *accept)
{
    return strpbrk(text, accept);
}

/* MSVC wchar_t is a 16-bit code unit. Return the number of units before NUL. */
static size_t count_wide_units(const uint16_t *text, size_t limit)
{
    size_t units = 0;
    while (units < limit && text[units])
        ++units;
    return units;
}

size_t rt_wcslen(const uint16_t *text)
{
    return count_wide_units(text, SIZE_MAX);
}

size_t rt_wcsncnt(const uint16_t *text, size_t limit)
{
    size_t units = count_wide_units(text, limit);
    return units + (units < limit);
}
void rt_free(void *block)
{
    if (native_heap)
        free(block);
}

int rt_heapmin(void)
{
    if (native_heap)
        malloc_trim(0);
    /* Wine's RtlCompactHeap returns zero without changing last error. */
    return -1;
}

void *rt_realloc(void *block, size_t bytes)
{
    if (!block)
        return rt_malloc(bytes);
    if (!bytes) {
        rt_free(block);
        return NULL;
    }

    void *resized;
    do {
        resized = native_heap && bytes <= CRT_MAX_ALLOCATION ? realloc(block, bytes) : NULL;
    } while (!resized && native_new_mode && rt_call_new_handler(bytes));
    return resized;
}

enum {
    DOS_PATH_CAPACITY = 260,
    DOS_ERROR_INVALID_DRIVE = 15,
    DOS_ERROR_FILENAME_EXCED_RANGE = 206,
    DOS_ERROR_MORE_DATA = 234,
};

static const char dos_path_separators[] = "\\/";

int rt_validdrive(int drive)
{
    /* The reference profile has a DOS system drive and a Z: mount of the Linux host. */
    unsigned char letter = (unsigned char)((unsigned int)drive + 'A' - 1);
    return drive == 0 || letter == 'C' || letter == 'c' || letter == 'Z' || letter == 'z';
}

static char *dos_host_directory(void)
{
    char *current = getcwd(NULL, 0);
    if (!current)
        return NULL;
    size_t bytes = strlen(current) + 1;
    char *directory = realloc(current, bytes + 2);
    if (!directory) {
        free(current);
        return NULL;
    }
    memmove(directory + 2, directory, bytes);
    directory[0] = 'Z';
    directory[1] = ':';
    for (char *separator = directory + 2; (separator = strchr(separator, '/')); ++separator)
        *separator = '\\';
    return directory;
}

/* Compact the mutable path after its protected drive, device, or UNC prefix.
 * Each discarded parent component is walked backward at most once. */
static void normalize_dos_path(char *path, size_t root_length)
{
    for (char *slash = path; (slash = strchr(slash, '/')); ++slash)
        *slash = '\\';
    char *root = path + root_length;
    char *output = root;
    const char *input = root;
    while (*input) {
        input += strspn(input, "\\");
        if (!*input)
            break;
        size_t length = strcspn(input, "\\");
        int followed_by_separator = input[length] != '\0';
        if (length == 1 && input[0] == '.') {
            if (!followed_by_separator && output > root)
                --output;
        } else if (length == 2 && memcmp(input, "..", 2) == 0) {
            if (output > root) {
                --output;
                while (output > root && output[-1] != '\\')
                    --output;
                if (!followed_by_separator && output > root)
                    --output;
            }
        } else {
            size_t kept = length;
            if (followed_by_separator && input[length - 1] == '.')
                --kept;
            memmove(output, input, kept);
            output += kept;
            if (followed_by_separator)
                *output++ = '\\';
        }
        input += length;
    }
    while (output > root && (output[-1] == ' ' || output[-1] == '.'))
        --output;
    *output = '\0';
}

static size_t dos_device_name_length(const char *name)
{
    size_t length = strcspn(name, ".:");
    while (length && name[length - 1] == ' ')
        --length;

    static const char *const devices[] = {"AUX", "CON", "NUL", "PRN", "CONIN$", "CONOUT$"};
    for (size_t i = 0; i < sizeof(devices) / sizeof(*devices); ++i) {
        if (length == strlen(devices[i]) && strncasecmp(name, devices[i], length) == 0)
            return length;
    }
    if (length == 4 && name[3] >= '1' && name[3] <= '9' &&
        (strncasecmp(name, "COM", 3) == 0 || strncasecmp(name, "LPT", 3) == 0))
        return length;
    return 0;
}

static char *resolve_dos_path(const char *name)
{
    char *result = NULL;
    size_t root_length = 3;
    int rooted = name[0] == '\\' || name[0] == '/';
    int drive_prefix = !rooted && name[1] == ':';
    if (rooted && (name[1] == '\\' || name[1] == '/')) {
        if ((name[2] == '.' || name[2] == '?') && !name[3])
            return strdup("\\\\.\\");
        if ((name[2] == '.' || name[2] == '?') && (name[3] == '\\' || name[3] == '/')) {
            root_length = 4;
        } else {
            /* Protect the server and share, including their separator runs. */
            const char *component = name + 2;
            for (int i = 0; i < 2; ++i) {
                component += strcspn(component, dos_path_separators);
                component += strspn(component, dos_path_separators);
            }
            root_length = component - name;
        }
        result = strdup(name);
    } else {
        const char *tail = name + (drive_prefix ? 2 : 0);
        const char *base_name = tail;
        const char *last_separator = strrchr(tail, '\\');
        const char *last_slash = strrchr(tail, '/');
        if (last_separator)
            base_name = last_separator + 1;
        if (last_slash && last_slash + 1 > base_name)
            base_name = last_slash + 1;

        size_t device_length = dos_device_name_length(base_name);
        if (device_length) {
            if (asprintf(&result, "\\\\.\\%.*s", (int)device_length, base_name) < 0)
                return NULL;
            return result;
        }

        if (rooted || (drive_prefix && (*tail == '\\' || *tail == '/'))) {
            if (asprintf(&result, "%c:%s", drive_prefix ? name[0] : 'Z', tail) < 0)
                return NULL;
        } else if (drive_prefix && name[0] != 'Z' && name[0] != 'z') {
            if (asprintf(&result, "%c:\\%s", name[0], tail) < 0)
                return NULL;
        } else {
            char *directory = dos_host_directory();
            if (!directory)
                return NULL;
            size_t length = strlen(directory);
            int written = asprintf(&result, "%s%s%s", directory,
                                   directory[length - 1] == '\\' ? "" : "\\", tail);
            free(directory);
            if (written < 0)
                return NULL;
        }
    }

    if (result)
        normalize_dos_path(result, root_length);
    return result;
}

char *rt_getdcwd(int drive, char *buffer, int size)
{
    if (!rt_validdrive(drive)) {
        native_doserrno = DOS_ERROR_INVALID_DRIVE;
        native_errno = msvc_errno(EACCES);
        return NULL;
    }

    unsigned char letter = (unsigned char)((unsigned int)drive + 'A' - 1);
    char relative_directory[] = {(char)letter, ':', '.', '\0'};
    char *directory = drive ? resolve_dos_path(relative_directory) : dos_host_directory();
    if (!directory)
        return NULL;
    size_t required = strlen(directory) + 1;
    if (required > DOS_PATH_CAPACITY) {
        free(directory);
        return NULL;
    }

    if (buffer) {
        if (size < (int)required) {
            native_errno = msvc_errno(ERANGE);
            free(directory);
            return NULL;
        }
    } else {
        buffer = malloc(size > (int)required ? (size_t)size : required);
        if (!buffer) {
            native_errno = msvc_errno(ENOMEM);
            free(directory);
            return NULL;
        }
    }
    memcpy(buffer, directory, required);
    free(directory);
    return buffer;
}

char *rt_getcwd(char *buffer, int size)
{
    return rt_getdcwd(0, buffer, size);
}

char *rt_fullpath(char *buffer, const char *name, size_t size)
{
    if (!name || !*name)
        return rt_getcwd(buffer, (int)size);
    if (buffer && !size) {
        native_errno = msvc_errno(ERANGE);
        return NULL;
    }
    if (!name[strspn(name, " ")]) {
        native_doserrno = DOS_ERROR_MORE_DATA;
        native_errno = msvc_errno(EINVAL);
        return NULL;
    }

    char *resolved = resolve_dos_path(name);
    if (!resolved) {
        native_errno = msvc_errno(errno);
        return NULL;
    }
    size_t required = strlen(resolved) + 1;
    if (required > DOS_PATH_CAPACITY) {
        native_doserrno = DOS_ERROR_FILENAME_EXCED_RANGE;
        native_errno = msvc_errno(ENOENT);
        free(resolved);
        return NULL;
    }
    if (buffer) {
        if (size < required) {
            native_errno = msvc_errno(ERANGE);
            free(resolved);
            return NULL;
        }
    } else {
        buffer = malloc(DOS_PATH_CAPACITY);
        if (!buffer) {
            native_errno = msvc_errno(ENOMEM);
            free(resolved);
            return NULL;
        }
    }
    memcpy(buffer, resolved, required);
    free(resolved);
    return buffer;
}

int rt_strcmp(const char *a, const char *b)
{
    /* The MSVC implementation at 00496fd0 returns only -1, 0, or 1. */
    const int comparison = strcmp(a, b);
    return (comparison > 0) - (comparison < 0);
}
char *rt_strcpy(char *a,const char *b){return strcpy(a,b);}
char *rt_strcat(char *a,const char *b){return strcat(a,b);}
size_t rt_strlen(const char *s){return strlen(s);}
char *rt_strchr(const char *s,int c){return strchr(s,c);}
char *rt_strrchr(const char *s,int c){return strrchr(s,c);}
int rt_strncmp(const char *a,const char *b,size_t n){return strncmp(a,b,n);}
char *rt_strncpy(char *a,const char *b,size_t n){return strncpy(a,b,n);}
char *rt_strncat(char *a,const char *b,size_t n){return strncat(a,b,n);}

/* MSVC _pctype is biased so [-1] is the EOF entry. */

/* Windows character-type flags for the compiler's ANSI 1252 profile.
 * The native 0049a9a0 probe supplies each table for all 256 byte values.
 * libc ctype masks differ, including on control and defined characters. */
static const uint16_t ansi_1252_ctype1[256] = {
    0x220, 0x220, 0x220, 0x220, 0x220, 0x220, 0x220, 0x220,
    0x220, 0x268, 0x228, 0x228, 0x228, 0x228, 0x220, 0x220,
    0x220, 0x220, 0x220, 0x220, 0x220, 0x220, 0x220, 0x220,
    0x220, 0x220, 0x220, 0x220, 0x220, 0x220, 0x220, 0x220,
    0x248, 0x210, 0x210, 0x210, 0x210, 0x210, 0x210, 0x210,
    0x210, 0x210, 0x210, 0x210, 0x210, 0x210, 0x210, 0x210,
    0x284, 0x284, 0x284, 0x284, 0x284, 0x284, 0x284, 0x284,
    0x284, 0x284, 0x210, 0x210, 0x210, 0x210, 0x210, 0x210,
    0x210, 0x381, 0x381, 0x381, 0x381, 0x381, 0x381, 0x301,
    0x301, 0x301, 0x301, 0x301, 0x301, 0x301, 0x301, 0x301,
    0x301, 0x301, 0x301, 0x301, 0x301, 0x301, 0x301, 0x301,
    0x301, 0x301, 0x301, 0x210, 0x210, 0x210, 0x210, 0x210,
    0x210, 0x382, 0x382, 0x382, 0x382, 0x382, 0x382, 0x302,
    0x302, 0x302, 0x302, 0x302, 0x302, 0x302, 0x302, 0x302,
    0x302, 0x302, 0x302, 0x302, 0x302, 0x302, 0x302, 0x302,
    0x302, 0x302, 0x302, 0x210, 0x210, 0x210, 0x210, 0x220,
    0x200, 0x220, 0x210, 0x302, 0x210, 0x210, 0x210, 0x210,
    0x300, 0x210, 0x301, 0x210, 0x301, 0x220, 0x301, 0x220,
    0x220, 0x210, 0x210, 0x210, 0x210, 0x210, 0x210, 0x210,
    0x200, 0x200, 0x302, 0x210, 0x302, 0x220, 0x302, 0x301,
    0x248, 0x210, 0x210, 0x210, 0x210, 0x210, 0x210, 0x210,
    0x210, 0x210, 0x312, 0x210, 0x210, 0x230, 0x210, 0x210,
    0x210, 0x210, 0x214, 0x214, 0x210, 0x312, 0x210, 0x210,
    0x210, 0x214, 0x312, 0x210, 0x210, 0x210, 0x210, 0x210,
    0x301, 0x301, 0x301, 0x301, 0x301, 0x301, 0x301, 0x301,
    0x301, 0x301, 0x301, 0x301, 0x301, 0x301, 0x301, 0x301,
    0x301, 0x301, 0x301, 0x301, 0x301, 0x301, 0x301, 0x210,
    0x301, 0x301, 0x301, 0x301, 0x301, 0x301, 0x301, 0x302,
    0x302, 0x302, 0x302, 0x302, 0x302, 0x302, 0x302, 0x302,
    0x302, 0x302, 0x302, 0x302, 0x302, 0x302, 0x302, 0x302,
    0x302, 0x302, 0x302, 0x302, 0x302, 0x302, 0x302, 0x210,
    0x302, 0x302, 0x302, 0x302, 0x302, 0x302, 0x302, 0x302,
};

static const uint16_t ansi_1252_ctype2[256] = {
    0x000, 0x000, 0x000, 0x000, 0x000, 0x000, 0x000, 0x000,
    0x000, 0x009, 0x008, 0x009, 0x00a, 0x008, 0x000, 0x000,
    0x000, 0x000, 0x000, 0x000, 0x000, 0x000, 0x000, 0x000,
    0x000, 0x000, 0x000, 0x000, 0x008, 0x008, 0x008, 0x009,
    0x00a, 0x00b, 0x00b, 0x005, 0x005, 0x005, 0x00b, 0x00b,
    0x00b, 0x00b, 0x00b, 0x004, 0x007, 0x004, 0x007, 0x007,
    0x003, 0x003, 0x003, 0x003, 0x003, 0x003, 0x003, 0x003,
    0x003, 0x003, 0x007, 0x00b, 0x00b, 0x00b, 0x00b, 0x00b,
    0x00b, 0x001, 0x001, 0x001, 0x001, 0x001, 0x001, 0x001,
    0x001, 0x001, 0x001, 0x001, 0x001, 0x001, 0x001, 0x001,
    0x001, 0x001, 0x001, 0x001, 0x001, 0x001, 0x001, 0x001,
    0x001, 0x001, 0x001, 0x00b, 0x00b, 0x00b, 0x00b, 0x00b,
    0x00b, 0x001, 0x001, 0x001, 0x001, 0x001, 0x001, 0x001,
    0x001, 0x001, 0x001, 0x001, 0x001, 0x001, 0x001, 0x001,
    0x001, 0x001, 0x001, 0x001, 0x001, 0x001, 0x001, 0x001,
    0x001, 0x001, 0x001, 0x00b, 0x00b, 0x00b, 0x00b, 0x000,
    0x005, 0x000, 0x00b, 0x001, 0x00b, 0x00b, 0x00b, 0x00b,
    0x00b, 0x005, 0x001, 0x00b, 0x001, 0x000, 0x001, 0x000,
    0x000, 0x00b, 0x00b, 0x00b, 0x00b, 0x00b, 0x00b, 0x00b,
    0x00b, 0x00b, 0x001, 0x00b, 0x001, 0x000, 0x001, 0x001,
    0x007, 0x00b, 0x005, 0x005, 0x005, 0x005, 0x00b, 0x00b,
    0x00b, 0x00b, 0x001, 0x00b, 0x00b, 0x000, 0x00b, 0x00b,
    0x005, 0x005, 0x003, 0x003, 0x00b, 0x001, 0x00b, 0x00b,
    0x00b, 0x003, 0x001, 0x00b, 0x00b, 0x00b, 0x00b, 0x00b,
    0x001, 0x001, 0x001, 0x001, 0x001, 0x001, 0x001, 0x001,
    0x001, 0x001, 0x001, 0x001, 0x001, 0x001, 0x001, 0x001,
    0x001, 0x001, 0x001, 0x001, 0x001, 0x001, 0x001, 0x00b,
    0x001, 0x001, 0x001, 0x001, 0x001, 0x001, 0x001, 0x001,
    0x001, 0x001, 0x001, 0x001, 0x001, 0x001, 0x001, 0x001,
    0x001, 0x001, 0x001, 0x001, 0x001, 0x001, 0x001, 0x001,
    0x001, 0x001, 0x001, 0x001, 0x001, 0x001, 0x001, 0x00b,
    0x001, 0x001, 0x001, 0x001, 0x001, 0x001, 0x001, 0x001,
};

static const uint16_t ansi_1252_ctype3[256] = {
    0x000, 0x000, 0x000, 0x000, 0x000, 0x000, 0x000, 0x000,
    0x000, 0x008, 0x008, 0x008, 0x008, 0x008, 0x000, 0x000,
    0x000, 0x000, 0x000, 0x000, 0x000, 0x000, 0x000, 0x000,
    0x000, 0x000, 0x000, 0x000, 0x000, 0x000, 0x000, 0x000,
    0x048, 0x048, 0x448, 0x048, 0x448, 0x048, 0x048, 0x440,
    0x048, 0x048, 0x048, 0x048, 0x048, 0x440, 0x048, 0x448,
    0x040, 0x040, 0x040, 0x040, 0x040, 0x040, 0x040, 0x040,
    0x040, 0x040, 0x048, 0x048, 0x048, 0x448, 0x048, 0x048,
    0x448, 0x8040, 0x8040, 0x8040, 0x8040, 0x8040, 0x8040, 0x8040,
    0x8040, 0x8040, 0x8040, 0x8040, 0x8040, 0x8040, 0x8040, 0x8040,
    0x8040, 0x8040, 0x8040, 0x8040, 0x8040, 0x8040, 0x8040, 0x8040,
    0x8040, 0x8040, 0x8040, 0x048, 0x448, 0x048, 0x44a, 0x448,
    0x44a, 0x8040, 0x8040, 0x8040, 0x8040, 0x8040, 0x8040, 0x8040,
    0x8040, 0x8040, 0x8040, 0x8040, 0x8040, 0x8040, 0x8040, 0x8040,
    0x8040, 0x8040, 0x8040, 0x8040, 0x8040, 0x8040, 0x8040, 0x8040,
    0x8040, 0x8040, 0x8040, 0x048, 0x048, 0x048, 0x448, 0x000,
    0x008, 0x000, 0x000, 0x8000, 0x000, 0x000, 0x000, 0x000,
    0x800a, 0x000, 0x8002, 0x000, 0x8000, 0x000, 0x8002, 0x000,
    0x000, 0x080, 0x080, 0x080, 0x080, 0x000, 0x400, 0x400,
    0x40a, 0x008, 0x8002, 0x000, 0x8000, 0x000, 0x8002, 0x8002,
    0x008, 0x008, 0x048, 0x048, 0x008, 0x048, 0x048, 0x008,
    0x40a, 0x008, 0x8400, 0x008, 0x048, 0x408, 0x008, 0x44a,
    0x008, 0x008, 0x000, 0x000, 0x40a, 0x8008, 0x008, 0x00a,
    0x40a, 0x000, 0x8400, 0x008, 0x000, 0x000, 0x000, 0x008,
    0x8003, 0x8003, 0x8003, 0x8003, 0x8003, 0x8003, 0x8000, 0x8003,
    0x8003, 0x8003, 0x8003, 0x8003, 0x8003, 0x8003, 0x8003, 0x8003,
    0x8000, 0x8003, 0x8003, 0x8003, 0x8003, 0x8003, 0x8003, 0x008,
    0x8003, 0x8003, 0x8003, 0x8003, 0x8003, 0x8003, 0x8000, 0x8000,
    0x8003, 0x8003, 0x8003, 0x8003, 0x8003, 0x8003, 0x8000, 0x8003,
    0x8003, 0x8003, 0x8003, 0x8003, 0x8003, 0x8003, 0x8003, 0x8003,
    0x8000, 0x8003, 0x8003, 0x8003, 0x8003, 0x8003, 0x8003, 0x008,
    0x8003, 0x8003, 0x8003, 0x8003, 0x8003, 0x8003, 0x8000, 0x8003,
};

int rt_crt_get_string_type_a(unsigned int info_type, const char *text, int length,
                             uint16_t *types, unsigned int code_page, uint32_t locale)
{
    /* The original selects its ANSI API on this host profile. The API
     * uses the locale's code page and ignores the CRT CodePage argument.
     * The sole compiler caller at 004972ec uses the default locale. */
    (void)code_page;
    enum {
        DEFAULT_ANSI_LOCALE = 0, USER_DEFAULT_LOCALE = 0x0400,
        ENGLISH_US_LOCALE = 0x0409, SYSTEM_DEFAULT_LOCALE = 0x0800
    };
    if ((locale != DEFAULT_ANSI_LOCALE && locale != USER_DEFAULT_LOCALE
         && locale != SYSTEM_DEFAULT_LOCALE && locale != ENGLISH_US_LOCALE)
        || !text || !types || (const void *)text == (void *)types)
        return 0;

    const uint16_t *table;
    switch (info_type) {
    case 1:
        table = ansi_1252_ctype1;
        break;
    case 2:
        table = ansi_1252_ctype2;
        break;
    case 4:
        table = ansi_1252_ctype3;
        break;
    default:
        return 0;
    }
    size_t count = length < 0 ? strlen(text) + 1 : (size_t)length;
    for (size_t i = 0; i < count; ++i)
        types[i] = table[(unsigned char)text[i]];
    return 1;
}

int rt_isctype(int character, int mask)
{
    if ((uint32_t)character + 1 <= 256)
        return native_ctype_table[character] & (uint16_t)mask;

    unsigned char lead = (uint32_t)character >> 8;
    unsigned char bytes[2] = {(unsigned char)character, 0};
    int length = 1;
    if (native_ctype_table[lead] & 0x8000) {
        bytes[1] = bytes[0];
        bytes[0] = lead;
        length = 2;
    }
    uint16_t types[2];
    if (!rt_crt_get_string_type_a(1, (const char *)bytes, length, types, 0, 0))
        return 0;
    return types[0] & (uint16_t)mask;
}

enum {
    ANSI_CODE_PAGE = 1252,
    OEM_CODE_PAGE = 437,
    MULTIBYTE_LEAD = 4,
    MULTIBYTE_TRAIL = 8,
    BYTE_VALUE_COUNT = 256
};

/* Microsoft's byte-type table reserves slot zero for EOF. Each case-fold
 * record contains two inclusive 16-bit character ranges and their deltas. */
struct multibyte_case_range {
    uint16_t first;
    uint16_t last;
    uint16_t lowercase_delta;
};

struct msvc_code_page {
    uint32_t page;
    struct multibyte_case_range lowercase[2];
    unsigned char byte_ranges[4][8];
};

extern unsigned char multibyte_types[BYTE_VALUE_COUNT + 1] __asm__("ccm_4441545f3030346236396238");
extern uint32_t multibyte_code_page __asm__("ccm_4441545f3030346236616263");
extern uint32_t multibyte_locale __asm__("ccm_4441545f3030346236616330");
extern struct multibyte_case_range multibyte_lowercase[2] __asm__("ccm_4441545f3030346236616338");
extern int multibyte_uses_system_page __asm__("ccm_4441545f3030346236616434");
extern const unsigned char multibyte_range_flags[4] __asm__("ccm_4441545f3030346236616438");
extern const struct msvc_code_page msvc_code_pages[5] __asm__("ccm_4441545f3030346236616530");
extern uint32_t locale_code_page __asm__("ccm_4441545f3030346236656238");

/* GetCPInfo from the reference ANSI 1252 / OEM 437 environment. The five
 * MSVC overrides use their own records at 004b6ae0 and precede this lookup. */
static const uint32_t single_byte_code_pages[] = {
    1, 2, 3, 37, 437, 500, 708, 720, 737, 775, 850, 852, 855, 857, 860,
    861, 862, 863, 864, 865, 866, 869, 874, 875, 1026, 1250, 1251, 1252,
    1253, 1254, 1255, 1256, 1257, 1258, 10000, 10004, 10005, 10006,
    10007, 10010, 10017, 10021, 10029, 10079, 10081, 10082, 20127, 20866,
    21866, 28591, 28592, 28593, 28594, 28595, 28596, 28597, 28598, 28599,
    28603, 28605,
};

struct windows_multibyte_page {
    uint32_t page;
    unsigned char lead_ranges[12];
};

static const struct windows_multibyte_page windows_multibyte_pages[] = {
    {10001, {0x81, 0x9f, 0xe0, 0xfc}},
    {10002, {0x81, 0xfc}},
    {10003, {0xa1, 0xac, 0xb0, 0xc8, 0xca, 0xfd}},
    {10008, {0xa1, 0xa9, 0xb0, 0xf7}},
    {20932, {0x8e, 0x8e, 0xa1, 0xfe}},
    {20949, {0xa1, 0xac, 0xb0, 0xc8, 0xca, 0xfd}},
    {65000, {0}},
    {65001, {0}},
};

uint32_t rt_get_system_code_page(int requested_page)
{
    multibyte_uses_system_page = 1;
    switch (requested_page) {
    case -2:
        return OEM_CODE_PAGE;
    case -3:
        return ANSI_CODE_PAGE;
    case -4:
        return locale_code_page;
    default:
        multibyte_uses_system_page = 0;
        return (uint32_t)requested_page;
    }
}

uint32_t rt_code_page_to_locale(uint32_t page)
{
    switch (page) {
    case 932:
        return 0x0411;
    case 936:
        return 0x0804;
    case 949:
        return 0x0412;
    case 950:
        return 0x0404;
    default:
        return 0;
    }
}

int rt_reset_multibyte_code_page(void)
{
    memset(multibyte_types, 0, sizeof(multibyte_types));
    multibyte_code_page = 0;
    multibyte_locale = 0;
    memset(multibyte_lowercase, 0, sizeof(multibyte_lowercase));
    return 0;
}

/* These code-page and locale records start with an unsigned identifier. */
static int compare_nls_identifiers(const void *key, const void *record)
{
    const uint32_t requested = *(const uint32_t *)key;
    const uint32_t identifier = *(const uint32_t *)record;
    return (requested > identifier) - (requested < identifier);
}

static void mark_multibyte_ranges(const unsigned char *ranges, size_t count, unsigned char flag)
{
    for (size_t pair = 0; pair < count && ranges[pair] && ranges[pair + 1]; pair += 2) {
        for (unsigned int value = ranges[pair]; value <= ranges[pair + 1]; ++value)
            multibyte_types[1 + value] |= flag;
    }
}

int rt_set_multibyte_code_page(int requested_page)
{
    const uint32_t page = rt_get_system_code_page(requested_page);
    if (page == multibyte_code_page)
        return 0;
    if (!page)
        return rt_reset_multibyte_code_page();

    const struct msvc_code_page *msvc = bsearch(&page, msvc_code_pages,
        sizeof(msvc_code_pages) / sizeof(*msvc_code_pages), sizeof(*msvc_code_pages), compare_nls_identifiers);
    if (msvc) {
        memset(multibyte_types, 0, sizeof(multibyte_types));
        for (size_t group = 0; group < sizeof(multibyte_range_flags); ++group)
            mark_multibyte_ranges(msvc->byte_ranges[group], sizeof(msvc->byte_ranges[group]),
                                 multibyte_range_flags[group]);
        multibyte_code_page = page;
        multibyte_locale = rt_code_page_to_locale(page);
        memcpy(multibyte_lowercase, msvc->lowercase, sizeof(multibyte_lowercase));
        return 0;
    }

    const struct windows_multibyte_page *windows = bsearch(&page, windows_multibyte_pages,
        sizeof(windows_multibyte_pages) / sizeof(*windows_multibyte_pages),
        sizeof(*windows_multibyte_pages), compare_nls_identifiers);
    if (windows) {
        memset(multibyte_types, 0, sizeof(multibyte_types));
        mark_multibyte_ranges(windows->lead_ranges, sizeof(windows->lead_ranges), MULTIBYTE_LEAD);
        for (unsigned int value = 1; value < 0xff; ++value)
            multibyte_types[1 + value] |= MULTIBYTE_TRAIL;
        multibyte_code_page = page;
        multibyte_locale = rt_code_page_to_locale(page);
        memset(multibyte_lowercase, 0, sizeof(multibyte_lowercase));
        return 0;
    }

    const size_t single_byte_count = sizeof(single_byte_code_pages) / sizeof(*single_byte_code_pages);
    if (bsearch(&page, single_byte_code_pages, single_byte_count, sizeof(*single_byte_code_pages),
                compare_nls_identifiers) || multibyte_uses_system_page)
        return rt_reset_multibyte_code_page();
    return -1;
}

int rt_init_multibyte_table(void)
{
    return rt_set_multibyte_code_page(-3);
}

/* At the byte limit, both original CRT wrappers return the count even
 * if their final NUL check succeeds. */
size_t rt_strncnt(const char *text, size_t limit)
{
    return strnlen(text, limit);
}

enum {
    LCMAP_LOWERCASE = 0x0100,
    LCMAP_UPPERCASE = 0x0200,
    CASE_LOWER_STEP = 1,
    CASE_UPPER_STEP = 2,
    CRT_NLS_ANSI = 2
};

struct ansi_case_range {
    uint16_t first;
    uint16_t last;
    uint16_t lower;
    uint16_t upper;
    uint8_t steps;
};

struct ansi_case_profile {
    uint32_t locale;
    unsigned char lead_ranges[4];
    const struct ansi_case_range *ranges;
    size_t count;
};

#include "linux_ansi_case_data_v1.h"

extern uint32_t ctype_locale __asm__("ccm_4441545f3030346236656138");
extern int ctype_maximum_bytes __asm__("ccm_4441545f3030346236353163");
extern int case_api_mode __asm__("ccm_4441545f3030346236666238");

static int compare_case_range(const void *key, const void *record)
{
    const uint16_t unit = *(const uint16_t *)key;
    const struct ansi_case_range *range = record;
    return (unit > range->last) - (unit < range->first);
}

static int is_ansi_case_lead(const struct ansi_case_profile *profile, unsigned char byte)
{
    const unsigned char *ranges = profile->lead_ranges;
    return (byte >= ranges[0] && byte <= ranges[1]) || (byte >= ranges[2] && byte <= ranges[3]);
}

/* O(n log r) time for n input bytes and r case ranges, and O(1) space.
 * Write complete output characters even when a short destination fails. */
static int map_ansi_case(const struct ansi_case_profile *profile, int upper,
                         const unsigned char *text, size_t length, unsigned char *output, size_t space)
{
    size_t written = 0;
    while (length) {
        uint16_t unit = *text++;
        --length;
        if (unit && length && *text && is_ansi_case_lead(profile, unit)) {
            unit = (unit << 8) | *text++;
            --length;
        }

        const struct ansi_case_range *range = bsearch(&unit, profile->ranges, profile->count,
                                                        sizeof(*profile->ranges), compare_case_range);
        if (range) {
            const uint16_t offset = unit - range->first;
            const unsigned int step = upper ? CASE_UPPER_STEP : CASE_LOWER_STEP;
            unit = upper ? range->upper : range->lower;
            if (range->steps & step)
                unit += offset;
        }

        const size_t width = unit > UINT8_MAX ? 2 : 1;
        if (width > (size_t)INT32_MAX - written || (space && width > space - written))
            return 0;
        if (space) {
            if (width == 2)
                *output++ = unit >> 8;
            *output++ = (unsigned char)unit;
        }
        written += width;
    }
    return (int)written;
}

/* 0049d950 uses the ANSI API in the reference runtime. Its case mapping
 * selects the locale's ANSI page independently of the CodePage argument.
 * O(n log r) time and O(n) space when the two buffers overlap. */
int rt_crt_lcmap_string_a(uint32_t locale, uint32_t flags, const char *text, int count,
                          char *output, int space, uint32_t code_page)
{
    (void)code_page;
    if (!case_api_mode)
        case_api_mode = CRT_NLS_ANSI;
    if ((flags != LCMAP_LOWERCASE && flags != LCMAP_UPPERCASE) || !text
        || !count || space < 0 || (space && !output))
        return 0;
    if (locale == 0x0400 || locale == 0x0409 || locale == 0x0800)
        locale = 0;

    const struct ansi_case_profile *profile = bsearch(&locale, ansi_case_profiles,
        sizeof(ansi_case_profiles) / sizeof(*ansi_case_profiles), sizeof(*ansi_case_profiles),
        compare_nls_identifiers);
    if (!profile)
        return 0;

    const size_t length = count < 0 ? strlen(text) + 1 : rt_strncnt(text, (size_t)count);
    const uintptr_t start = (uintptr_t)text;
    const uintptr_t dest = (uintptr_t)output;
    char *copy = NULL;
    if (space && length && (dest >= start ? dest - start < length : start - dest < (size_t)space)) {
        copy = malloc(length);
        if (!copy)
            return 0;
        memcpy(copy, text, length);
        text = copy;
    }
    const int mapped = map_ansi_case(profile, flags == LCMAP_UPPERCASE, (const unsigned char *)text,
                                     length, (unsigned char *)output, (size_t)space);
    free(copy);
    return mapped;
}

enum {
    CRT_ENCODING_ERROR = 42,
    WINDOWS_UTF8 = 65001,
    WINDOWS_UNIX_CODE_PAGE = 65010,
    WINDOWS_MAC_CODE_PAGE = 10000,
    WINDOWS_ASCII_CODE_PAGE = 20127,
    WINDOWS_ENCODE_BLOCK = 64
};

struct windows_encode_profile {
    uint32_t page;
    uint16_t replacement;
    uint16_t replacement_unicode;
    uint16_t map[65536 / WINDOWS_ENCODE_BLOCK];
};

struct windows_composition {
    uint32_t pair;
    uint16_t combined;
};

#include "linux_wide_encode_data_v1.h"

enum WindowsEncodeStatus {
    WINDOWS_ENCODE_OK,
    WINDOWS_ENCODE_INVALID,
    WINDOWS_ENCODE_SHORT_BUFFER
};

struct windows_encode_result {
    size_t bytes;
    enum WindowsEncodeStatus status;
    int substituted;
};

/* The reference process uses these ANSI, OEM, and Macintosh pages.
 * CP_THREAD_ACP uses the process ANSI page in the CRT's thread. */
static uint32_t windows_effective_code_page(uint32_t page)
{
    switch (page) {
    case 0:
    case 3:
        return ANSI_CODE_PAGE;
    case 1:
        return OEM_CODE_PAGE;
    case 2:
        return WINDOWS_MAC_CODE_PAGE;
    case WINDOWS_UNIX_CODE_PAGE:
        return WINDOWS_ASCII_CODE_PAGE; /* Wine LC_ALL=C profile. */
    default:
        return page;
    }
}

static uint16_t windows_encoded_unit(const struct windows_encode_profile *profile, uint16_t unit)
{
    return windows_encoded_blocks[profile->map[unit / WINDOWS_ENCODE_BLOCK]][unit % WINDOWS_ENCODE_BLOCK];
}

static int windows_defaulted(const struct windows_encode_profile *profile, uint16_t unit, uint16_t encoded)
{
    return encoded == profile->replacement && unit != profile->replacement_unicode;
}

/* O(n) time and O(1) space. Decode UTF-16 code units, then use
 * glibc's built-in UTF-8 conversion from native wide characters.
 * Wine emits U+FFFD and records substitution for a lone surrogate. */
static struct windows_encode_result windows_encode_utf8(const uint16_t *source, size_t count,
                                                         char *destination, size_t maximum)
{
    struct windows_encode_result result = {0};
    iconv_t conversion = iconv_open("UTF-8", "WCHAR_T");
    if (conversion == (iconv_t)-1) {
        result.status = WINDOWS_ENCODE_INVALID;
        return result;
    }

    for (size_t i = 0; i < count; ++i) {
        wchar_t scalar = source[i];
        int substituted = 0;
        if (scalar >= 0xd800 && scalar <= 0xdfff) {
            if (scalar < 0xdc00 && i + 1 < count && source[i + 1] >= 0xdc00 && source[i + 1] <= 0xdfff) {
                scalar = 0x10000 + ((scalar - 0xd800) << 10) + (source[++i] - 0xdc00);
            } else {
                scalar = 0xfffd;
                substituted = 1;
            }
        }

        char encoded[4];
        char *input = (char *)&scalar;
        char *output = encoded;
        size_t left = sizeof(scalar);
        size_t space = sizeof(encoded);
        if (iconv(conversion, &input, &left, &output, &space) == (size_t)-1) {
            result.status = WINDOWS_ENCODE_INVALID;
            break;
        }
        size_t width = sizeof(encoded) - space;
        if (maximum && width > maximum - result.bytes) {
            result.status = WINDOWS_ENCODE_SHORT_BUFFER;
            break;
        }
        if (width > (size_t)INT_MAX - result.bytes) {
            result.status = WINDOWS_ENCODE_INVALID;
            break;
        }
        if (maximum)
            memcpy(destination + result.bytes, encoded, width);
        result.substituted |= substituted;
        result.bytes += width;
    }
    iconv_close(conversion);
    return result;
}

/* Windows 0x220 conversion composes adjacent UTF-16 code units when
 * the composed character is available, and otherwise encodes separately.
 * O(n log r) time and O(1) space for n units and r composition pairs. */
static struct windows_encode_result windows_encode_units(uint32_t page, int compose,
                                                        const uint16_t *source, size_t count,
                                                        char *destination, size_t maximum)
{
    struct windows_encode_result result = {0};
    if (!source || count > INT_MAX || maximum > INT_MAX) {
        result.status = WINDOWS_ENCODE_INVALID;
        return result;
    }
    page = windows_effective_code_page(page);
    if (page == WINDOWS_UTF8)
        return windows_encode_utf8(source, count, destination, maximum);
    const struct windows_encode_profile *profile = bsearch(&page, windows_encode_profiles,
        sizeof(windows_encode_profiles) / sizeof(*windows_encode_profiles),
        sizeof(*windows_encode_profiles), compare_nls_identifiers);
    if (!profile) {
        result.status = WINDOWS_ENCODE_INVALID;
        return result;
    }

    size_t written = 0;
    for (size_t i = 0; i < count; ++i) {
        if (maximum && written == maximum) {
            result.status = WINDOWS_ENCODE_SHORT_BUFFER;
            break;
        }

        uint16_t unit = source[i];
        uint16_t encoded = windows_encoded_unit(profile, unit);
        if (compose && i + 1 < count) {
            uint32_t key = ((uint32_t)unit << 16) | source[i + 1];
            const struct windows_composition *combined = bsearch(&key, windows_compositions,
                sizeof(windows_compositions) / sizeof(*windows_compositions),
                sizeof(*windows_compositions), compare_nls_identifiers);
            if (combined) {
                uint16_t candidate = windows_encoded_unit(profile, combined->combined);
                if (!windows_defaulted(profile, combined->combined, candidate)) {
                    unit = combined->combined;
                    encoded = candidate;
                    ++i;
                }
            }
        }

        result.substituted |= windows_defaulted(profile, unit, encoded);
        size_t width = encoded > UINT8_MAX ? 2 : 1;
        if (maximum && width > maximum - written) {
            result.status = WINDOWS_ENCODE_SHORT_BUFFER;
            break;
        }
        if (width > (size_t)INT_MAX - written) {
            result.status = WINDOWS_ENCODE_INVALID;
            break;
        }
        if (maximum) {
            if (width == 2)
                destination[written] = (unsigned char)(encoded >> 8);
            destination[written + width - 1] = (unsigned char)encoded;
        }
        written += width;
    }
    result.bytes = written;
    return result;
}

/* 0049c610. Windows wchar_t is one 16-bit code unit. */
int rt_wctomb(char *destination, uint16_t unit)
{
    if (!destination)
        return 0;
    if (!ctype_locale) {
        if (unit <= UINT8_MAX) {
            *destination = (unsigned char)unit;
            return 1;
        }
    } else {
        struct windows_encode_result result =
            windows_encode_units(locale_code_page, 1, &unit, 1, destination, ctype_maximum_bytes);
        if (result.status == WINDOWS_ENCODE_OK && !result.substituted)
            return (int)result.bytes;
    }
    native_errno = CRT_ENCODING_ERROR;
    return -1;
}

/* 0049e770. The whole-string conversion can write a prefix before
 * reporting a short buffer. The original retries one unit at a time
 * with composition disabled, keeping complete encoded characters.
 * O(n log r) time and O(1) space for n units and r composition pairs. */
size_t rt_wcstombs(char *destination, const uint16_t *source, size_t maximum)
{
    if (destination && !maximum)
        return 0;
    if (!source) {
        native_errno = CRT_ENCODING_ERROR;
        return (size_t)-1;
    }
    if (!ctype_locale) {
        if (!destination)
            return rt_wcslen(source);
        for (size_t i = 0; i < maximum; ++i) {
            uint16_t unit = source[i];
            if (unit > UINT8_MAX) {
                native_errno = CRT_ENCODING_ERROR;
                return (size_t)-1;
            }
            destination[i] = (unsigned char)unit;
            if (!unit)
                return i;
        }
        return maximum;
    }

    int single_byte = destination && ctype_maximum_bytes == 1;
    size_t units = single_byte ? rt_wcsncnt(source, maximum) : rt_wcslen(source) + 1;
    size_t capacity = !destination ? 0 : single_byte ? units : maximum;
    struct windows_encode_result result =
        windows_encode_units(locale_code_page, 1, source, units, destination, capacity);
    if (result.status == WINDOWS_ENCODE_OK && !result.substituted)
        return result.bytes - (!single_byte || !destination[result.bytes - 1]);
    if (single_byte || !destination || result.substituted || result.status != WINDOWS_ENCODE_SHORT_BUFFER) {
        native_errno = CRT_ENCODING_ERROR;
        return (size_t)-1;
    }

    size_t written = 0;
    while (written < maximum) {
        char encoded[4] = {0};
        size_t room = ctype_maximum_bytes <= (int)sizeof(encoded) ?
            (size_t)ctype_maximum_bytes : sizeof(encoded);
        result = windows_encode_units(locale_code_page, 0, source++, 1, encoded, room);
        /* The two-byte scratch cell at 0049e886 is followed by the
         * UsedDefaultChar word. The old CRT rejects wider fallback output. */
        if (result.status != WINDOWS_ENCODE_OK || result.substituted || result.bytes > 2) {
            native_errno = CRT_ENCODING_ERROR;
            return (size_t)-1;
        }
        if (result.bytes > maximum - written)
            break;
        const char *end = memchr(encoded, 0, result.bytes);
        if (end) {
            size_t length = end - encoded;
            memcpy(destination + written, encoded, length + 1);
            return written + length;
        }
        memcpy(destination + written, encoded, result.bytes);
        written += result.bytes;
    }
    return written;
}

/* CRT collation uses the Windows NLS weight levels. Keep the table data
 * separate from the byte-stream and sort-key logic. */
enum {
    COLLATE_IGNORE_CASE = 0x00000001,
    COLLATE_IGNORE_MARKS = 0x00000002,
    COLLATE_IGNORE_SYMBOLS = 0x00000004,
    COLLATE_NUMERIC = 0x00000008,
    COLLATE_LINGUISTIC_CASE = 0x00000010,
    COLLATE_LINGUISTIC_MARKS = 0x00000020,
    COLLATE_STRING = 0x00001000,
    COLLATE_IGNORE_KANA = 0x00010000,
    COLLATE_IGNORE_WIDTH = 0x00020000,
    COLLATE_LINGUISTIC_TAILORING = 0x08000000,
    COLLATE_NLS_DIACRITIC_MODE = 0x10000000,
    COLLATE_PROCESS_CODE_PAGE = 0x40000000,
    COLLATE_VALID_FLAGS = COLLATE_IGNORE_CASE | COLLATE_IGNORE_MARKS | COLLATE_IGNORE_SYMBOLS |
        COLLATE_NUMERIC | COLLATE_LINGUISTIC_CASE | COLLATE_LINGUISTIC_MARKS | COLLATE_STRING |
        COLLATE_IGNORE_KANA | COLLATE_IGNORE_WIDTH | COLLATE_LINGUISTIC_TAILORING |
        COLLATE_NLS_DIACRITIC_MODE | COLLATE_PROCESS_CODE_PAGE,
    COLLATE_CASE_WIDTH = 1, COLLATE_CASE_SIZE = 2,
    COLLATE_CASE_SUBSCRIPT = 8, COLLATE_CASE_UPPER = 16, COLLATE_CASE_KATAKANA = 32,
    COLLATE_CASE_CONTRACTION = 0xc0,
    COLLATE_SORT_CJK_THREE_BYTES = 1,
    COLLATE_SORT_REVERSE_MARKS = 0x10
};

enum CollationScript {
    COLLATE_UNSORTABLE = 0, COLLATE_MARK, COLLATE_EXPANSION, COLLATE_KANA_CONTEXT,
    COLLATE_OLD_HANGUL, COLLATE_CJK_EXTENSION_A, COLLATE_PUNCTUATION,
    COLLATE_SYMBOL_FIRST, COLLATE_SYMBOL_LAST = 12, COLLATE_DECIMAL = 13,
    COLLATE_KANA = 34, COLLATE_HEBREW = 40, COLLATE_ARABIC = 41,
    COLLATE_PRIVATE_FIRST = 169, COLLATE_PRIVATE_LAST = 175,
    COLLATE_CJK_FIRST = 192, COLLATE_CJK_LAST = 239
};

struct windows_sort_profile {
    uint16_t flags, contraction;
    uint32_t exceptions, linguistic_exceptions;
};

struct windows_sort_locale {
    uint32_t locale;
    uint16_t code_page, profile;
};

struct windows_contraction_table {
    uint32_t offset;
    uint16_t minimum, maximum, counts[8];
};

struct windows_jamo_weight {
    uint8_t old, leading, vowel, trailing, weight;
};

struct windows_decode_profile {
    uint32_t page;
    uint16_t fallback, exact_fallback;
    uint16_t single[256];
    uint16_t leads[256];
};

#include "linux_collation_data_v1.h"

struct windows_weight {
    uint8_t primary, script, mark, casing;
};

enum SortKeyLevel {
    SORT_PRIMARY, SORT_MARK, SORT_CASE, SORT_PUNCTUATION,
    SORT_KANA_SIZE, SORT_KANA_REPEAT, SORT_KANA_SCRIPT, SORT_KANA_WIDTH, SORT_LEVELS
};

struct sort_key_bytes {
    uint8_t *bytes;
    size_t length, capacity;
};

struct sort_key {
    struct sort_key_bytes level[SORT_LEVELS];
    uint8_t local[1024];
    uint8_t *allocated;
    struct windows_weight previous_kana_base;
    int has_kana_base;
};

static const struct windows_sort_locale *windows_sort_locale(uint32_t locale)
{
    switch (locale) {
    case 0:
    case 0x400:
    case 0x800:
    case 0xc00:
    case 0x1000:
    case 0x1400:
        locale = 0x409;
        break;
    }
    return bsearch(&locale, windows_sort_locales, sizeof(windows_sort_locales) / sizeof(*windows_sort_locales),
                   sizeof(*windows_sort_locales), compare_nls_identifiers);
}

static const struct windows_decode_profile *windows_decoder(uint32_t page)
{
    return bsearch(&page, windows_decode_profiles,
                   sizeof(windows_decode_profiles) / sizeof(*windows_decode_profiles),
                   sizeof(*windows_decode_profiles), compare_nls_identifiers);
}

/* O(n) time and O(1) space besides the caller's UTF-16 output.
 * On malformed UTF-8 Wine consumes the continuation prefix it has
 * already examined. A truncated group consumes the remaining bytes. */
static size_t decode_windows_utf8(const unsigned char *source, size_t count, uint16_t *output, int strict)
{
    size_t written = 0;
    for (size_t i = 0; i < count;) {
        uint32_t scalar = source[i++];
        if (scalar > 0x7f) {
            unsigned int trail = scalar >= 0xc2 && scalar <= 0xf4 ?
                (scalar < 0xe0 ? 1 : scalar < 0xf0 ? 2 : 3) : 0;
            uint32_t value = scalar & (0x3f >> trail);
            int valid = 0;
            scalar = 0xfffd;
            if (trail && trail <= count - i) {
                unsigned int j = 0;
                for (; j < trail && (source[i] & 0xc0) == 0x80; ++j) {
                    value = (value << 6) | (source[i] & 0x3f);
                    if (trail == 3 && j == 1 && value >= 0x4400)
                        break;
                    ++i;
                    if ((trail == 3 && j == 0 && value < 0x10) ||
                        (trail > 1 && j == trail - 2 && (value < 0x20 || (value >= 0x360 && value <= 0x37f))))
                        break;
                }
                if (j == trail && value >= 0x80) {
                    scalar = value;
                    valid = 1;
                }
            } else if (trail) {
                i = count;
            }
            if (!valid && strict)
                return SIZE_MAX;
        }
        if (scalar > 0xffff) {
            scalar -= 0x10000;
            output[written++] = 0xd800 | (scalar >> 10);
            scalar = 0xdc00 | (scalar & 0x3ff);
        }
        output[written++] = (uint16_t)scalar;
    }
    return written;
}

static size_t decode_windows_ansi(uint32_t page, const unsigned char *source, size_t count,
                                  uint16_t *output, int strict)
{
    page = windows_effective_code_page(page);
    if (page == WINDOWS_UTF8)
        return decode_windows_utf8(source, count, output, strict);
    const struct windows_decode_profile *decoder = windows_decoder(page);
    if (!decoder)
        return SIZE_MAX;
    size_t written = 0;
    for (size_t i = 0; i < count; ++i) {
        uint16_t encoded = source[i];
        uint16_t decoded = decoder->single[encoded];
        uint16_t row = decoder->leads[encoded];
        if (row && i + 1 < count && (source[i + 1] || strict)) {
            encoded = (encoded << 8) | source[++i];
            decoded = windows_dbcs_blocks[row - 1][encoded & 0xff];
        } else if (row) {
            if (strict)
                return SIZE_MAX;
            decoded = decoder->fallback;
        }
        if (strict && ((decoded == decoder->fallback && encoded != decoder->exact_fallback) ||
                       (!row && decoded >= 0xe000 && decoded <= 0xf8ff)))
            return SIZE_MAX;
        output[written++] = decoded;
    }
    return written;
}

static struct windows_weight unpack_windows_weight(uint32_t word)
{
    return (struct windows_weight){word, word >> 8, word >> 16, word >> 24};
}

static struct windows_weight windows_weight_for(uint32_t tailoring, uint16_t unit)
{
    size_t index = unit;
    if (tailoring)
        index = windows_sort_weights[tailoring + (unit >> 8)] + (unit & 0xff);
    return unpack_windows_weight(windows_sort_weights[index]);
}

static int init_windows_sort_key(struct sort_key *key, size_t count, uint32_t flags)
{
    const size_t width[SORT_LEVELS] = {8, 3, 3, 4, 1, 1, 1, 1};
    size_t size;
    if (__builtin_mul_overflow(count, 22u, &size))
        return 0;
    memset(key, 0, offsetof(struct sort_key, local));
    key->allocated = NULL;
    key->has_kana_base = 0;
    uint8_t *next = key->local;
    if (size > sizeof(key->local)) {
        next = key->allocated = malloc(size);
        if (!next)
            return 0;
    }
    for (size_t i = 0; i < SORT_LEVELS; ++i) {
        key->level[i].bytes = next;
        key->level[i].capacity = count * width[i];
        next += key->level[i].capacity;
    }
    if (flags & COLLATE_IGNORE_MARKS) {
        key->level[SORT_MARK].capacity = 0;
        key->level[SORT_KANA_SIZE].capacity = 0;
        key->level[SORT_KANA_REPEAT].capacity = 0;
    }
    return 1;
}

static void sort_key_byte(struct sort_key *key, enum SortKeyLevel level, uint8_t value)
{
    struct sort_key_bytes *part = &key->level[level];
    if (part->length < part->capacity)
        part->bytes[part->length++] = value;
}

static void sort_key_normal(struct sort_key *key, const struct windows_sort_profile *sort,
                            struct windows_weight weight, uint32_t flags)
{
    sort_key_byte(key, SORT_PRIMARY, weight.script);
    sort_key_byte(key, SORT_PRIMARY, weight.primary);
    if ((weight.script >= COLLATE_PRIVATE_FIRST && weight.script <= COLLATE_PRIVATE_LAST) ||
        ((sort->flags & COLLATE_SORT_CJK_THREE_BYTES) &&
         weight.script >= COLLATE_CJK_FIRST && weight.script <= COLLATE_CJK_LAST)) {
        sort_key_byte(key, SORT_PRIMARY, weight.mark);
    } else {
        if (weight.script <= COLLATE_ARABIC && weight.script != COLLATE_HEBREW) {
            if (flags & COLLATE_LINGUISTIC_MARKS)
                weight.mark = 2;
            if (flags & COLLATE_LINGUISTIC_CASE)
                weight.casing = 2;
        }
        sort_key_byte(key, SORT_MARK, weight.mark);
    }
    sort_key_byte(key, SORT_CASE, weight.casing);
}

static void sort_key_expanded(struct sort_key *key, const struct windows_sort_profile *sort,
                              struct windows_weight weight, uint32_t flags)
{
    if (weight.script == COLLATE_UNSORTABLE)
        return;
    if (weight.script == COLLATE_MARK) {
        struct sort_key_bytes *marks = &key->level[SORT_MARK];
        uint8_t mark = flags & COLLATE_LINGUISTIC_MARKS ? 2 : weight.mark;
        if (marks->length)
            marks->bytes[marks->length - 1] += mark;
        else
            sort_key_byte(key, SORT_MARK, mark);
    } else {
        sort_key_normal(key, sort, weight, flags);
    }
}

struct contraction_query {
    const uint16_t *source;
    size_t length;
};

static int compare_contraction(const void *key, const void *entry)
{
    const struct contraction_query *query = key;
    const uint16_t *sequence = entry;
    for (size_t i = 0; i < query->length; ++i) {
        if (query->source[i] != sequence[i])
            return query->source[i] < sequence[i] ? -1 : 1;
    }
    return 0;
}

static size_t find_windows_contraction(uint16_t table, const uint16_t *source, size_t length,
                                       struct windows_weight *weight)
{
    if (table >= sizeof(windows_contractions) / sizeof(*windows_contractions))
        return 1;
    unsigned int mask = weight->casing >> 6;
    size_t max_length = mask == 3 ? 8 : mask == 2 ? 5 : 3;
    const struct windows_contraction_table *data = &windows_contractions[table];
    if (max_length > length)
        max_length = length;
    for (size_t i = 0; i < max_length; ++i) {
        if (source[i] < data->minimum || source[i] > data->maximum) {
            max_length = i;
            break;
        }
    }

    if (max_length < 2)
        return 1;
    const uint16_t *groups[7] = {windows_contraction_units + data->offset};
    for (size_t i = 1; i + 1 < max_length; ++i) {
        size_t previous = i + 1;
        size_t stride = previous + (previous & 1) + 2;
        groups[i] = groups[i - 1] + stride * data->counts[i - 1];
    }
    for (size_t n = max_length; n >= 2; --n) {
        size_t stride = n + (n & 1) + 2;
        const struct contraction_query query = {source, n};
        const uint16_t *match = bsearch(&query, groups[n - 2], data->counts[n - 2],
                                         stride * sizeof(*source), compare_contraction);
        if (match) {
            *weight = unpack_windows_weight((uint32_t)match[stride - 2] | ((uint32_t)match[stride - 1] << 16));
            return n;
        }
    }
    return 1;
}

static int compare_digit_range(const void *key, const void *entry)
{
    uint16_t digit = *(const uint16_t *)key;
    uint16_t zero = *(const uint16_t *)entry;
    return (digit > zero + 9) - (digit < zero);
}

static size_t sort_key_number(struct sort_key *key, const uint16_t *source, size_t count)
{
    static const uint16_t base[] = {
        0x30,0x660,0x6f0,0x966,0x9e6,0xa66,0xae6,0xb66,0xbe6,0xc66,0xce6,0xd66,0xe50,0xed0,
        0xf20,0x1040,0x1090,0x17e0,0x1810,0x1946,0x1bb0,0x1c40,0x1c50,0xa620,0xa8d0,0xa900,0xaa50,0xff10
    };
    const uint16_t *range = bsearch(source, base, sizeof(base) / sizeof(*base), sizeof(*base), compare_digit_range);
    if (!range)
        return 0;
    uint16_t zero = *range;
    size_t digits = 1;
    while (digits < 19 && digits < count && source[digits] >= zero && source[digits] <= zero + 9)
        ++digits;
    size_t skip = 0;
    while (skip < digits && source[skip] == zero)
        ++skip;

    sort_key_byte(key, SORT_PRIMARY, COLLATE_DECIMAL);
    sort_key_byte(key, SORT_PRIMARY, 2);
    sort_key_byte(key, SORT_PRIMARY, 2 + digits - skip);
    unsigned int high = 2;
    for (size_t i = skip; i < digits; ++i) {
        unsigned int digit = source[i] - zero + 2;
        if ((digits - i) & 1)
            sort_key_byte(key, SORT_PRIMARY, (high << 4) + digit);
        else
            high = digit;
    }
    sort_key_byte(key, SORT_PRIMARY, 0xfe - skip);
    return digits;
}

static int sort_key_kana(struct sort_key *key, struct windows_weight *value, uint8_t case_mask)
{
    uint8_t repetition = 3;
    uint8_t casing = value->casing;
    if (value->primary <= 1) {
        if (!key->has_kana_base || key->previous_kana_base.script == COLLATE_EXPANSION)
            return 0;
        struct windows_weight previous = key->previous_kana_base;
        if (previous.script != COLLATE_KANA_CONTEXT) {
            *value = previous;
            return 1;
        }
        casing = previous.casing & case_mask;
        if (value->primary == 1) {
            previous.primary &= 0x87;
            casing = (casing & ~COLLATE_CASE_WIDTH) | (value->casing & COLLATE_CASE_WIDTH);
        }
        repetition = 4 + value->primary;
        value->primary = previous.primary;
    }
    sort_key_byte(key, SORT_KANA_SIZE, 0xc4 | (casing & COLLATE_CASE_SIZE));
    sort_key_byte(key, SORT_KANA_REPEAT, repetition);
    sort_key_byte(key, SORT_KANA_SCRIPT, 0xc4 | (casing & COLLATE_CASE_KATAKANA));
    sort_key_byte(key, SORT_KANA_WIDTH, 0xc4 | (casing & COLLATE_CASE_WIDTH));
    value->script = COLLATE_KANA;
    return 1;
}

static unsigned int larger(unsigned int a, unsigned int b)
{
    return a < b ? b : a;
}

static size_t sort_key_hangul(struct sort_key *key, uint32_t tailoring, const uint16_t *source, size_t length)
{
    enum { LEADING_FILLER = 0x5f, VOWEL_FILLER = 0x60 };
    size_t used = 0;
    unsigned int leading = LEADING_FILLER, vowel = VOWEL_FILLER;
    int trailing = -1;
    if (source[0] >= 0x1100 && source[0] <= 0x115f)
        leading = source[used++] - 0x1100;
    else if (source[0] >= 0xa960 && source[0] <= 0xa97c)
        leading = source[used++] - 0xa960 + 0x100;
    if (used < length && source[used] >= 0x1160 && source[used] <= 0x11a7)
        vowel = source[used++] - 0x1100;
    else if (used < length && source[used] >= 0xd7b0 && source[used] <= 0xd7c6)
        vowel = source[used++] - 0xd7b0 + 0x11d;
    if (used < length && source[used] >= 0x11a8 && source[used] <= 0x11ff)
        trailing = source[used++] - 0x1100;
    else if (used < length && source[used] >= 0xd7cb && source[used] <= 0xd7fb)
        trailing = source[used++] - 0xd7cb + 0x134;

    if (!windows_jamo[leading].old && !windows_jamo[vowel].old &&
        (trailing < 0 || !windows_jamo[trailing].old)) {
        used = 1;
        vowel = VOWEL_FILLER;
        trailing = -1;
    }
    const struct windows_jamo_weight *l = &windows_jamo[leading], *v = &windows_jamo[vowel];
    unsigned int first = larger(l->leading, v->leading);
    unsigned int second = larger(l->vowel, v->vowel);
    unsigned int third = larger(l->trailing, v->trailing);
    if (trailing >= 0)
        third = larger(third, windows_jamo[trailing].trailing);
    uint16_t composed = 0xac00 + (first * 21 + second) * 28 + third;
    int uses_filler = leading == LEADING_FILLER || vowel == VOWEL_FILLER;
    composed -= uses_filler;
    struct windows_weight weight = windows_weight_for(tailoring, composed < 0xac00 ? 0x3260 : composed);
    const uint8_t bytes[] = {weight.script, weight.primary, 0xff, l->weight | (uses_filler ? 0x80 : 0),
                             0xff, v->weight, 0xff, trailing < 0 ? 2 : windows_jamo[trailing].weight};
    for (size_t i = 0; i < sizeof(bytes); ++i)
        sort_key_byte(key, SORT_PRIMARY, bytes[i]);
    return used ? used : 1;
}

/* Time O(n log r) for n UTF-16 units and at most r contractions per
 * group. Space O(n). The last useful kana base is kept in the key so
 * a run of repeat marks never rescans an earlier prefix. */
static void fill_windows_sort_key(struct sort_key *key, const struct windows_sort_profile *sort,
                                  uint32_t flags, const uint16_t *text, size_t count)
{
    uint8_t case_mask = 0x3f;
    if (flags & COLLATE_IGNORE_CASE)
        case_mask &= ~(COLLATE_CASE_UPPER | COLLATE_CASE_SUBSCRIPT);
    if (flags & COLLATE_IGNORE_WIDTH)
        case_mask &= ~COLLATE_CASE_WIDTH;
    if (flags & COLLATE_IGNORE_KANA)
        case_mask &= ~COLLATE_CASE_KATAKANA;
    uint32_t tailoring = sort->exceptions;
    if (tailoring && sort->linguistic_exceptions && (flags & COLLATE_LINGUISTIC_TAILORING))
        tailoring = sort->linguistic_exceptions;

    for (size_t i = 0; i < count;) {
        struct windows_weight weight = windows_weight_for(tailoring, text[i]);
        /* Expansion indexes are independent of the requested case mask. */
        size_t expansion = ((weight.casing & 0x3f) << 8) | weight.mark;
        size_t consumed = 1;
        if (weight.casing & COLLATE_CASE_CONTRACTION)
            consumed = find_windows_contraction(sort->contraction, text + i, count - i, &weight);
        weight.casing &= case_mask;

        if (weight.script == COLLATE_EXPANSION) {
            do {
                const uint16_t *members = windows_sort_expansions + 2 * expansion;
                struct windows_weight first = windows_weight_for(tailoring, members[0]);
                first.casing &= case_mask;
                sort_key_expanded(key, sort, first, flags);
                weight = windows_weight_for(tailoring, members[1]);
                expansion = ((unsigned int)weight.casing << 8) | weight.mark;
                weight.casing &= case_mask;
            } while (weight.script == COLLATE_EXPANSION);
            sort_key_expanded(key, sort, weight, flags);
        } else if (weight.script == COLLATE_KANA_CONTEXT) {
            if (sort_key_kana(key, &weight, case_mask)) {
                weight.casing = 2;
                sort_key_normal(key, sort, weight, flags);
            } else {
                sort_key_byte(key, SORT_PRIMARY, 0xff);
                sort_key_byte(key, SORT_PRIMARY, 0xff);
            }
        } else if (weight.script == COLLATE_CJK_EXTENSION_A) {
            sort_key_byte(key, SORT_PRIMARY, 0xfd);
            sort_key_byte(key, SORT_PRIMARY, 0xff);
            sort_key_byte(key, SORT_PRIMARY, weight.primary);
            sort_key_byte(key, SORT_PRIMARY, weight.mark);
            sort_key_byte(key, SORT_MARK, 2);
            sort_key_byte(key, SORT_CASE, 2);
        } else if (weight.script == COLLATE_OLD_HANGUL) {
            consumed += sort_key_hangul(key, tailoring, text + i, count - i) - 1;
            sort_key_byte(key, SORT_MARK, 2);
            sort_key_byte(key, SORT_CASE, 2);
        } else if (weight.script >= COLLATE_PUNCTUATION && weight.script <= COLLATE_SYMBOL_LAST) {
            if (!(flags & COLLATE_IGNORE_SYMBOLS)) {
                if (weight.script == COLLATE_PUNCTUATION && !(flags & COLLATE_STRING)) {
                    uint16_t position = -1 - key->level[SORT_PRIMARY].length / 2;
                    if (flags & COLLATE_LINGUISTIC_CASE)
                        weight.casing = 2;
                    if (flags & COLLATE_LINGUISTIC_MARKS)
                        weight.mark = 2;
                    sort_key_byte(key, SORT_PUNCTUATION, position >> 8);
                    sort_key_byte(key, SORT_PUNCTUATION, position);
                    sort_key_byte(key, SORT_PUNCTUATION, weight.primary);
                    sort_key_byte(key, SORT_PUNCTUATION, weight.casing | (weight.mark << 3));
                } else {
                    sort_key_byte(key, SORT_PRIMARY, weight.script);
                    sort_key_byte(key, SORT_PRIMARY, weight.primary);
                    sort_key_byte(key, SORT_MARK, weight.mark);
                    sort_key_byte(key, SORT_CASE, weight.casing);
                }
            }
        } else if (weight.script == COLLATE_DECIMAL && (flags & COLLATE_NUMERIC)) {
            size_t digits = sort_key_number(key, text + i, count - i);
            if (digits) {
                consumed += digits - 1;
                sort_key_byte(key, SORT_MARK, weight.mark);
                sort_key_byte(key, SORT_CASE, weight.casing);
            } else {
                sort_key_normal(key, sort, weight, flags);
            }
        } else {
            sort_key_expanded(key, sort, weight, flags);
        }

        for (size_t end = i + consumed; i < end; ++i) {
            struct windows_weight raw = windows_weight_for(tailoring, text[i]);
            if (raw.script > COLLATE_MARK && (raw.script != COLLATE_KANA_CONTEXT || raw.primary > 1)) {
                key->previous_kana_base = raw;
                key->has_kana_base = 1;
            }
        }
    }
}

static int compare_sort_level(const struct sort_key_bytes *left, const struct sort_key_bytes *right,
                               int shorter_is_greater)
{
    size_t common = left->length < right->length ? left->length : right->length;
    int difference = memcmp(left->bytes, right->bytes, common);
    if (difference)
        return difference < 0 ? -1 : 1;
    int lengths = (left->length > right->length) - (left->length < right->length);
    return shorter_is_greater ? -lengths : lengths;
}

static int trim_windows_sort_key(struct sort_key *key, const struct windows_sort_profile *sort)
{
    struct sort_key_bytes *marks = &key->level[SORT_MARK];
    if (sort->flags & COLLATE_SORT_REVERSE_MARKS) {
        for (size_t i = 0; i < marks->length / 2; ++i) {
            size_t last = marks->length - i - 1;
            uint8_t temporary = marks->bytes[i];
            marks->bytes[i] = marks->bytes[last];
            marks->bytes[last] = temporary;
        }
    }
    for (size_t i = SORT_MARK; i <= SORT_CASE; ++i) {
        struct sort_key_bytes *level = &key->level[i];
        while (level->length && level->bytes[level->length - 1] <= 2)
            --level->length;
    }
    int has_kana = key->level[SORT_KANA_SCRIPT].length != 0;
    if (has_kana) {
        static const uint8_t defaults[] = {0xc6,3,0xe4,0xc5};
        for (size_t i = SORT_KANA_SIZE; i < SORT_LEVELS; ++i) {
            struct sort_key_bytes *level = &key->level[i];
            while (level->length && level->bytes[level->length - 1] == defaults[i - SORT_KANA_SIZE])
                --level->length;
        }
    }
    return has_kana;
}

static int compare_windows_wide(const struct windows_sort_profile *sort, uint32_t flags,
                                const uint16_t *left, size_t left_count,
                                const uint16_t *right, size_t right_count)
{
    struct sort_key a, b;
    if (!init_windows_sort_key(&a, left_count, flags))
        return 0;
    if (!init_windows_sort_key(&b, right_count, flags)) {
        free(a.allocated);
        return 0;
    }
    fill_windows_sort_key(&a, sort, flags, left, left_count);
    fill_windows_sort_key(&b, sort, flags, right, right_count);
    int kana_a = trim_windows_sort_key(&a, sort);
    int kana_b = trim_windows_sort_key(&b, sort);

    int difference = 0;
    for (size_t level = SORT_PRIMARY; level <= SORT_CASE && !difference; ++level)
        difference = compare_sort_level(&a.level[level], &b.level[level], 0);
    if (!difference) {
        difference = kana_a - kana_b;
        if (kana_a && kana_b) {
            for (size_t level = SORT_KANA_SIZE; level < SORT_LEVELS && !difference; ++level)
                difference = compare_sort_level(&a.level[level], &b.level[level], level != SORT_KANA_REPEAT);
        }
    }
    if (!difference)
        difference = compare_sort_level(&a.level[SORT_PUNCTUATION], &b.level[SORT_PUNCTUATION], 0);

    free(b.allocated);
    free(a.allocated);
    return 2 + difference;
}

extern int crt_compare_api_mode __asm__("ccm_4441545f3030346236666330");

static int windows_comparison_length(const char *text, int count)
{
    return count > 0 ? (int)strnlen(text, (size_t)count) : count;
}

static int windows_compare_empty(uint32_t page, const char *left, int left_count,
                                 const char *right, int right_count)
{
    if (left_count == right_count)
        return 2;
    if (right_count > 1)
        return 1;
    if (left_count > 1)
        return 3;
    if (page == 42 || page == WINDOWS_UNIX_CODE_PAGE)
        return 0;
    page = windows_effective_code_page(page);
    const struct windows_decode_profile *decoder = windows_decoder(page);
    if (!decoder && page != WINDOWS_UTF8 && page != 65000)
        return 0;
    if (left_count > 0)
        return decoder && decoder->leads[(unsigned char)*left] ? 2 : 3;
    if (right_count <= 0)
        return 0;
    return decoder && decoder->leads[(unsigned char)*right] ? 2 : 1;
}

/* 0049dbb0. CompareStringA selects the locale's ANSI page. The old
 * Unicode fallback instead uses the explicit code-page argument. */
int rt_crt_compare_string_a(uint32_t locale, uint32_t flags, const char *left, int left_count,
                            const char *right, int right_count, uint32_t code_page)
{
    if (!crt_compare_api_mode)
        crt_compare_api_mode = 2;
    if (!left || !right || (crt_compare_api_mode != 1 && crt_compare_api_mode != 2))
        return 0;
    left_count = windows_comparison_length(left, left_count);
    right_count = windows_comparison_length(right, right_count);

    const int strict = crt_compare_api_mode == 1;
    if (strict) {
        if (!code_page)
            code_page = locale_code_page;
        if (!left_count || !right_count)
            return windows_compare_empty(code_page, left, left_count, right, right_count);
    }
    const struct windows_sort_locale *profile = windows_sort_locale(locale);
    if (!profile || (flags & ~COLLATE_VALID_FLAGS) || (!strict && (flags & COLLATE_NUMERIC)))
        return 0;
    if (!strict)
        code_page = flags & COLLATE_PROCESS_CODE_PAGE ? ANSI_CODE_PAGE : profile->code_page;

    size_t left_bytes = left_count < 0 ? strlen(left) + strict : (size_t)left_count;
    size_t right_bytes = right_count < 0 ? strlen(right) + strict : (size_t)right_count;
    if (left_bytes > INT_MAX || right_bytes > INT_MAX)
        return 0;
    uint16_t local_left[130], local_right[130];
    uint16_t *wide_left = local_left, *wide_right = local_right;
    if (strict || left_bytes > sizeof(local_left) / sizeof(*local_left)) {
        wide_left = strict ? rt_malloc(left_bytes * sizeof(*wide_left)) : malloc(left_bytes * sizeof(*wide_left));
        if (!wide_left)
            return 0;
    }
    size_t units_left = decode_windows_ansi(code_page, (const unsigned char *)left, left_bytes, wide_left, strict);
    size_t units_right = SIZE_MAX;
    if (units_left != SIZE_MAX) {
        if (strict || right_bytes > sizeof(local_right) / sizeof(*local_right))
            wide_right = strict ? rt_malloc(right_bytes * sizeof(*wide_right)) : malloc(right_bytes * sizeof(*wide_right));
        if (wide_right)
            units_right = decode_windows_ansi(code_page, (const unsigned char *)right, right_bytes, wide_right, strict);
    }
    int result = 0;
    if (units_left != SIZE_MAX && units_right != SIZE_MAX)
        result = compare_windows_wide(&windows_sort_profiles[profile->profile], flags,
                                      wide_left, units_left, wide_right, units_right);

    if (wide_right != local_right)
        free(wide_right);
    if (wide_left != local_left)
        free(wide_left);
    return result;
}

/* 0049c120. Convert the Windows 1/2/3 status to CRT -1/0/1. */
int rt_mbsnbicoll(const unsigned char *left, const unsigned char *right, size_t limit)
{
    if (!limit)
        return 0;
    int result = rt_crt_compare_string_a(multibyte_locale, COLLATE_IGNORE_CASE,
                                        (const char *)left, (int)limit,
                                        (const char *)right, (int)limit, multibyte_code_page);
    return result ? result - 2 : INT_MAX;
}

/* The byte classifier and the locale mapping are separate CRT operations.
 * O(1) time and space for the fixed-width packed character. */
static int map_crt_character_case(int value, unsigned int flags)
{
    if (!ctype_locale) {
        if (value < 0 || value > UINT8_MAX)
            return value;
        return flags == LCMAP_UPPERCASE ? toupper(value) : tolower(value);
    }

    if (value < -1)
        return value;
    if (value <= UINT8_MAX) {
        const int mask = flags == LCMAP_UPPERCASE ? 2 : 1;
        const int classified = ctype_maximum_bytes <= 1 ? native_ctype_table[value] & mask
                                                        : rt_isctype(value, mask);
        if (!classified)
            return value;
    }

    const unsigned char high = (uint32_t)value >> 8;
    unsigned char text[2] = {(unsigned char)value, 0};
    int count = 1;
    if (native_ctype_table[high] & 0x8000) {
        text[1] = text[0];
        text[0] = high;
        count = 2;
    }
    unsigned char mapped[3];
    const int length = rt_crt_lcmap_string_a(ctype_locale, flags, (const char *)text, count,
                                             (char *)mapped, sizeof(mapped), 0);
    if (!length)
        return value;
    return length == 1 ? mapped[0] : mapped[0] | (mapped[1] << 8);
}

int rt_toupper(int value)
{
    return map_crt_character_case(value, LCMAP_UPPERCASE);
}

int rt_tolower(int value)
{
    return map_crt_character_case(value, LCMAP_LOWERCASE);
}

/* O(matching prefix length + 1) time and O(1) space. */
int rt_stricmp(const char *left, const char *right)
{
    if (!ctype_locale) {
        const int comparison = strcasecmp(left, right);
        return (comparison > 0) - (comparison < 0);
    }

    for (;;) {
        unsigned char a = *left++;
        unsigned char b = *right++;
        if (a != b) {
            a = rt_tolower(a);
            b = rt_tolower(b);
            if (a != b)
                return (a > b) - (a < b);
        }
        if (!b)
            return 0;
    }
}

static int is_multibyte_lead(unsigned char byte)
{
    return (multibyte_types[1 + byte] & MULTIBYTE_LEAD) != 0;
}

/* 0049f400. The PE caller supplies a sign-extended drive byte. For
 * a packed value the ANSI mapper can write one byte, in which case
 * this runtime supplies zero for the original's untouched stack byte. */
uint32_t rt_mbctolower(uint32_t character)
{
    if (character <= UINT8_MAX)
        return character >= 'A' && character <= 'Z' ? character + ('a' - 'A') : character;

    const unsigned char lead = character >> 8;
    if (!is_multibyte_lead(lead))
        return character;
    const unsigned char source[2] = {lead, (unsigned char)character};
    unsigned char result[2] = {0, 0};
    if (!rt_crt_lcmap_string_a(multibyte_locale, LCMAP_LOWERCASE,
                              (const char *)source, 2, (char *)result, sizeof(result),
                              multibyte_code_page))
        return character;
    return ((uint32_t)result[0] << 8) | result[1];
}

/* O(1) time and space. A dangling lead byte is treated as end of string. */
static uint16_t next_multibyte_character(const unsigned char **position)
{
    const unsigned char first = *(*position)++;
    if (!is_multibyte_lead(first))
        return first;

    const unsigned char trail = **position;
    if (!trail)
        return 0;
    ++*position;
    return ((uint16_t)first << 8) | trail;
}

/* O(length of the shorter matching prefix + 1) time and O(1) space. */
int rt_mbscmp(const unsigned char *left, const unsigned char *right)
{
    if (!multibyte_code_page)
        return rt_strcmp((const char *)left, (const char *)right);

    for (;;) {
        const uint16_t a = next_multibyte_character(&left);
        const uint16_t b = next_multibyte_character(&right);
        if (a != b)
            return (a > b) - (a < b);
        if (!a)
            return 0;
    }
}

static uint16_t lower_multibyte_character(uint16_t character)
{
    if (character <= UINT8_MAX)
        return tolower(character);
    for (size_t i = 0; i < sizeof(multibyte_lowercase) / sizeof(*multibyte_lowercase); ++i) {
        const struct multibyte_case_range *range = &multibyte_lowercase[i];
        if (character >= range->first && character <= range->last)
            return character + range->lowercase_delta;
    }
    return character;
}

/* O(matching prefix length + 1) time and O(1) space. */
int rt_mbsicmp(const unsigned char *left, const unsigned char *right)
{
    if (!multibyte_code_page)
        return rt_stricmp((const char *)left, (const char *)right);

    for (;;) {
        const uint16_t a = lower_multibyte_character(next_multibyte_character(&left));
        const uint16_t b = lower_multibyte_character(next_multibyte_character(&right));
        if (a != b)
            return (a > b) - (a < b);
        if (!a)
            return 0;
    }
}

/* O(length of the preceding run of lead bytes + 1) time and O(1) space. */
unsigned char *rt_mbsdec(const unsigned char *start, const unsigned char *position)
{
    if (position <= start)
        return NULL;
    const unsigned char *previous = position - 1;
    if (!multibyte_code_page)
        return (unsigned char *)previous;
    if (is_multibyte_lead(*previous)) {
        /* 0049c4b0 returns this address even for position == start + 1. */
        return (unsigned char *)((uintptr_t)position - 2);
    }

    const unsigned char *run = previous;
    while (run != start && is_multibyte_lead(run[-1]))
        --run;
    return (unsigned char *)(previous - ((previous - run) & 1));
}

/* O(string length) time and O(1) space. */
unsigned char *rt_mbschr(const unsigned char *text, unsigned int key)
{
    if (!multibyte_code_page)
        return (unsigned char *)strchr((const char *)text, (unsigned char)key);

    for (;;) {
        const unsigned char *start = text;
        const uint16_t character = next_multibyte_character(&text);
        if (character == key && (character || !*start))
            return (unsigned char *)start;
        if (!character)
            return NULL;
    }
}

/* O(string length) time and O(1) space. */
unsigned char *rt_mbsrchr(const unsigned char *text, unsigned int key)
{
    if (!multibyte_code_page)
        return (unsigned char *)strrchr((const char *)text, (unsigned char)key);

    unsigned char *last = NULL;
    for (;;) {
        const unsigned char *start = text;
        const uint16_t character = next_multibyte_character(&text);
        if (!character && *start) {
            /* The MSVC body returns the terminator after a dangling lead
             * when it has not already seen a matching complete character. */
            return last ? last : (unsigned char *)text;
        }
        if (character == key)
            last = (unsigned char *)start;
        if (!character)
            return last;
    }
}

/* O(count) time and O(1) space. A cut or dangling multibyte character
 * starts the zero padding instead of leaving a partial destination byte. */
unsigned char *rt_mbsnbcpy(unsigned char *destination, const unsigned char *source, size_t count)
{
    if (!multibyte_code_page)
        return (unsigned char *)strncpy((char *)destination, (const char *)source, count);

    unsigned char *write = destination;
    while (count && *source) {
        if (is_multibyte_lead(*source)) {
            if (count < 2 || !source[1])
                break;
            *write++ = *source++;
            --count;
        }
        *write++ = *source++;
        --count;
    }
    if (count)
        memset(write, 0, count);
    return destination;
}

/* O(control length + string length) time and O(1) space for a 16-bit
 * character domain. The CRT's dangling control byte matches any character. */
unsigned char *rt_mbspbrk(const unsigned char *text, const unsigned char *control)
{
    if (!multibyte_code_page)
        return (unsigned char *)strpbrk((const char *)text, (const char *)control);
    if (!*text)
        return NULL;

    uint32_t accepted[(UINT16_MAX + 1u) / 32u] = {0};
    while (*control) {
        const uint16_t character = next_multibyte_character(&control);
        if (!character)
            return (unsigned char *)text;
        accepted[character >> 5] |= UINT32_C(1) << (character & 31);
    }

    while (*text) {
        const unsigned char *start = text;
        const uint16_t character = next_multibyte_character(&text);
        if (accepted[character >> 5] & (UINT32_C(1) << (character & 31)))
            return (unsigned char *)start;
    }
    return NULL;
}

static void emit_command_byte(unsigned char **output, int *bytes, unsigned char byte)
{
    if (*output)
        *(*output)++ = byte;
    ++*bytes;
}

/* 00496bc0. Each string starts with the original first byte, which
 * tells wildcard expansion whether the argument started with a quote.
 * O(command length) time and O(1) space besides the caller's buffers. */
unsigned char *rt_parse_command_line(const unsigned char *command, unsigned char **arguments,
                                     unsigned char *output, int *argument_slots, int *bytes)
{
    const unsigned char *cursor = command;
    *argument_slots = 1;
    *bytes = 0;
    if (arguments)
        *arguments++ = output;
    emit_command_byte(&output, bytes, *cursor);

    if (*cursor == '"') {
        for (++cursor; *cursor && *cursor != '"'; ++cursor) {
            if (is_multibyte_lead(*cursor) && cursor[1]) {
                /* In the sizing pass the executable also visits the trail. */
                if (output)
                    *output++ = *cursor++;
                ++*bytes;
            }
            emit_command_byte(&output, bytes, *cursor);
        }
        emit_command_byte(&output, bytes, 0);
        if (*cursor == '"')
            ++cursor;
    } else {
        for (;;) {
            unsigned char byte = *cursor;
            emit_command_byte(&output, bytes, byte);
            if (!byte)
                break;
            ++cursor;
            if (is_multibyte_lead(byte) && *cursor)
                emit_command_byte(&output, bytes, *cursor++);
            if (byte == ' ' || byte == '\t') {
                if (output)
                    output[-1] = 0;
                break;
            }
        }
    }

    int quoted = 0;
    while (*cursor) {
        cursor += strspn((const char *)cursor, " \t");
        if (!*cursor)
            break;

        if (arguments)
            *arguments++ = output;
        ++*argument_slots;
        emit_command_byte(&output, bytes, *cursor);
        for (;;) {
            size_t slashes = strspn((const char *)cursor, "\\");
            cursor += slashes;
            int copy_character = 1;
            if (*cursor == '"') {
                if (slashes % 2 == 0) {
                    if (quoted && cursor[1] == '"')
                        ++cursor;
                    else
                        copy_character = 0;
                    quoted = !quoted;
                }
                slashes /= 2;
            }
            if (output) {
                memset(output, '\\', slashes);
                output += slashes;
            }
            *bytes += (int)slashes;

            if (!*cursor || (!quoted && (*cursor == ' ' || *cursor == '\t')))
                break;
            if (copy_character) {
                if (is_multibyte_lead(*cursor) && cursor[1])
                    emit_command_byte(&output, bytes, *cursor++);
                emit_command_byte(&output, bytes, *cursor);
            }
            ++cursor;
        }
        emit_command_byte(&output, bytes, 0);
    }

    if (arguments)
        *arguments = NULL;
    ++*argument_slots;
    return output;
}

typedef struct CrtWildcardArgument {
    unsigned char *text;
    struct CrtWildcardArgument *next;
} CrtWildcardArgument;

typedef struct CrtWildcardSortKey {
    unsigned char *text;
    size_t original_position;
} CrtWildcardSortKey;

static int compare_wildcard_keys(const void *first, const void *second)
{
    const CrtWildcardSortKey *left = first;
    const CrtWildcardSortKey *right = second;
    int difference = rt_mbsicmp(left->text, right->text);
    if (difference)
        return difference;
    return (left->original_position > right->original_position) -
           (left->original_position < right->original_position);
}

/* Fenwick tree of occupied positions. Prefix sums and rank selection
 * keep tie-order reconstruction logarithmic in the group size. */
static size_t wildcard_prefix_count(const size_t *tree, size_t position)
{
    size_t count = 0;
    for (; position; position &= position - 1)
        count += tree[position];
    return count;
}

static void wildcard_update_count(size_t *tree, size_t size, size_t position, int increment)
{
    for (size_t index = position + 1; index <= size; index += index & (0 - index))
        tree[index] += increment;
}

static size_t wildcard_select_position(const size_t *tree, size_t size, size_t rank)
{
    size_t step = 1;
    while (step <= size / 2)
        step *= 2;

    size_t position = 0;
    for (; step; step /= 2) {
        size_t next = position + step;
        if (next <= size && tree[next] <= rank) {
            rank -= tree[next];
            position = next;
        }
    }
    return position;
}

/* Project the original exchange sort onto keys <= this group. Every
 * strictly lower key rotates the preceding group members left by one.
 * Undo the growing prefix rotations and remove the final member each time. */
static void wildcard_order_equal_keys(const CrtWildcardSortKey *keys, size_t size, size_t total,
                                      const size_t *lower, size_t *positions, unsigned char **texts)
{
    for (size_t i = 1; i <= size; ++i)
        positions[i] = i & (0 - i);

    size_t head = 0;
    for (size_t active = size; active; --active) {
        size_t current = keys[active - 1].original_position;
        size_t next = active < size ? keys[active].original_position : total;
        size_t rotations = wildcard_prefix_count(lower, next) - wildcard_prefix_count(lower, current + 1);
        head = (head + active - rotations % active) % active;
        size_t rank = (head + active - 1) % active;
        size_t selected = wildcard_select_position(positions, size, rank);
        texts[selected] = keys[active - 1].text;
        wildcard_update_count(positions, size, selected, -1);
        if (rank < head)
            --head;
    }
}

/* The original can complete without scratch allocation. Keep its exact
 * exchange order as the allocation-failure path. */
static void wildcard_sort_without_storage(CrtWildcardArgument *first)
{
    for (CrtWildcardArgument *left = first; left; left = left->next)
        for (CrtWildcardArgument *right = left->next; right; right = right->next)
            if (rt_mbsicmp(right->text, left->text) < 0) {
                unsigned char *text = left->text;
                left->text = right->text;
                right->text = text;
            }
}

/* 00499750. Move payloads within the existing cells. O(n log n)
 * comparisons and position operations on the normal allocation path. */
void rt_sort_wildcard_arguments(CrtWildcardArgument *first)
{
    size_t count = 0;
    for (CrtWildcardArgument *node = first; node; node = node->next)
        ++count;
    if (count < 2)
        return;

    CrtWildcardSortKey *keys = calloc(count, sizeof(*keys));
    size_t *lower = calloc(count + 1, sizeof(*lower));
    size_t *positions = calloc(count + 1, sizeof(*positions));
    unsigned char **texts = calloc(count, sizeof(*texts));
    if (keys && lower && positions && texts) {
        size_t index = 0;
        for (CrtWildcardArgument *node = first; node; node = node->next, ++index)
            keys[index] = (CrtWildcardSortKey){node->text, index};
        qsort(keys, count, sizeof(*keys), compare_wildcard_keys);

        CrtWildcardArgument *node = first;
        for (size_t begin = 0; begin < count;) {
            size_t end = begin + 1;
            while (end < count && !rt_mbsicmp(keys[begin].text, keys[end].text))
                ++end;
            size_t size = end - begin;
            if (size == 1) {
                texts[0] = keys[begin].text;
            } else {
                wildcard_order_equal_keys(keys + begin, size, count, lower, positions, texts);
            }
            for (size_t i = 0; i < size; ++i) {
                node->text = texts[i];
                node = node->next;
                wildcard_update_count(lower, count, keys[begin + i].original_position, 1);
            }
            begin = end;
        }
    } else {
        wildcard_sort_without_storage(first);
    }
    free(texts);
    free(positions);
    free(lower);
    free(keys);
}

/* O(path length) time and O(1) space. A DOS directory or an executable
 * extension adds the execute bit before owner permissions are mirrored. */
uint16_t rt_dos_file_mode(unsigned char attributes, const unsigned char *path)
{
    enum { DOS_READ_ONLY = 0x01, DOS_DIRECTORY = 0x10 };
    const unsigned char *relative = path[1] == ':' ? path + 2 : path;
    unsigned int mode = S_IFREG | S_IRUSR;
    if (attributes & DOS_DIRECTORY || !*relative
        || ((*relative == '\\' || *relative == '/') && !relative[1]))
        mode = S_IFDIR | S_IRUSR | S_IXUSR;
    if (!(attributes & DOS_READ_ONLY))
        mode |= S_IWUSR;

    const unsigned char *suffix = rt_mbsrchr(path, '.');
    if (suffix) {
        static const char *const executable[] = {".exe", ".cmd", ".bat", ".com"};
        for (size_t i = 0; i < sizeof(executable) / sizeof(*executable); ++i) {
            if (!rt_mbsicmp(suffix, (const unsigned char *)executable[i])) {
                mode |= S_IXUSR;
                break;
            }
        }
    }
    const unsigned int owner = mode & (S_IRUSR | S_IWUSR | S_IXUSR);
    return mode | (owner >> 3) | (owner >> 6);
}

/* CRT error pairs from ccm1q.exe at 004b6d30, with the original first-match
 * rule for the duplicate ERROR_INVALID_HANDLE entry. */
void rt_dos_map_error(unsigned int dos_error)
{
    static const struct { unsigned int dos; int crt; } errors[] = {
        {1,22}, {2,2}, {3,2}, {4,24}, {5,13}, {6,9}, {7,12}, {8,12}, {9,12},
        {10,7}, {11,8}, {12,22}, {13,22}, {15,2}, {16,13}, {17,18}, {18,2},
        {33,13}, {53,2}, {65,13}, {67,2}, {80,17}, {82,13}, {83,13}, {87,22},
        {89,11}, {108,13}, {109,32}, {112,28}, {114,9}, {6,22}, {128,10},
        {129,10}, {130,9}, {131,22}, {132,13}, {145,41}, {158,13}, {161,2},
        {164,11}, {167,13}, {183,17}, {206,2}, {215,11}, {1816,12},
    };
    native_doserrno = dos_error;
    for (size_t i = 0; i < sizeof(errors) / sizeof(*errors); ++i) {
        if (errors[i].dos == dos_error) {
            native_errno = errors[i].crt;
            return;
        }
    }

    if (dos_error >= 19 && dos_error <= 36)
        native_errno = msvc_errno(EACCES);
    else if (dos_error >= 188 && dos_error <= 202)
        native_errno = msvc_errno(ENOEXEC);
    else
        native_errno = msvc_errno(EINVAL);
}

/* 0049f160. Accept a UNC server and share with at most one final separator. */
int rt_is_root_unc_path(const char *name)
{
    if (strlen(name) < 5 || strspn(name, dos_path_separators) < 2)
        return 0;
    const char *share = strpbrk(name + 3, dos_path_separators);
    if (!share || !*++share)
        return 0;
    const char *trailing = strpbrk(share, dos_path_separators);
    return !trailing || !trailing[1];
}

/* 0049f250. The old CRT checks the calendar year first and then returns the
 * low 32 bits of epoch seconds, including the part of 2038 past INT32_MAX. */
int32_t rt_local_time32(int year, int month, int day, int hour, int minute, int second, int dst)
{
    if (year < 1970 || year > 2038)
        return -1;

    struct tm calendar = {
        .tm_year = year - 1900, .tm_mon = month - 1, .tm_mday = day,
        .tm_hour = hour, .tm_min = minute, .tm_sec = second,
        .tm_isdst = dst,
    };
    struct tm wall_clock = calendar;
    time_t naive = timegm(&wall_clock);
    tzset();
    time_t daylight_bias = 0;
    if (dst == -1) {
        struct tm in_zone = calendar;
        time_t instant = mktime(&in_zone);
        if (in_zone.tm_isdst > 0)
            daylight_bias = instant - naive - timezone;
    } else if (dst == 1) {
        daylight_bias = -3600;
    }
    return (int32_t)(uint32_t)(naive + timezone + daylight_bias);
}

enum {
    DOS_FILE_NOT_FOUND = 2,
    DOS_PATH_NOT_FOUND = 3,
    DOS_ACCESS_DENIED = 5,
    DOS_BAD_NETWORK_TYPE = 66,
    DOS_INVALID_PARAMETER = 87,
    DOS_INVALID_NAME = 123,
    DOS_ATTRIBUTE_READ_ONLY = 1,
    DOS_ATTRIBUTE_DIRECTORY = 16,
};

/* Open a named component as a directory or as the final path object. On a
 * case mismatch, scan that one component's parent and keep the exact case
 * whenever it exists. Every temporary descriptor belongs to this function. */
static int open_dos_component(int parent, const char *name, int flags, char *matched_name)
{
    int fd = openat(parent, name, flags);
    if (fd >= 0) {
        if (matched_name)
            strcpy(matched_name, name);
        return fd;
    }
    if (errno != ENOENT)
        return -1;

    int readable = openat(parent, ".", O_DIRECTORY | O_RDONLY | O_CLOEXEC);
    if (readable < 0)
        return -1;
    DIR *directory = fdopendir(readable);
    if (!directory) {
        int failure = errno;
        close(readable);
        errno = failure;
        return -1;
    }
    struct dirent *entry;
    int failure = ENOENT;
    while ((entry = readdir(directory))) {
        if (strcasecmp(name, entry->d_name) == 0) {
            fd = openat(parent, entry->d_name, flags);
            failure = errno;
            if (fd >= 0 && matched_name)
                strcpy(matched_name, entry->d_name);
            break;
        }
    }
    closedir(directory);
    if (fd < 0)
        errno = failure;
    return fd;
}

/* Linux errors from intermediate components denote a missing path.
 * A missing final component denotes a missing file. */
static unsigned int metadata_error(int error, int intermediate)
{
    switch (error) {
    case ENOENT: return intermediate ? DOS_PATH_NOT_FOUND : DOS_FILE_NOT_FOUND;
    case ENOTDIR: return DOS_PATH_NOT_FOUND;
    case ELOOP: return DOS_PATH_NOT_FOUND;
    case EPERM:
    case EACCES: return DOS_ACCESS_DENIED;
    case ENAMETOOLONG: return DOS_ERROR_FILENAME_EXCED_RANGE;
    case ENOMEM: return 8;
    default: return DOS_INVALID_PARAMETER;
    }
}

/* O(path length + entries examined) time and O(1) additional space. */
static unsigned int read_host_metadata(char *host_path, struct stat *info)
{
    if (stat(host_path, info) == 0)
        return 0;
    if (errno != ENOENT && errno != ENOTDIR)
        return metadata_error(errno, 0);

    int requires_directory = host_path[strlen(host_path) - 1] == '/';
    int parent = open("/", O_DIRECTORY | O_PATH | O_CLOEXEC);
    if (parent < 0)
        return metadata_error(errno, 1);
    char *cursor;
    unsigned int error = 0;
    for (char *name = strtok_r(host_path, "/", &cursor); name; ) {
        char *next = strtok_r(NULL, "/", &cursor);
        int flags = O_PATH | O_CLOEXEC;
        if (next || requires_directory)
            flags |= O_DIRECTORY;
        int fd = open_dos_component(parent, name, flags, NULL);
        if (fd < 0)
            error = metadata_error(errno, next != NULL);
        close(parent);
        if (error)
            return error;
        parent = fd;
        name = next;
    }

    if (fstat(parent, info) != 0)
        error = metadata_error(errno, 0);
    close(parent);
    return error;
}

static unsigned int dos_file_metadata(const char *name, int find_first, struct stat *info)
{
    if (!*name)
        return DOS_PATH_NOT_FOUND;
    if (strspn(name, dos_path_separators) >= 2 &&
        (name[2] == '.' || name[2] == '?') &&
        name[3] && strchr(dos_path_separators, name[3])) {
        if (name[2] == '?' && name[4] && name[5] == ':')
            return DOS_INVALID_NAME;
        if (name[2] == '.' && name[4] && name[5] == ':')
            return DOS_INVALID_PARAMETER;
        if (!find_first && name[2] == '.' && strcasecmp(name + 4, "CON") == 0) {
            info->st_mode = S_IFCHR | 0666;
            return 0;
        }
        return DOS_BAD_NETWORK_TYPE;
    }
    if (rt_mbspbrk((const unsigned char *)name, (const unsigned char *)"<>\042|?*"))
        return DOS_INVALID_NAME;

    char *resolved = resolve_dos_path(name);
    if (!resolved)
        return metadata_error(errno, 0);
    unsigned int error = 0;
    size_t length = strlen(resolved);
    if (length > DOS_PATH_CAPACITY) {
        error = DOS_ERROR_FILENAME_EXCED_RANGE;
    } else if (resolved[1] == ':') {
        int letter = tolower((unsigned char)resolved[0]);
        /* A Linux installation can provide a DOS C: filesystem tree. */
        const char *system_root = letter == 'c' ? getenv("CCM1Q_DOS_C_ROOT") : NULL;
        if (letter == 'c' && length == 3 && (!system_root || *system_root != '/')) {
            info->st_mode = S_IFDIR | 0777;
        } else if (letter != 'z' && (!system_root || *system_root != '/')) {
            error = length == 3 ? DOS_PATH_NOT_FOUND : DOS_FILE_NOT_FOUND;
        } else if (find_first && length > 3 && resolved[length - 1] == '\\') {
            error = DOS_FILE_NOT_FOUND;
        } else {
            for (char *slash = resolved; (slash = strchr(slash, '\\')); ++slash)
                *slash = '/';
            if (system_root) {
                char *host;
                if (asprintf(&host, "%s%s", system_root, resolved + 2) < 0) {
                    error = metadata_error(errno, 0);
                } else {
                    error = read_host_metadata(host, info);
                    free(host);
                }
            } else {
                error = read_host_metadata(resolved + 2, info);
            }
        }
        if (!error && find_first && length == 3) {
            /* The CRT invents a DOS root record when FindFirstFileA fails. */
            info->st_atime = info->st_mtime = 315532800;
        }
    } else if (strncmp(resolved, "\\\\.\\", 4) == 0 && dos_device_name_length(resolved + 4)) {
        info->st_mode = S_IFCHR | 0666;
        info->st_atime = info->st_mtime = -1;
    } else {
        error = DOS_BAD_NETWORK_TYPE;
    }

    free(resolved);
    return error;
}

enum {
    CRT_ACCESS_READ = 1,
    CRT_ACCESS_WRITE = 2,
    DOS_SHARING_VIOLATION = 32,
    DOS_FILE_EXISTS = 80,
};

typedef struct {
    dev_t device;
    ino_t inode;
    unsigned int readers, writers, deny_read, deny_write;
    unsigned int users, delete_on_close;
} SharingState;

struct OpenFile {
    OpenFile *next, *previous;
    SharingState *sharing;
    char *delete_name;
    int host_fd;
    unsigned char access;
    unsigned char allowed;
};

static void *sharing_by_inode;
static OpenFile *open_files;

static int compare_file_identity(const void *left, const void *right)
{
    const SharingState *a = left;
    const SharingState *b = right;
    if (a->device != b->device)
        return a->device < b->device ? -1 : 1;
    return (a->inode > b->inode) - (a->inode < b->inode);
}

static SharingState *find_sharing_state(const struct stat *info)
{
    SharingState key = { .device = info->st_dev, .inode = info->st_ino };
    SharingState **found = tfind(&key, &sharing_by_inode, compare_file_identity);
    return found ? *found : NULL;
}

static int sharing_conflict(SharingState *state, int access, int allowed, int deleting)
{
    return state && (deleting || state->delete_on_close ||
            ((access & CRT_ACCESS_READ) && state->deny_read) ||
            ((access & CRT_ACCESS_WRITE) && state->deny_write) ||
            (!(allowed & CRT_ACCESS_READ) && state->readers) ||
            (!(allowed & CRT_ACCESS_WRITE) && state->writers));
}

static int add_open_file(OpenFile *file, const struct stat *info)
{
    SharingState *state = find_sharing_state(info);
    if (!state) {
        state = calloc(1, sizeof(*state));
        if (!state)
            return -1;
        state->device = info->st_dev;
        state->inode = info->st_ino;
        if (!tsearch(state, &sharing_by_inode, compare_file_identity)) {
            free(state);
            return -1;
        }
    }

    ++state->users;
    state->readers += !!(file->access & CRT_ACCESS_READ);
    state->writers += !!(file->access & CRT_ACCESS_WRITE);
    state->deny_read += !(file->allowed & CRT_ACCESS_READ);
    state->deny_write += !(file->allowed & CRT_ACCESS_WRITE);
    state->delete_on_close += file->delete_name != NULL;
    file->sharing = state;
    file->next = open_files;
    if (open_files)
        open_files->previous = file;
    open_files = file;
    return 0;
}

static void release_open_file(OpenFile *file)
{
    SharingState *state = file->sharing;
    if (file->delete_name) {
        struct stat info;
        if (stat(file->delete_name, &info) == 0 &&
            info.st_dev == state->device && info.st_ino == state->inode)
            (void)unlink(file->delete_name);
        free(file->delete_name);
        --state->delete_on_close;
    }
    state->readers -= !!(file->access & CRT_ACCESS_READ);
    state->writers -= !!(file->access & CRT_ACCESS_WRITE);
    state->deny_read -= !(file->allowed & CRT_ACCESS_READ);
    state->deny_write -= !(file->allowed & CRT_ACCESS_WRITE);
    if (!--state->users) {
        tdelete(state, &sharing_by_inode, compare_file_identity);
        free(state);
    }
    if (file->previous)
        file->previous->next = file->next;
    else
        open_files = file->next;
    if (file->next)
        file->next->previous = file->previous;
    free(file);
}

static void close_remaining_crt_files(void)
{
    while (open_files) {
        close(open_files->host_fd);
        release_open_file(open_files);
    }
}

static int bad_crt_descriptor(void)
{
    native_errno = msvc_errno(EBADF);
    native_doserrno = 0;
    return -1;
}

/* 0049c8f0 returns the first inactive slot and grows in blocks of 32.
 * O(1) time and space. Growing initializes one fixed-size block. */
int rt_alloc_osfhnd(void)
{
    int block = ffsll(~full_descriptor_blocks) - 1;
    if (block < 0)
        return -1;
    unsigned int base = (unsigned int)block * CRT_DESCRIPTOR_BLOCK;
    if (base == descriptor_limit) {
        descriptor_limit += CRT_DESCRIPTOR_BLOCK;
        for (unsigned int index = base; index < descriptor_limit; ++index)
            descriptors[index].host_fd = -1;
    }
    int index = base + ffs(~occupied_descriptors[block]) - 1;
    descriptors[index].host_fd = -1;
    return index;
}

/* 0049c9b0 assigns a handle without setting the slot's FOPEN bit. */
int rt_set_osfhnd(unsigned int descriptor, intptr_t host_fd)
{
    if (descriptor >= descriptor_limit || descriptors[descriptor].host_fd != -1)
        return bad_crt_descriptor();
    descriptors[descriptor].host_fd = host_fd;
    return 0;
}

/* 0049ca60 detaches the handle. The caller owns closing the OS resource
 * and clearing the FOPEN bit. */
int rt_free_osfhnd(unsigned int descriptor)
{
    if (!valid_descriptor(descriptor) || descriptors[descriptor].host_fd == -1)
        return bad_crt_descriptor();
    descriptors[descriptor].host_fd = -1;
    descriptors[descriptor].file = NULL;
    return 0;
}

/* 0049c010 closes the host resource, then releases the CRT descriptor. */
int rt_close(int descriptor)
{
    if (!valid_descriptor(descriptor))
        return bad_crt_descriptor();
    CrtDescriptor *slot = &descriptors[descriptor];
    OpenFile *file = slot->file;
    int host_fd = slot->host_fd;
    /* Wine recognizes the detached -1 as the current-process pseudo handle. */
    int result = host_fd == -1 ? 0 : close(host_fd);
    int failure = errno;
    rt_free_osfhnd(descriptor);
    if (file)
        release_open_file(file);
    if (result < 0) {
        rt_dos_map_error(failure == EBADF ? 6 : DOS_INVALID_PARAMETER);
        return -1;
    }
    *slot = (CrtDescriptor){ .host_fd = -1 };
    mark_descriptor_closed(descriptor);
    return 0;
}

typedef enum {
    OPEN_EXISTING, OPEN_OR_CREATE, TRUNCATE_EXISTING, REPLACE_OR_CREATE, CREATE_NEW,
} FileDisposition;

typedef struct {
    int posix_flags;
    mode_t creation_mode;
    FileDisposition disposition;
    unsigned char access;
    unsigned char allowed;
    unsigned char delete_on_close;
} OpenRequest;

static char *open_host_path(const char *name, unsigned int *error)
{
    if (!*name) {
        *error = DOS_PATH_NOT_FOUND;
        return NULL;
    }
    if (rt_mbspbrk((const unsigned char *)name, (const unsigned char *)"<>\"|?*")) {
        *error = DOS_INVALID_NAME;
        return NULL;
    }

    char *resolved = resolve_dos_path(name);
    if (!resolved) {
        *error = metadata_error(errno, 0);
        return NULL;
    }
    size_t length = strlen(resolved);
    char *host = NULL;
    if (length > DOS_PATH_CAPACITY) {
        *error = DOS_ERROR_FILENAME_EXCED_RANGE;
    } else if (resolved[1] == ':') {
        int drive = tolower((unsigned char)resolved[0]);
        const char *root = drive == 'c' ? getenv("CCM1Q_DOS_C_ROOT") : NULL;
        if (drive == 'z' || (root && *root == '/')) {
            for (char *slash = resolved; (slash = strchr(slash, '\\')); ++slash)
                *slash = '/';
            if (asprintf(&host, "%s%s", root ? root : "", resolved + 2) < 0) {
                host = NULL;
                *error = 8;
            }
        } else {
            *error = length == 3 ? DOS_PATH_NOT_FOUND : DOS_FILE_NOT_FOUND;
        }
    } else if (!strncmp(resolved, "\\\\.\\", 4) && dos_device_name_length(resolved + 4)) {
        if (!strcasecmp(resolved + 4, "NUL"))
            host = strdup("/dev/null");
        else if (!strcasecmp(resolved + 4, "CON") || !strcasecmp(resolved + 4, "CONIN$") ||
                 !strcasecmp(resolved + 4, "CONOUT$"))
            host = strdup("/dev/tty");
        else
            *error = DOS_FILE_NOT_FOUND;
        if (!host && !*error)
            *error = 8;
    } else {
        *error = DOS_BAD_NETWORK_TYPE;
    }
    free(resolved);
    return host;
}

static int open_dos_parent(char *host_path, char **leaf, unsigned int *error)
{
    char *cursor;
    char *name = strtok_r(host_path, "/", &cursor);
    if (!name) {
        *error = DOS_ACCESS_DENIED;
        return -1;
    }

    int parent = open("/", O_DIRECTORY | O_PATH | O_CLOEXEC);
    if (parent < 0) {
        *error = metadata_error(errno, 1);
        return -1;
    }
    char *next;
    while ((next = strtok_r(NULL, "/", &cursor))) {
        int child = open_dos_component(parent, name, O_DIRECTORY | O_PATH | O_CLOEXEC, NULL);
        int failure = errno;
        close(parent);
        if (child < 0) {
            *error = metadata_error(failure, 1);
            return -1;
        }
        parent = child;
        name = next;
    }
    *leaf = name;
    return parent;
}

extern int crt_argc __asm__("ccm_4441545f3030346236353463");
extern unsigned char **crt_argv __asm__("ccm_4441545f3030346236353530");
extern const unsigned char *crt_command_line __asm__("ccm_4441545f3030346265656434");
extern unsigned char *crt_program_path __asm__("ccm_4441545f3030346236353638");
extern unsigned char crt_module_filename[DOS_PATH_CAPACITY] __asm__("ccm_4441545f3030346263323138");
extern CrtWildcardArgument *crt_wildcard_head __asm__("ccm_4441545f3030346263333163");
extern CrtWildcardArgument *crt_wildcard_tail __asm__("ccm_4441545f3030346263333238");
extern int crt_append_wildcard_cell(int text) __asm__("ccm_5f616464");
_Noreturn void rt_quick_exit(int status);

enum {
    CRT_DOS_STAR = '<',
    CRT_DOS_QUESTION = '>',
    CRT_DOS_DOT = '"',
};
static struct dirent **wildcard_files;
static int wildcard_file_count;
static int wildcard_file_index;
static int wildcard_literal;
static uint16_t wildcard_pattern[DOS_PATH_CAPACITY];
static unsigned char wildcard_filename[NAME_MAX + 1];

static const unsigned char *wildcard_last_separator(const unsigned char *path, const unsigned char *end)
{
    const unsigned char *separator = NULL;
    while (path < end) {
        const unsigned char *position = path;
        uint16_t character = next_multibyte_character(&path);
        if (character == '\\' || character == '/' || character == ':')
            separator = position;
    }
    return separator;
}

/* The Win32 search translates question marks and extension delimiters into
 * the DOS wildcard tokens used by its directory matcher. */
static void prepare_wildcard_pattern(const unsigned char *mask)
{
    if (!strcmp((const char *)mask, "*.*"))
        mask = (const unsigned char *)"*";
    const unsigned char *end = mask + strlen((const char *)mask);
    while (end - mask > 1 && end[-1] == '.' && end[-2] == '.')
        --end;

    size_t count = 0;
    while (mask < end) {
        uint16_t token = next_multibyte_character(&mask);
        if (token == '.' && mask == end && count && wildcard_pattern[count - 1] == '*') {
            wildcard_pattern[count - 1] = CRT_DOS_STAR;
            break;
        }
        if (token == '.' && (mask == end || *mask == '*' || *mask == '?'))
            token = CRT_DOS_DOT;
        if (token == '?')
            token = CRT_DOS_QUESTION;
        wildcard_pattern[count++] = lower_multibyte_character(token);
    }
    wildcard_pattern[count] = 0;
}

/* Fold a filename once and advance the set of prefix lengths accepted by
 * each DOS token. O(mask length * name length) time and O(NAME_MAX) space. */
static int wildcard_accepts_name(const unsigned char *name)
{
    uint16_t characters[NAME_MAX];
    size_t length = 0;
    size_t last_dot = 0;
    while (*name) {
        uint16_t character = next_multibyte_character(&name);
        if (character == '.')
            last_dot = length;
        characters[length++] = lower_multibyte_character(character);
    }
    unsigned char rows[2][NAME_MAX + 1] = {{1}, {0}};
    unsigned char *previous = rows[0], *current = rows[1];
    for (const uint16_t *pattern = wildcard_pattern; *pattern; ++pattern) {
        memset(current, 0, length + 1);
        uint16_t token = *pattern;
        if (token == '*' || token == CRT_DOS_STAR) {
            /* A trailing DOS star cannot consume the final extension.
             * The initial dot of a hidden basename is part of that basename. */
            size_t limit = token == CRT_DOS_STAR && last_dot ? last_dot : length;
            for (size_t i = 0; i <= length; ++i)
                current[i] = previous[i] || (i && i <= limit && current[i - 1]);
        } else {
            for (size_t i = 0; i <= length; ++i) {
                if (!previous[i])
                    continue;
                if (token == CRT_DOS_QUESTION)
                    current[i + (i < length && characters[i] != '.')] = 1;
                else if (token == CRT_DOS_DOT && i == length)
                    current[i] = 1;
                else if (i < length && characters[i] == (token == CRT_DOS_DOT ? '.' : token))
                    current[i + 1] = 1;
            }
        }
        unsigned char *temporary = previous;
        previous = current;
        current = temporary;
    }
    if (previous[length])
        return 1;
    if (!length || length > 2 || characters[0] != '.' || (length == 2 && characters[1] != '.'))
        return 0;
    return memchr(previous, 1, length) != NULL;
}

static int is_wildcard_short_name(const char *name)
{
    size_t length = strlen(name);
    if (!strcmp(name, ".") || !strcmp(name, ".."))
        return 1;
    if (length > 12 || *name == '.' || strpbrk(name, "*?<>|\"+=,;[] :/\\"))
        return 0;
    const char *dot = strchr(name, '.');
    if (!dot)
        return length <= 8;
    size_t extension_length = length - (size_t)(dot + 1 - name);
    return dot - name <= 8 && extension_length && extension_length <= 3 && !strchr(dot + 1, '.');
}

static char short_name_byte(unsigned char byte)
{
    return (char)(strchr("*?<>|\"+=,;[] ~.", byte) ? '_' : toupper(byte));
}

/* The reference Wine synthesizes an 8.3 alias for other directory entries
 * using a 16-bit fold and three base-32 digits. */
static void wildcard_short_alias(const char *name, char alias[13])
{
    static const char digits[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ012345";
    const char *end = name + strlen(name);
    const char *extension = NULL;
    const char *stem = name + strspn(name, ".");
    uint16_t hash = 0xbeef;
    for (const char *p = name; p < end; ++p) {
        unsigned int next = (unsigned int)tolower((unsigned char)p[1]);
        hash = (uint16_t)((hash << 3) ^ (hash >> 5) ^ tolower((unsigned char)*p) ^ (next << 8));
        if (p > stem && p + 1 < end && *p == '.')
            extension = p;
    }
    char *out = alias;
    for (const char *p = stem; p < end && p != extension && out < alias + 4; ++p)
        if (*p != '.')
            *out++ = short_name_byte((unsigned char)*p);

    while (out < alias + 5)
        *out++ = '~';
    *out++ = digits[(hash >> 10) & 31];
    *out++ = digits[(hash >> 5) & 31];
    *out++ = digits[hash & 31];
    if (extension) {
        *out++ = '.';
        for (const char *p = extension + 1; p < end && out < alias + 12; ++p)
            *out++ = short_name_byte((unsigned char)*p);
    }
    *out = 0;
}

static int wildcard_accepts_entry(const char *name)
{
    if (wildcard_accepts_name((const unsigned char *)name))
        return 1;
    if (is_wildcard_short_name(name))
        return 0;
    char alias[13];
    wildcard_short_alias(name, alias);
    return wildcard_accepts_name((const unsigned char *)alias);
}

static int open_wildcard_directory(const char *pattern, size_t prefix)
{
    if (!prefix)
        return open(".", O_RDONLY | O_DIRECTORY | O_CLOEXEC);
    char *directory = strndup(pattern, prefix);
    if (!directory)
        return -1;
    unsigned int failure;
    char *host = open_host_path(directory, &failure);
    free(directory);
    if (!host)
        return -1;
    int fd;
    if (!strcmp(host, "/")) {
        fd = open(host, O_RDONLY | O_DIRECTORY | O_CLOEXEC);
    } else {
        char *leaf;
        int parent = open_dos_parent(host, &leaf, &failure);
        if (parent < 0) {
            fd = -1;
        } else {
            fd = open_dos_component(parent, leaf, O_RDONLY | O_DIRECTORY | O_CLOEXEC, NULL);
            close(parent);
        }
    }
    free(host);
    return fd;
}

static int compare_wildcard_entries(const void *first, const void *second)
{
    const struct dirent *const *left = first;
    const struct dirent *const *right = second;
    const char *a = (*left)->d_name;
    const char *b = (*right)->d_name;
    int comparison = rt_mbsicmp((const unsigned char *)a, (const unsigned char *)b);
    return comparison ? comparison : strcmp(a, b);
}

static void close_wildcard_files(void)
{
    for (int i = 0; i < wildcard_file_count; ++i)
        free(wildcard_files[i]);
    free(wildcard_files);
    wildcard_files = NULL;
    wildcard_file_count = wildcard_file_index = 0;
}

/* Literal directory components name the resolved directory itself. */
static unsigned char *find_dot_directory(int parent, const char *component)
{
    int fd = openat(parent, component, O_PATH | O_DIRECTORY | O_CLOEXEC);
    if (fd < 0)
        return NULL;
    char descriptor[32], path[PATH_MAX];
    snprintf(descriptor, sizeof(descriptor), "/proc/self/fd/%d", fd);
    ssize_t length = readlink(descriptor, path, sizeof(path) - 1);
    close(fd);
    if (length < 0)
        return NULL;
    path[length] = 0;
    const char *leaf = strrchr(path, '/');
    if (!leaf || !leaf[1] || strlen(leaf + 1) > NAME_MAX)
        return NULL;
    strcpy((char *)wildcard_filename, leaf + 1);
    return wildcard_filename;
}

/* 00499790. Enumerate the final path component in the reference Wine
 * directory order. The returned filename is overwritten by the next result. */
unsigned char *rt_find_wildcard_file(const unsigned char *pattern)
{
    if (pattern) {
        close_wildcard_files();
        size_t length = strlen((const char *)pattern);
        if (length >= DOS_PATH_CAPACITY || !length)
            return NULL;
        const unsigned char *separator = wildcard_last_separator(pattern, pattern + length);
        const unsigned char *mask = separator ? separator + 1 : pattern;
        if (!*mask)
            return NULL;
        prepare_wildcard_pattern(mask);
        int directory = open_wildcard_directory((const char *)pattern, mask - pattern);
        if (directory < 0)
            return NULL;
        const char *literal = (const char *)mask;
        wildcard_literal = rt_mbspbrk(mask, (const unsigned char *)"*?") == NULL;
        if (wildcard_literal && !literal[strspn(literal, ".")]) {
            unsigned char *result = strlen(literal) <= 2 ? find_dot_directory(directory, literal) : NULL;
            close(directory);
            return result;
        }

        struct dirent **files;
        int count = scandirat(directory, ".", &files, NULL, NULL);
        close(directory);
        if (count < 0)
            return NULL;

        wildcard_files = files;
        wildcard_file_count = count;
        for (int i = 0; i < count; ++i) {
            /* The pinned Wine reference uses the C locale for host names. */
            unsigned char *name = (unsigned char *)wildcard_files[i]->d_name;
            for (; *name; ++name)
                *name &= 0x7f;
        }
        if (wildcard_literal) {
            for (int i = 0; i < count; ++i) {
                if (!strcmp(wildcard_files[i]->d_name, literal)) {
                    strcpy((char *)wildcard_filename, wildcard_files[i]->d_name);
                    close_wildcard_files();
                    return wildcard_filename;
                }
            }
        }
        qsort(wildcard_files, (size_t)count, sizeof(*wildcard_files), compare_wildcard_entries);
    }
    while (wildcard_file_index < wildcard_file_count) {
        const char *name = wildcard_files[wildcard_file_index++]->d_name;
        if (wildcard_accepts_entry(name)) {
            strcpy((char *)wildcard_filename, name);
            if (wildcard_literal)
                close_wildcard_files();
            return wildcard_filename;
        }
    }
    close_wildcard_files();
    return NULL;
}

/* 00499530. Preserve the argument's directory prefix and append just the
 * new matches. The original keeps the literal argument if nothing matches. */
int rt_match_wildcard_argument(const unsigned char *source, const unsigned char *wildcard)
{
    const unsigned char *separator = wildcard_last_separator(source, wildcard);
    if (separator && *separator == ':' && separator != source + 1)
        return crt_append_wildcard_cell((intptr_t)source);

    size_t prefix = separator ? (size_t)(separator + 1 - source) : 0;
    CrtWildcardArgument *previous_tail = crt_wildcard_tail;
    int found = 0;
    for (unsigned char *name = rt_find_wildcard_file(source); name; name = rt_find_wildcard_file(NULL)) {
        if (!strcmp((const char *)name, ".") || !strcmp((const char *)name, ".."))
            continue;
        size_t length = strlen((const char *)name) + 1;
        unsigned char *text = rt_malloc(prefix + length);
        if (!text)
            return -1;
        if (prefix)
            rt_mbsnbcpy(text, source, prefix);
        memcpy(text + prefix, name, length);
        if (crt_append_wildcard_cell((intptr_t)text)) {
            rt_free(text);
            return -1;
        }
        found = 1;
    }
    if (!found)
        return crt_append_wildcard_cell((intptr_t)source);
    rt_sort_wildcard_arguments(previous_tail ? previous_tail->next : crt_wildcard_head);
    return 0;
}

int rt_expand_wildcard_arguments(void)
{
    crt_wildcard_head = crt_wildcard_tail = NULL;
    for (unsigned char **argument = crt_argv; *argument; ++argument) {
        unsigned char marker = **argument;
        unsigned char *text = ++*argument;
        const unsigned char *wildcard = marker == '"' ? NULL
                                     : rt_mbspbrk(text, (const unsigned char *)"*?");
        int status = wildcard ? rt_match_wildcard_argument(text, wildcard)
                              : crt_append_wildcard_cell((intptr_t)text);
        if (status)
            return -1;
    }

    size_t count = 0;
    for (CrtWildcardArgument *node = crt_wildcard_head; node; node = node->next)
        ++count;
    unsigned char **expanded = rt_calloc(count + 1, sizeof(*expanded));
    if (!expanded)
        return -1;

    crt_argv = expanded;
    crt_argc = (int)count;
    while (crt_wildcard_head) {
        CrtWildcardArgument *node = crt_wildcard_head;
        *expanded++ = node->text;
        crt_wildcard_head = node->next;
        rt_free(node);
    }
    crt_wildcard_tail = NULL;
    return 0;
}

static char *get_crt_module_filename(char *destination, size_t capacity)
{
    char host_module[PATH_MAX];
    ssize_t length = readlink("/proc/self/exe", host_module, sizeof(host_module) - 1);
    if (length < 0 || (size_t)length == sizeof(host_module) - 1)
        return NULL;
    host_module[length] = 0;
    return rt_fullpath(destination, host_module, capacity);
}

enum {
    CRT_ERROR_STDERR = 1,
    CRT_ERROR_DIALOG = 2,
    CRT_APPLICATION_CONSOLE = 1,
    CRT_ERROR_FLOATING_POINT = 2,
    CRT_ERROR_ARGUMENTS = 8,
    CRT_ERROR_ENVIRONMENT = 9,
    CRT_ERROR_STDIO = 26,
    CRT_MESSAGE_NEWLINE = 252,
    CRT_MESSAGE_BANNER = 255,
};

typedef struct {
    int code;
    const char *text;
} CrtErrorMessage;

extern int crt_error_output_mode __asm__("ccm_4441545f3030346236353963");
extern int crt_application_type __asm__("ccm_4441545f3030346236356130");
extern void (*crt_fatal_exit)(int status) __asm__("ccm_5054525f5f5f657869745f3030346236353938");
extern const CrtErrorMessage crt_error_messages[17] __asm__("ccm_4441545f3030346236636130");
extern void (*crt_message_banner_callback)(void) __asm__("ccm_4441545f3030346236643238");

static int crt_errors_use_stderr(void)
{
    return crt_error_output_mode == CRT_ERROR_STDERR ||
        (crt_error_output_mode == 0 && crt_application_type == CRT_APPLICATION_CONSOLE);
}

/* 0049d8b0. Load a native dialog provider on demand. A missing display
 * produces the same failure status as Wine user32 on a headless host.
 * The button status is independent of the provider's error exit codes. */
int rt_crt_message_box_a(const char *text, const char *caption, unsigned int flags)
{
    static const struct {
        const char *buttons;
        const char *defaults[3];
    } layouts[] = {
        { "OK:65", { "OK" } },
        { "OK:65,Cancel:66", { "OK", "Cancel" } },
        { "Abort:67,Retry:68,Ignore:69", { "Abort", "Retry", "Ignore" } },
        { "Yes:70,No:71,Cancel:66", { "Yes", "No", "Cancel" } },
        { "Yes:70,No:71", { "Yes", "No" } },
        { "Retry:68,Cancel:66", { "Retry", "Cancel" } },
        { "Cancel:66,Try Again:74,Continue:75", { "Cancel", "Try Again", "Continue" } },
    };
    const char *display = getenv("DISPLAY");
    if (!display || !*display)
        return -1;

    unsigned int layout = flags & 15;
    if (layout >= sizeof(layouts) / sizeof(*layouts))
        layout = 0;
    unsigned int button = (flags >> 8) & 3;
    const char *default_button = button < 3 ? layouts[layout].defaults[button] : NULL;
    if (!default_button)
        default_button = layouts[layout].defaults[0];

    int message = memfd_create("ccm1q-message", MFD_CLOEXEC);
    if (message < 0)
        return -1;
    if (!text)
        text = "";
    size_t length = strlen(text);
    if (write(message, text, length) != (ssize_t)length || lseek(message, 0, SEEK_SET) < 0) {
        close(message);
        return -1;
    }

    posix_spawn_file_actions_t files;
    int error = posix_spawn_file_actions_init(&files);
    if (error) {
        close(message);
        return -1;
    }
    error = posix_spawn_file_actions_adddup2(&files, message, STDIN_FILENO);
    if (!error && message != STDIN_FILENO)
        error = posix_spawn_file_actions_addclose(&files, message);
    if (!error)
        error = posix_spawn_file_actions_addopen(&files, STDOUT_FILENO, "/dev/null", O_WRONLY, 0);
    if (!error)
        error = posix_spawn_file_actions_addopen(&files, STDERR_FILENO, "/dev/null", O_WRONLY, 0);
    char *const arguments[] = {
        "xmessage", "-center", "-title", (char *)(caption ? caption : "Error"),
        "-buttons", (char *)layouts[layout].buttons,
        "-default", (char *)default_button, "-file", "-", NULL,
    };
    pid_t pid;
    if (!error)
        error = posix_spawnp(&pid, arguments[0], &files, NULL, arguments, environ);
    posix_spawn_file_actions_destroy(&files);
    close(message);
    if (error)
        return error == ENOENT ? 0 : -1;

    int status;
    pid_t finished;
    do {
        finished = waitpid(pid, &status, 0);
    } while (finished < 0 && errno == EINTR);
    if (finished < 0 || !WIFEXITED(status))
        return -1;
    int response = WEXITSTATUS(status) - 64;
    return response >= 1 && response <= 11 ? response : -1;
}

/* Win32 WriteFile reports a closed pipe to the caller. Consume a
 * SIGPIPE generated by this write so that the CRT still reaches its exit. */
static void write_crt_stderr(int fd, const char *text)
{
    sigset_t pipe_signal, previous, pending;
    sigemptyset(&pipe_signal);
    sigaddset(&pipe_signal, SIGPIPE);
    if (sigprocmask(SIG_BLOCK, &pipe_signal, &previous) != 0)
        return;

    int already_pending = sigpending(&pending) == 0 && sigismember(&pending, SIGPIPE) == 1;
    size_t length = strlen(text);
    ssize_t written;
    do {
        written = write(fd, text, length);
    } while (written < 0 && errno == EINTR);
    if (written < 0 && errno == EPIPE && !already_pending) {
        const struct timespec now = {0, 0};
        while (sigtimedwait(&pipe_signal, NULL, &now) < 0 && errno == EINTR)
            ;
    }
    sigprocmask(SIG_SETMASK, &previous, NULL);
}

/* 0049bca0. Keep the executable's message bytes and raw stderr path.
 * Only the dialog path prefixes the shortened DOS module filename. */
void rt_write_crt_message(int code)
{
    const char *text = NULL;
    for (size_t i = 0; i < sizeof(crt_error_messages) / sizeof(*crt_error_messages); ++i) {
        if (crt_error_messages[i].code == code) {
            text = crt_error_messages[i].text;
            break;
        }
    }
    if (!text)
        return;

    if (crt_errors_use_stderr()) {
        int fd = valid_descriptor(STDERR_FILENO) ? descriptors[STDERR_FILENO].host_fd : -1;
        if (fd < 0)
            fd = STDERR_FILENO;
        write_crt_stderr(fd, text);
        return;
    }
    if (code == CRT_MESSAGE_NEWLINE)
        return;

    char module[DOS_PATH_CAPACITY];
    if (!get_crt_module_filename(module, sizeof(module)))
        strcpy(module, "<program name unknown>");
    enum { PROGRAM_NAME_LIMIT = 59 };
    size_t length = strlen(module);
    char *program = module;
    if (length > PROGRAM_NAME_LIMIT) {
        program = module + length - PROGRAM_NAME_LIMIT;
        memcpy(program, "...", 3);
    }

    char message[160];
    snprintf(message, sizeof(message), "Runtime Error!\n\nProgram: %s\n\n%s", program, text);
    rt_crt_message_box_a(message, "Microsoft Visual C++ Runtime Library", 0x12010);
}

/* 0049bc60. The optional callback runs after the leading newline. */
void rt_write_crt_banner(void)
{
    if (!crt_errors_use_stderr())
        return;
    rt_write_crt_message(CRT_MESSAGE_NEWLINE);
    if (crt_message_banner_callback)
        crt_message_banner_callback();
    rt_write_crt_message(CRT_MESSAGE_BANNER);
}

/* 004984a0. This data slot points to the CRT quick-exit entry. */
_Noreturn void rt_fatal_crt_error(int code)
{
    if (crt_error_output_mode != CRT_ERROR_DIALOG)
        rt_write_crt_banner();
    rt_write_crt_message(code);
    crt_fatal_exit(255);
    __builtin_unreachable();
}

/* 00496b10. The Linux entry receives POSIX argv directly. This CRT entry
 * handles an encoded Windows command line and its wildcard markers. */
int rt_set_crt_arguments(void)
{
    get_crt_module_filename((char *)crt_module_filename, sizeof(crt_module_filename));
    crt_program_path = crt_module_filename;
    const unsigned char *command = crt_command_line && *crt_command_line ? crt_command_line : crt_module_filename;
    int slots, bytes;
    rt_parse_command_line(command, NULL, NULL, &slots, &bytes);
    size_t pointers = (size_t)slots * sizeof(*crt_argv);
    crt_argv = rt_malloc(pointers + (size_t)bytes);
    if (!crt_argv)
        rt_fatal_crt_error(CRT_ERROR_ARGUMENTS);
    unsigned char *text = (unsigned char *)(crt_argv + slots);
    rt_parse_command_line(command, crt_argv, text, &slots, &bytes);
    crt_argc = slots - 1;
    if (rt_expand_wildcard_arguments())
        rt_fatal_crt_error(CRT_ERROR_ARGUMENTS);
    return 0;
}

/* CRT startup retains its own environment array for compiler main. */
extern char **crt_environment __asm__("ccm_4441545f3030346236353538");
extern char **crt_initial_environment __asm__("ccm_4441545f3030346236353563");
extern char *crt_startup_environment __asm__("ccm_4441545f3030346236353930");
extern int crt_environment_api_mode __asm__("ccm_4441545f3030346236633938");

/* 0049b9e0. Use the host process environment as the OS source. Keep
 * the CRT's ownership and packed NUL-separated block contract.
 * O(total environment bytes) time and space. */
char *rt_get_crt_environment_block(void)
{
    if (!crt_environment_api_mode)
        crt_environment_api_mode = 1;
    if (crt_environment_api_mode != 1 && crt_environment_api_mode != 2)
        return NULL;

    size_t bytes = 1;
    for (char **entry = environ; *entry; ++entry) {
        size_t length = strlen(*entry) + 1;
        if (__builtin_add_overflow(bytes, length, &bytes))
            return NULL;
    }

    char *block = rt_malloc(bytes);
    if (!block)
        return NULL;

    char *destination = block;
    for (char **entry = environ; *entry; ++entry)
        destination = stpcpy(destination, *entry) + 1;
    *destination = 0;
    return block;
}

/* 0049b900. Windows drive-current-directory entries start with '='
 * and remain outside the environment passed to main.
 * O(total environment bytes) time and space. */
void rt_set_crt_environment(void)
{
    size_t count = 0;
    for (const char *entry = crt_startup_environment; *entry; entry += strlen(entry) + 1)
        count += *entry != '=';

    crt_environment = rt_malloc((count + 1) * sizeof(*crt_environment));
    if (!crt_environment)
        rt_fatal_crt_error(CRT_ERROR_ENVIRONMENT);

    char **destination = crt_environment;
    for (const char *entry = crt_startup_environment; *entry; entry += strlen(entry) + 1) {
        if (*entry == '=')
            continue;
        size_t size = strlen(entry) + 1;
        *destination = rt_malloc(size);
        if (!*destination)
            rt_fatal_crt_error(CRT_ERROR_ENVIRONMENT);
        memcpy(*destination++, entry, size);
    }
    rt_free(crt_startup_environment);
    *destination = NULL;
}

/* 0049e180. Duplicate the vector and its strings independently.
 * O(total environment bytes) time and space. */
char **rt_copy_crt_environment(char *const *environment)
{
    if (!environment)
        return NULL;

    size_t count = 0;
    while (environment[count])
        ++count;

    char **copy = rt_malloc((count + 1) * sizeof(*copy));
    if (!copy)
        rt_fatal_crt_error(CRT_ERROR_ENVIRONMENT);

    for (size_t i = 0; i < count; ++i)
        copy[i] = rt_strdup(environment[i]);
    copy[count] = NULL;
    return copy;
}

extern uint16_t **crt_wide_environment __asm__("ccm_4441545f3030346236353630");

int rt_set_crt_environment_value(unsigned char *assignment, int update_process);

/* 0049c160. The wide vector is independent of the narrow vector.
 * OEM conversion uses the default byte for an unavailable character. */
int rt_convert_wide_environment(void)
{
    if (!crt_wide_environment)
        return 0;
    for (uint16_t *const *entry = crt_wide_environment; *entry; ++entry) {
        size_t units = rt_wcslen(*entry) + 1;
        struct windows_encode_result result = windows_encode_units(OEM_CODE_PAGE, 0, *entry, units, NULL, 0);
        if (result.status != WINDOWS_ENCODE_OK || !result.bytes)
            return -1;
        char *assignment = rt_malloc(result.bytes);
        if (!assignment)
            return -1;
        result = windows_encode_units(OEM_CODE_PAGE, 0, *entry, units, assignment, result.bytes);
        if (result.status != WINDOWS_ENCODE_OK) {
            rt_free(assignment);
            return -1;
        }
        rt_set_crt_environment_value((unsigned char *)assignment, 0);
    }
    return 0;
}

/* 0049e120. A missing key is encoded as the negative vector length.
 * A key at index zero and a missing key in an empty vector both return zero. */
int rt_find_crt_environment(const unsigned char *name, size_t name_length)
{
    int index = 0;
    if (!crt_environment)
        return 0;
    for (; crt_environment[index]; ++index) {
        const unsigned char *entry = (const unsigned char *)crt_environment[index];
        if (!rt_mbsnbicoll(name, entry, name_length) &&
            strnlen((const char *)entry, name_length) == name_length &&
            (entry[name_length] == '=' || !entry[name_length]))
            return index;
    }
    return -index;
}

static int same_host_environment_key(const char *left, const char *right, size_t length)
{
    for (size_t i = 0; i < length; ++i)
        if (windows_ansi_uppercase[(unsigned char)left[i]] != windows_ansi_uppercase[(unsigned char)right[i]])
            return 0;
    return 1;
}

/* The Win32 process function updates names by ordinal case and
 * stores the spelling of the new assignment. POSIX keys are exact. */
static void update_host_environment(const char *name, const char *value)
{
    size_t length = strlen(name);
    char *alias = malloc(length + 1);
    if (!alias)
        return;
    if (value && setenv(name, value, 1) != 0) {
        free(alias);
        return;
    }

    for (size_t i = 0; environ && environ[i];) {
        const char *entry = environ[i];
        const char *separator = strchr(entry, '=');
        if (!separator || (size_t)(separator - entry) != length ||
            !same_host_environment_key(name, entry, length) ||
            (value && !memcmp(name, entry, length))) {
            ++i;
            continue;
        }
        memcpy(alias, entry, length);
        alias[length] = 0;
        if (unsetenv(alias) != 0)
            ++i;
    }
    free(alias);
}

/* 0049ded0. The assignment pointer belongs to the vector after a
 * successful insertion. Copy the initial vector before modifying it. */
int rt_set_crt_environment_value(unsigned char *assignment, int update_process)
{
    if (!assignment)
        return -1;
    unsigned char *separator = rt_mbschr(assignment, '=');
    if (!separator || separator == assignment)
        return -1;

    const int remove = !separator[1];
    size_t name_length = separator - assignment;
    if (crt_environment == crt_initial_environment)
        crt_environment = rt_copy_crt_environment(crt_environment);
    if (!crt_environment) {
        if (update_process && crt_wide_environment) {
            if (rt_convert_wide_environment() != 0)
                return -1;
        }
        if (!crt_environment) {
            if (remove)
                return 0;
            crt_environment = rt_malloc(sizeof(*crt_environment));
            if (!crt_environment)
                return -1;
            *crt_environment = NULL;
            if (!crt_wide_environment) {
                crt_wide_environment = rt_malloc(sizeof(*crt_wide_environment));
                if (!crt_wide_environment)
                    return -1;
                *crt_wide_environment = NULL;
            }
        }
    }

    int index = rt_find_crt_environment(assignment, name_length);
    if (index < 0 || !*crt_environment) {
        if (remove)
            return 0;
        size_t slot = index < 0 ? -(int64_t)index : index;
        char **expanded = rt_realloc(crt_environment, (slot + 2) * sizeof(*expanded));
        if (!expanded)
            return -1;
        expanded[slot] = (char *)assignment;
        expanded[slot + 1] = NULL;
        crt_environment = expanded;
    } else if (remove) {
        char **slot = &crt_environment[index];
        char **end = slot + 1;
        while (*end)
            ++end;
        rt_free(*slot);
        memmove(slot, slot + 1, (end - slot) * sizeof(*slot));
        char **smaller = rt_realloc(crt_environment, (end - crt_environment) * sizeof(*smaller));
        if (smaller)
            crt_environment = smaller;
    } else {
        crt_environment[index] = (char *)assignment;
    }

    if (update_process) {
        char *name = rt_malloc(strlen((const char *)assignment) + 2);
        if (name) {
            memcpy(name, assignment, name_length);
            name[name_length] = 0;
            update_host_environment(name, remove ? NULL : (const char *)separator + 1);
            rt_free(name);
        }
    }
    return 0;
}

/* 004990b0. Look up a key in the live narrow CRT vector. */
char *rt_getenv(const char *name)
{
    if (!crt_environment && crt_wide_environment && rt_convert_wide_environment())
        return NULL;
    if (!name || !crt_environment)
        return NULL;

    size_t size = strlen(name);
    for (char *const *entry = crt_environment; *entry; ++entry) {
        if (strnlen(*entry, size) == size && (*entry)[size] == '=' &&
            !rt_mbsnbicoll((const unsigned char *)*entry, (const unsigned char *)name, size))
            return *entry + size + 1;
    }
    return NULL;
}

static int open_existing_file(int resolved_fd, OpenRequest request, unsigned int *error)
{
    struct stat status;
    if (fstat(resolved_fd, &status) != 0) {
        *error = metadata_error(errno, 0);
        return -1;
    }
    int truncate_file = request.disposition == TRUNCATE_EXISTING ||
                        request.disposition == REPLACE_OR_CREATE;
    if (S_ISDIR(status.st_mode) ||
        (S_ISREG(status.st_mode) && !(status.st_mode & 0222) &&
         ((request.access & CRT_ACCESS_WRITE) || request.delete_on_close || truncate_file))) {
        *error = DOS_ACCESS_DENIED;
        return -1;
    }
    if (request.disposition == CREATE_NEW) {
        *error = DOS_FILE_EXISTS;
        return -1;
    }
    if (sharing_conflict(find_sharing_state(&status), request.access, request.allowed,
                         request.delete_on_close)) {
        *error = DOS_SHARING_VIOLATION;
        return -1;
    }
    char handle_name[32];
    snprintf(handle_name, sizeof(handle_name), "/proc/self/fd/%d", resolved_fd);
    int fd = open(handle_name, request.posix_flags | (truncate_file ? O_TRUNC : 0));
    if (fd < 0)
        *error = metadata_error(errno, 0);
    return fd;
}

static int open_host_file(char *host_path, OpenRequest request, unsigned int *error)
{
    size_t length = strlen(host_path);
    if (host_path[length - 1] == '/') {
        *error = DOS_PATH_NOT_FOUND;
        return -1;
    }
    char *name;
    int parent = open_dos_parent(host_path, &name, error);
    if (parent < 0)
        return -1;

    int resolved_fd = open_dos_component(parent, name, O_PATH | O_CLOEXEC, NULL);
    int fd = -1;
    if (resolved_fd >= 0) {
        fd = open_existing_file(resolved_fd, request, error);
        close(resolved_fd);
    } else if (errno == ENOENT && (request.disposition == OPEN_OR_CREATE ||
                                   request.disposition == REPLACE_OR_CREATE ||
                                   request.disposition == CREATE_NEW)) {
        fd = openat(parent, name, request.posix_flags | O_CREAT | O_EXCL, request.creation_mode);
        if (fd < 0) {
            if (errno == EEXIST && request.disposition != CREATE_NEW) {
                resolved_fd = open_dos_component(parent, name, O_PATH | O_CLOEXEC, NULL);
                if (resolved_fd >= 0) {
                    fd = open_existing_file(resolved_fd, request, error);
                    close(resolved_fd);
                } else {
                    *error = metadata_error(errno, 0);
                }
            } else {
                *error = errno == EEXIST ? DOS_FILE_EXISTS : metadata_error(errno, 0);
            }
        }
    } else {
        *error = metadata_error(errno, 0);
    }
    close(parent);
    return fd;
}

/* 0049cb40 maps MSVC access, creation, and share flags to the Linux handle.
 * Make the share decision before any operation that can truncate a file. */
int rt_sopen(const char *name, int flags, int sharing, ...)
{
    extern int default_open_mode __asm__("ccm_4441545f3030346236666430");
    extern int creation_mask __asm__("ccm_4441545f3030346236353338");

    OpenRequest request = {0};
    switch (flags & 3) {
    case 0:
        request.access = CRT_ACCESS_READ;
        request.posix_flags = O_RDONLY;
        break;
    case 1:
        request.access = CRT_ACCESS_WRITE;
        request.posix_flags = O_WRONLY;
        break;
    case 2:
        request.access = CRT_ACCESS_READ | CRT_ACCESS_WRITE;
        request.posix_flags = O_RDWR;
        break;
    default: goto invalid_flags;
    }
    switch (sharing) {
    case 0x10: request.allowed = 0; break;
    case 0x20: request.allowed = CRT_ACCESS_READ; break;
    case 0x30: request.allowed = CRT_ACCESS_WRITE; break;
    case 0x40: request.allowed = CRT_ACCESS_READ | CRT_ACCESS_WRITE; break;
    default: goto invalid_flags;
    }
    switch (flags & (CRT_OPEN_CREATE | CRT_OPEN_TRUNCATE | CRT_OPEN_EXCLUSIVE)) {
    case 0:
    case CRT_OPEN_EXCLUSIVE:
        request.disposition = OPEN_EXISTING;
        break;
    case CRT_OPEN_CREATE:
        request.disposition = OPEN_OR_CREATE;
        break;
    case CRT_OPEN_TRUNCATE:
    case CRT_OPEN_TRUNCATE | CRT_OPEN_EXCLUSIVE:
        request.disposition = TRUNCATE_EXISTING;
        break;
    case CRT_OPEN_CREATE | CRT_OPEN_TRUNCATE:
        request.disposition = REPLACE_OR_CREATE;
        break;
    default:
        request.disposition = CREATE_NEW;
        break;
    }
    if (flags & CRT_OPEN_NOINHERIT)
        request.posix_flags |= O_CLOEXEC;
    request.delete_on_close = !!(flags & CRT_OPEN_DELETE);
    request.creation_mode = 0666;
    if (flags & CRT_OPEN_CREATE) {
        va_list extra;
        va_start(extra, sharing);
        int permissions = va_arg(extra, int);
        va_end(extra);
        if (!(permissions & ~creation_mask & 0200))
            request.creation_mode = 0444;
    }

    int descriptor = rt_alloc_osfhnd();
    if (descriptor < 0) {
        native_errno = msvc_errno(EMFILE);
        native_doserrno = 0;
        return -1;
    }
    OpenFile *file = calloc(1, sizeof(*file));
    if (!file) {
        rt_dos_map_error(8);
        return -1;
    }

    unsigned int error = 0;
    char *host_path = open_host_path(name, &error);
    int fd = host_path ? open_host_file(host_path, request, &error) : -1;
    free(host_path);
    if (fd < 0) {
        free(file);
        rt_dos_map_error(error);
        return -1;
    }
    struct stat status;
    if (fstat(fd, &status) != 0) {
        error = metadata_error(errno, 0);
        goto close_on_error;
    }

    file->host_fd = fd;
    file->access = request.access;
    file->allowed = request.allowed;
    if (request.delete_on_close && S_ISREG(status.st_mode)) {
        char handle_name[32];
        snprintf(handle_name, sizeof(handle_name), "/proc/self/fd/%d", fd);
        file->delete_name = realpath(handle_name, NULL);
        if (!file->delete_name) {
            error = metadata_error(errno, 0);
            goto close_on_error;
        }
    }
    if (add_open_file(file, &status) != 0) {
        error = 8;
        goto close_on_error;
    }

    rt_set_osfhnd(descriptor, fd);
    CrtDescriptor *slot = &descriptors[descriptor];
    mark_descriptor_open(descriptor);
    slot->file = file;
    slot->text = !(flags & CRT_BINARY_MODE) &&
                 ((flags & CRT_TEXT_MODE) || default_open_mode != CRT_BINARY_MODE);
    init_descriptor_input(slot);
    if (flags & (CRT_OPEN_RANDOM | CRT_OPEN_SEQUENTIAL | CRT_OPEN_SHORT_LIVED)) {
        int advice = flags & CRT_OPEN_SEQUENTIAL ? POSIX_FADV_SEQUENTIAL :
                     flags & CRT_OPEN_RANDOM ? POSIX_FADV_RANDOM : POSIX_FADV_NOREUSE;
        (void)posix_fadvise(fd, 0, 0, advice);
    }
    if (!slot->device && !slot->pipe) {
        if (slot->text && request.access == (CRT_ACCESS_READ | CRT_ACCESS_WRITE)) {
            int32_t end_byte = rt_lseek(descriptor, -1, SEEK_END);
            if (end_byte == -1) {
                if (native_doserrno != 131)
                    goto close_descriptor_on_error;
            } else {
                unsigned char byte = 0;
                if ((!rt_read(descriptor, &byte, 1) && byte == 26 && rt_chsize(descriptor, end_byte) == -1) ||
                    rt_lseek(descriptor, 0, SEEK_SET) == -1)
                    goto close_descriptor_on_error;
            }
        }
        if (flags & CRT_OPEN_APPEND) {
            int status_flags = fcntl(fd, F_GETFL);
            if (status_flags < 0 || fcntl(fd, F_SETFL, status_flags | O_APPEND) != 0) {
                rt_dos_map_error(metadata_error(errno, 0));
                goto close_descriptor_on_error;
            }
            slot->append = 1;
        }
    }
    return descriptor;

invalid_flags:
    native_errno = msvc_errno(EINVAL);
    native_doserrno = 0;
    return -1;
close_on_error:
    close(fd);
    free(file->delete_name);
    free(file);
    rt_dos_map_error(error);
    return -1;
close_descriptor_on_error:
    rt_close(descriptor);
    return -1;
}

/* Wine resolves a final symlink and deletes its target. The regular-file
 * path uses the name obtained from the caller's directory descriptor. */
static int unlink_dos_entry(int parent, const char *name, int file)
{
    struct stat entry;
    if (fstatat(parent, name, &entry, AT_SYMLINK_NOFOLLOW) != 0)
        return -1;
    if (!S_ISLNK(entry.st_mode))
        return unlinkat(parent, name, 0);

    char descriptor[32];
    snprintf(descriptor, sizeof(descriptor), "/proc/self/fd/%d", file);
    char *target = realpath(descriptor, NULL);
    if (!target)
        return -1;
    int result = unlink(target);
    int failure = errno;
    free(target);
    errno = failure;
    return result;
}

/* Resolve the parent and the final filename with the same case rules as stat.
 * DeleteFile checks the target attributes even when the path is a symlink. */
static unsigned int unlink_dos_file(char *host_path)
{
    size_t length = strlen(host_path);
    int trailing_separator = host_path[length - 1] == '/';
    unsigned int error = 0;
    char *name;
    int parent = open_dos_parent(host_path, &name, &error);
    if (parent < 0)
        return error;

    char matched_name[NAME_MAX + 1];
    struct stat status;
    int file = open_dos_component(parent, name, O_PATH | O_CLOEXEC, matched_name);
    if (file < 0 || fstat(file, &status) != 0)
        error = metadata_error(errno, 0);
    else if (S_ISDIR(status.st_mode) || !(status.st_mode & 0222))
        error = DOS_ACCESS_DENIED;
    else if (trailing_separator)
        error = DOS_INVALID_NAME;
    else if (find_sharing_state(&status))
        error = DOS_SHARING_VIOLATION;
    else if (unlink_dos_entry(parent, matched_name, file) != 0)
        error = metadata_error(errno, 0);
    if (file >= 0)
        close(file);
    close(parent);
    return error;
}

int rt_remove(const char *name)
{
    unsigned int error = DOS_PATH_NOT_FOUND;
    if (*name) {
        if (rt_mbspbrk((const unsigned char *)name, (const unsigned char *)"<>\042|?*")) {
            error = DOS_INVALID_NAME;
        } else {
            char *resolved = resolve_dos_path(name);
            if (!resolved) {
                error = metadata_error(errno, 0);
            } else if (strlen(resolved) > DOS_PATH_CAPACITY) {
                error = DOS_ERROR_FILENAME_EXCED_RANGE;
            } else if (resolved[1] == ':') {
                int drive = tolower((unsigned char)resolved[0]);
                const char *system_root = drive == 'c' ? getenv("CCM1Q_DOS_C_ROOT") : NULL;
                if (drive == 'z' || (system_root && *system_root == '/')) {
                    for (char *slash = resolved; (slash = strchr(slash, '\\')); ++slash)
                        *slash = '/';
                    if (system_root) {
                        char *host;
                        if (asprintf(&host, "%s%s", system_root, resolved + 2) < 0) {
                            error = metadata_error(errno, 0);
                        } else {
                            error = unlink_dos_file(host);
                            free(host);
                        }
                    } else {
                        error = unlink_dos_file(resolved + 2);
                    }
                } else {
                    error = strlen(resolved) == 3 ? DOS_PATH_NOT_FOUND : DOS_FILE_NOT_FOUND;
                }
            } else if (!strncmp(resolved, "\\\\.\\", 4) && dos_device_name_length(resolved + 4)) {
                error = DOS_INVALID_PARAMETER;
            }
            free(resolved);
        }
    }
    if (!error)
        return 0;
    rt_dos_map_error(error);
    return -1;
}

int rt_access(const char *name, int mode)
{
    struct stat info = {0};
    unsigned int error = dos_file_metadata(name, 0, &info);
    if (!error && S_ISFIFO(info.st_mode))
        error = DOS_INVALID_PARAMETER;
    if (!error && (mode & 2) && !S_ISDIR(info.st_mode) && !(info.st_mode & 0222))
        error = DOS_ACCESS_DENIED;
    if (!error)
        return 0;
    rt_dos_map_error(error);
    return -1;
}

/* 0049edc0 uses the 32-bit MSVC time/file-size stat layout. */
struct win_stat32 {
    int32_t device;
    uint16_t inode, mode;
    int16_t links, user, group;
    int32_t special_device, size, access_time, modification_time, creation_time;
};
_Static_assert(sizeof(struct win_stat32) == 36 &&
               offsetof(struct win_stat32, special_device) == 16 &&
               offsetof(struct win_stat32, modification_time) == 28, "MSVC stat32 layout");

static int32_t stat_time32(time_t instant)
{
    struct tm local;
    if (!localtime_r(&instant, &local) || local.tm_year < 70 || local.tm_year > 138)
        return -1;
    return rt_local_time32(local.tm_year + 1900, local.tm_mon + 1, local.tm_mday,
                           local.tm_hour, local.tm_min, local.tm_sec, -1);
}

int rt_stat(const char *name, struct win_stat32 *result)
{
    struct stat info = {0};
    int explicit_drive = name[0] && name[1] == ':';
    if ((explicit_drive && !name[2]) || dos_file_metadata(name, 1, &info)) {
        rt_dos_map_error(DOS_FILE_NOT_FOUND);
        return -1;
    }

    int drive = explicit_drive ? (int)rt_mbctolower((uint32_t)(int8_t)name[0]) - 'a' : rt_getdrive() - 1;
    unsigned char attributes = 0;
    if (S_ISDIR(info.st_mode))
        attributes |= DOS_ATTRIBUTE_DIRECTORY;
    else if (!(info.st_mode & 0222))
        attributes |= DOS_ATTRIBUTE_READ_ONLY;

    result->device = result->special_device = drive;
    result->inode = 0;
    result->mode = rt_dos_file_mode(attributes, (const unsigned char *)name);
    result->links = 1;
    result->user = result->group = 0;
    result->size = S_ISDIR(info.st_mode) ? 0 : (int32_t)(uint32_t)info.st_size;
    result->access_time = stat_time32(info.st_atime);
    result->modification_time = stat_time32(info.st_mtime);
    result->creation_time = result->modification_time;
    return 0;
}

/* The GNU headers can redirect strtoul to C23, which accepts 0b. */
extern __typeof(strtoul) libc_strtoul_legacy __asm__("strtoul");

/* O(input prefix length) time and O(1) space. MSVC parses a 32-bit unsigned
 * magnitude before it checks the signed limit and applies the minus sign. */
uint32_t rt_strtoxl(const char *text, char **end, int radix, unsigned int flags)
{
    enum { PARSE_UNSIGNED = 1, PARSE_NEGATIVE = 2, PARSE_OVERFLOW = 4, PARSE_HAS_DIGITS = 8 };
    if (radix < 0 || radix == 1 || radix > 36) {
        if (end)
            *end = (char *)text;
        return 0;
    }

    const char *digits = text + strspn(text, " \t\n\v\f\r");
    const int parsed_minus = *digits == '-';
    if (parsed_minus || *digits == '+')
        ++digits;
    if (parsed_minus)
        flags |= PARSE_NEGATIVE;

    char *stop;
    uint32_t magnitude = 0;
    /* glibc consumes the zero of an incomplete 0x prefix. The MSVC loop
     * skips the entire prefix and considers the next byte the first digit. */
    if ((radix == 0 || radix == 16) && digits[0] == '0'
        && (digits[1] == 'x' || digits[1] == 'X') && !isxdigit((unsigned char)digits[2])) {
        stop = (char *)digits + 2;
    } else {
        const int saved_errno = errno;
        errno = 0;
        const uint32_t value = libc_strtoul_legacy(text, &stop, radix);
        if (errno == ERANGE)
            flags |= PARSE_OVERFLOW;
        errno = saved_errno;

        if (stop == text) {
            stop = (char *)digits;
        } else {
            flags |= PARSE_HAS_DIGITS;
            magnitude = parsed_minus ? -value : value;
        }
    }

    if (!(flags & PARSE_HAS_DIGITS)) {
        if (end)
            *end = (char *)text;
        return 0;
    }

    const int negative = (flags & PARSE_NEGATIVE) != 0;
    const uint32_t signed_limit = INT32_MAX + (uint32_t)negative;
    if ((flags & PARSE_OVERFLOW) || (!(flags & PARSE_UNSIGNED) && magnitude > signed_limit)) {
        native_errno = msvc_errno(ERANGE);
        magnitude = flags & PARSE_UNSIGNED ? UINT32_MAX : signed_limit;
    }
    if (end)
        *end = stop;
    return negative ? -magnitude : magnitude;
}

long rt_strtol(const char *text, char **end, int radix)
{
    return (int32_t)rt_strtoxl(text, end, radix, 0);
}

unsigned long rt_strtoul(const char *text, char **end, int radix)
{
    return rt_strtoxl(text, end, radix, 1);
}

void *rt_memmove(void *a,const void *b,size_t n){return memmove(a,b,n);}
_Noreturn void rt_quick_exit(int status);

typedef void (*SignalHandler)(int);
typedef void (*FloatingSignalHandler)(int, int);

enum {
    CRT_SIGINT = 2,
    CRT_SIGILL = 4,
    CRT_SIGFPE = 8,
    CRT_SIGSEGV = 11,
    CRT_SIGTERM = 15,
    CRT_SIGBREAK = 21,
    CRT_SIGABRT = 22,
    CRT_FPE_EXPLICIT = 140,
};
enum {
    CRT_CONTINUE_EXECUTION = -1,
    CRT_EXECUTE_HANDLER = 1,
};
#define CRT_SIGNAL_IGNORE ((SignalHandler)1)
#define CRT_SIGNAL_ERROR ((SignalHandler)-1)
#define CRT_EXCEPTION_TERMINATE_HANDLER ((SignalHandler)5)

typedef struct CrtExceptionAction {
    uint32_t status;
    int signal_number;
    SignalHandler handler;
} CrtExceptionAction;

/* The lookups can return the boundary of the action array when a key
 * matches the adjacent index word. These words are retained as data. */
typedef struct CrtExceptionTable {
    CrtExceptionAction actions[10];
    uint32_t first_floating_action;
    uint32_t floating_action_count;
    uint32_t action_count;
    int floating_subcode;
    const CrtExceptionPointers *exception_pointers;
} CrtExceptionTable;

_Static_assert(sizeof(CrtExceptionAction) == 12, "CRT exception action");
_Static_assert(offsetof(CrtExceptionTable, first_floating_action) == 0x78, "CRT exception table");
_Static_assert(offsetof(CrtExceptionTable, exception_pointers) == 0x88, "CRT exception pointers");
extern CrtExceptionTable native_exception_table __asm__("ccm_4441545f3030346236633038");
extern SignalHandler native_interrupt_handler __asm__("ccm_4441545f3030346236356134");
extern SignalHandler native_break_handler __asm__("ccm_4441545f3030346236356138");
extern SignalHandler native_abort_handler __asm__("ccm_4441545f3030346236356163");
extern SignalHandler native_terminate_handler __asm__("ccm_4441545f3030346236356230");
extern int native_console_handler_registered __asm__("ccm_4441545f3030346236356234");

enum {
    CRT_SEH_CONTINUE_EXECUTION = 0,
    CRT_SEH_CONTINUE_SEARCH = 1,
    CRT_SEH_COLLIDED_UNWIND = 3,
    CRT_SEH_UNWINDING = 2,
    CRT_SEH_EXIT_UNWIND = 4,
    CRT_SEH_UNWIND_FLAGS = CRT_SEH_UNWINDING | CRT_SEH_EXIT_UNWIND,
    CRT_SEH_NO_SCOPE = -1,
    CRT_SEH_NO_UNWIND = -2,
    CRT_JUMP_COOKIE = 0x56433230,
};

typedef struct {
    CrtSehRegistration registration;
    int enclosing_level;
    CrtSehFrame *owner;
} CrtUnwindGuard;

static _Thread_local CrtSehRegistration *volatile crt_seh_chain = CRT_SEH_END;

extern const CrtSehScope startup_scope __asm__("ccm_4441545f3030346130326230");
extern const CrtSehScope read_probe_scope __asm__("ccm_4441545f3030346130363830");
extern volatile uintptr_t nlg_destination __asm__("ccm_4441545f3030346236626634");
extern volatile uint32_t nlg_reason __asm__("ccm_4441545f3030346236626638");
extern volatile uintptr_t nlg_frame __asm__("ccm_4441545f3030346236626663");

/* 0049b31d/0049b326 publish the debugger record after obtaining the reason. */
void __attribute__((force_align_arg_pointer)) rt_record_nlg_event(uintptr_t destination,
                                                                 uint32_t reason, uintptr_t frame)
{
    nlg_reason = reason;
    nlg_destination = destination;
    nlg_frame = frame;
}

/* Read memory of this process through the kernel's access check. The CRT's
 * errno cells and the calling thread's libc errno survive both outcomes. */
static int crt_read_own_memory(uintptr_t address, void *result, size_t size)
{
    const struct iovec local = {result, size};
    const struct iovec remote = {(void *)address, size};
    int saved_errno = errno;
    ssize_t count = process_vm_readv(getpid(), &local, 1, &remote, 1, 0);
    errno = saved_errno;
    return count == (ssize_t)size;
}

/* 0049b270 gives a collided unwinder the registration to unlink. */
int rt_unwind_handler(CrtExceptionRecord *record, CrtSehRegistration *registration,
                      void *context, CrtSehRegistration **dispatcher)
{
    (void)context;
    if (!(record->flags & CRT_SEH_UNWIND_FLAGS))
        return CRT_SEH_CONTINUE_SEARCH;
    *dispatcher = registration;
    return CRT_SEH_COLLIDED_UNWIND;
}

/* 0049b2fa observes the temporary guard at the head of the chain. */
int rt_abnormal_termination(void)
{
    CrtSehRegistration *registration = crt_seh_chain;
    if (registration == CRT_SEH_END || registration->dispatch != rt_unwind_handler)
        return 0;
    const CrtUnwindGuard *guard = (const CrtUnwindGuard *)registration;
    return guard->enclosing_level == guard->owner->level;
}

/* 0049b292 advances the live scope before invoking a termination callback.
 * O(number of exited scopes) time and O(1) additional stack per invocation. */
CrtSehRegistration *rt_local_unwind(CrtSehRegistration *registration, int target_level)
{
    CrtSehFrame *frame = (CrtSehFrame *)((char *)registration - offsetof(CrtSehFrame, registration));
    CrtUnwindGuard guard = {{crt_seh_chain, rt_unwind_handler}, CRT_SEH_NO_UNWIND, frame};
    crt_seh_chain = &guard.registration;
    while (frame->level != CRT_SEH_NO_SCOPE && frame->level != target_level) {
        const CrtSehScope *scope = frame->scopes + frame->level;
        guard.enclosing_level = frame->level = scope->enclosing_level;
        if (!scope->filter) {
            rt_record_nlg_event((uintptr_t)scope->handler, frame->parent_frame[2],
                                (uintptr_t)frame->parent_frame);
            scope->handler(frame);
        }
    }
    crt_seh_chain = guard.registration.previous;
    return registration;
}

/* 0049ec20 unwinds through the Win32 registrations. The i386 import used by
 * 0049b250 resumes its call site with the supplied result in EAX. Scope
 * dispatchers in this image only inspect the record and registration. */
void *__attribute__((stdcall)) rt_rtl_unwind(CrtSehRegistration *target, void *target_ip,
                                            CrtExceptionRecord *record, void *result)
{
    (void)target_ip;
    CrtExceptionRecord unwind = {.status = 0xc0000027, .address = __builtin_return_address(0)};
    if (!record)
        record = &unwind;
    record->flags |= CRT_SEH_UNWINDING | (target ? 0 : CRT_SEH_EXIT_UNWIND);
    CrtSehRegistration *registration = crt_seh_chain;
    while (registration != CRT_SEH_END && registration != target) {
        if (target && (uintptr_t)registration > (uintptr_t)target)
            rt_quick_exit((int)0xc0000029);
        CrtSehRegistration *collision = NULL;
        int disposition = registration->dispatch(record, registration, NULL, &collision);
        if (disposition == CRT_SEH_COLLIDED_UNWIND)
            registration = collision;
        else if (disposition != CRT_SEH_CONTINUE_SEARCH)
            rt_quick_exit((int)0xc0000026);
        registration = registration->previous;
        crt_seh_chain = registration;
    }
    return result;
}

/* 0049b250 supplies the no-record and zero-return form of RtlUnwind. */
void rt_global_unwind(CrtSehRegistration *target)
{
    rt_rtl_unwind(target, NULL, NULL, NULL);
}

/* 0049bb7c searches the scope table from the innermost scope. A taken
 * filter unwinds to the chosen level before entering its handler. */
int rt_except_handler3(CrtExceptionRecord *record, CrtSehRegistration *registration,
                       void *context, CrtSehRegistration **dispatcher)
{
    (void)dispatcher;
    if (record->flags & CRT_SEH_UNWIND_FLAGS) {
        rt_local_unwind(registration, CRT_SEH_NO_SCOPE);
        return CRT_SEH_CONTINUE_SEARCH;
    }

    CrtSehFrame *frame = (CrtSehFrame *)((char *)registration - offsetof(CrtSehFrame, registration));
    CrtExceptionPointers pointers = {record, context};
    const CrtExceptionPointers *previous = frame->exception;
    frame->exception = &pointers;
    int disposition = CRT_SEH_CONTINUE_SEARCH;
    for (int level = frame->level; level != CRT_SEH_NO_SCOPE;
         level = frame->scopes[level].enclosing_level) {
        const CrtSehScope *scope = frame->scopes + level;
        if (!scope->filter)
            continue;
        int decision = scope->filter(frame);
        if (decision < 0) {
            disposition = CRT_SEH_CONTINUE_EXECUTION;
            break;
        }
        if (!decision)
            continue;
        rt_global_unwind(registration);
        rt_local_unwind(registration, level);
        rt_record_nlg_event((uintptr_t)scope->handler, frame->parent_frame[2],
                            (uintptr_t)frame->parent_frame);
        frame->level = scope->enclosing_level;
        scope->handler(frame);
    }
    frame->exception = previous;
    return disposition;
}

/* 0049b37c filters STATUS_ACCESS_VIOLATION for the single-byte probe. */
int rt_probe_access_filter(CrtSehFrame *frame)
{
    return frame->exception->record->status == 0xc0000005;
}

/* 0049b390 is the probe's failure continuation. */
void rt_probe_access_handler(CrtSehFrame *frame)
{
    *(int *)frame->payload = 0;
}

/* 0049b340 touches one byte even on a page boundary. An inaccessible byte
 * activates the PE scope above after the kernel rejects the read. */
int __attribute__((stdcall)) rt_probe_read4(const void *address)
{
    unsigned char byte;
    if (crt_read_own_memory((uintptr_t)address, &byte, sizeof(byte)))
        return 1;

    int readable = 1;
    CrtSehFrame frame = {
        .registration = {crt_seh_chain, rt_except_handler3},
        .scopes = &read_probe_scope,
        .level = 0,
        .parent_frame = {0, 0, (uintptr_t)address},
        .payload = &readable,
    };
    CrtExceptionRecord exception = {
        .status = 0xc0000005, .address = rt_probe_read4,
        .parameter_count = 2, .information = {0, (uintptr_t)address},
    };
    crt_seh_chain = &frame.registration;
    rt_except_handler3(&exception, &frame.registration, NULL, NULL);
    crt_seh_chain = frame.registration.previous;
    return readable;
}

/* 0049bc39 is the stdcall unwind callback used by an extended jump buffer. */
CrtSehRegistration *__attribute__((stdcall)) rt_seh_longjmp_unwind(const CrtJumpBuffer *jump)
{
    return rt_local_unwind(jump->registration, jump->level);
}

/* 0049795c, after saving the hardware continuation in linux_jmp_v1.s. The
 * no-extra-args form is the compiler's sole call site (004184a6). */
int __attribute__((force_align_arg_pointer)) rt_save_jump_seh(CrtJumpBuffer *jump, unsigned int extras, ...)
{
    jump->cookie = CRT_JUMP_COOKIE;
    jump->unwind = NULL;
    jump->registration = crt_seh_chain;
    jump->level = CRT_SEH_NO_SCOPE;
    if (jump->registration == CRT_SEH_END)
        return 0;
    if (!extras) {
        /* The native fast path reads the fourth registration word. */
        memcpy(&jump->level, (const char *)jump->registration + 12, sizeof(jump->level));
    } else {
        va_list data;
        va_start(data, extras);
        jump->unwind = va_arg(data, CrtJumpUnwind *);
        if (extras == 1) {
            /* The one-extra-word form reads the word following the first
             * twelve bytes at the supplied callback address. */
            memcpy(&jump->level, (const char *)((uintptr_t)jump->unwind + 12), sizeof(jump->level));
        } else {
            jump->level = va_arg(data, int);
            unsigned int count = extras - 2;
            if (count > sizeof(jump->unwind_data) / sizeof(jump->unwind_data[0]))
                count = sizeof(jump->unwind_data) / sizeof(jump->unwind_data[0]);
            for (unsigned int i = 0; i < count; ++i)
                jump->unwind_data[i] = va_arg(data, uint32_t);
        }
        va_end(data);
    }
    return 0;
}

/* 004979d8 unwinds before the register continuation is restored. Linux can
 * use EBP as a general register, so consult its debug word only when readable. */
void __attribute__((force_align_arg_pointer)) rt_prepare_longjmp(const CrtJumpBuffer *jump)
{
    if (jump->registration != crt_seh_chain)
        rt_global_unwind(jump->registration);
    if (jump->registration) {
        if (rt_probe_read4(&jump->cookie) && jump->cookie == CRT_JUMP_COOKIE) {
            if (jump->unwind)
                jump->unwind(jump);
        } else {
            rt_local_unwind(jump->registration, jump->level);
        }
    }
    uint32_t reason = 0;
    if (!crt_read_own_memory(jump->ebp + 8, &reason, sizeof(reason)))
        reason = 0;
    rt_record_nlg_event(jump->eip, reason, jump->ebp);
}

void *rt_lookup_signal_action(int signal_number)
{
    CrtExceptionAction *action = native_exception_table.actions;
    CrtExceptionAction *end = action + native_exception_table.action_count;
    for (; action < end; ++action)
        if (action->signal_number == signal_number)
            return action;
    return (uint32_t)signal_number == native_exception_table.floating_action_count ? end : NULL;
}

void *rt_lookup_exception_action(uint32_t status)
{
    CrtExceptionAction *action = native_exception_table.actions;
    CrtExceptionAction *end = action + native_exception_table.action_count;
    for (; action < end; ++action)
        if (action->status == status)
            return action;
    return status == native_exception_table.first_floating_action ? end : NULL;
}

static SignalHandler *crt_user_signal_slot(int signal_number)
{
    switch (signal_number) {
    case CRT_SIGINT: return &native_interrupt_handler;
    case CRT_SIGBREAK: return &native_break_handler;
    case CRT_SIGABRT: return &native_abort_handler;
    case CRT_SIGTERM: return &native_terminate_handler;
    }
    return NULL;
}

static void call_crt_exception_handler(CrtExceptionAction *action, int subcode,
                                       const CrtExceptionPointers *pointers)
{
    SignalHandler handler = action->handler;
    const CrtExceptionPointers *previous = native_exception_table.exception_pointers;
    native_exception_table.exception_pointers = pointers;
    if (action->signal_number == CRT_SIGFPE) {
        int saved = native_exception_table.floating_subcode;
        native_exception_table.floating_subcode = subcode;
        CrtExceptionAction *entry = native_exception_table.actions + native_exception_table.first_floating_action;
        for (uint32_t i = 0; i < native_exception_table.floating_action_count; ++i)
            entry[i].handler = NULL;
        /* The Win32 cdecl ABI permits the floating handler to accept a second word. */
        ((FloatingSignalHandler)handler)(CRT_SIGFPE, subcode);
        native_exception_table.floating_subcode = saved;
    } else {
        action->handler = NULL;
        handler(action->signal_number);
    }
    native_exception_table.exception_pointers = previous;
}

int __attribute__((stdcall)) rt_capture_console_event(unsigned int event)
{
    int signal_number = event == 0 ? CRT_SIGINT : CRT_SIGBREAK;
    SignalHandler *slot = crt_user_signal_slot(signal_number);
    SignalHandler handler = *slot;
    if (!handler)
        return 0;
    if (handler != CRT_SIGNAL_IGNORE) {
        *slot = NULL;
        handler(signal_number);
    }
    return 1;
}

int rt_raise_signal(int signal_number)
{
    SignalHandler *slot = crt_user_signal_slot(signal_number);
    CrtExceptionAction *action = NULL;
    if (!slot) {
        if (signal_number != CRT_SIGILL && signal_number != CRT_SIGFPE && signal_number != CRT_SIGSEGV)
            return -1;
        action = rt_lookup_signal_action(signal_number);
        slot = &action->handler;
    }

    SignalHandler handler = *slot;
    if (!handler)
        rt_quick_exit(3);
    if (handler == CRT_SIGNAL_IGNORE)
        return 0;
    if (action) {
        call_crt_exception_handler(action, CRT_FPE_EXPLICIT, NULL);
    } else {
        *slot = NULL;
        handler(signal_number);
    }
    return 0;
}

/* Subcodes of the seven floating point records in the PE action table. */
static int crt_floating_subcode(uint32_t status)
{
    static const unsigned char codes[] = {130, 131, 134, 129, 132, 138, 133};
    if (status >= 0xc000008d && status <= 0xc0000093)
        return codes[status - 0xc000008d];
    return native_exception_table.floating_subcode;
}

int rt_exception_filter(uint32_t status, const CrtExceptionPointers *pointers)
{
    CrtExceptionAction *action = rt_lookup_exception_action(status);
    if (!action || (void *)action == &native_exception_table.first_floating_action || !action->handler) {
        /* The compiler's top-level filter delegates unhandled faults to the
         * process disposition. A control-C exit uses Windows exit code one. */
        if (pointers && pointers->record && pointers->record->status == 0xc000013a)
            _Exit(1);
        return CRT_EXECUTE_HANDLER;
    }
    if (action->handler == CRT_EXCEPTION_TERMINATE_HANDLER) {
        action->handler = NULL;
        return CRT_EXECUTE_HANDLER;
    }
    if (action->handler != CRT_SIGNAL_IGNORE)
        call_crt_exception_handler(action, crt_floating_subcode(status), pointers);
    return CRT_CONTINUE_EXECUTION;
}

/* 0049845f and 0049847a are the filter and handler in startup's PE scope. */
int rt_startup_exception_filter(CrtSehFrame *frame)
{
    return rt_exception_filter(frame->exception->record->status, frame->exception);
}

_Noreturn void rt_startup_exception_handler(CrtSehFrame *frame)
{
    rt_quick_exit((int)frame->exception->record->status);
}

static uint32_t crt_status_for_host_fault(int host_signal, int reason)
{
    if (host_signal == SIGSEGV)
        return 0xc0000005;
    if (host_signal == SIGILL)
        return reason == ILL_PRVOPC || reason == ILL_PRVREG ? 0xc0000096 : 0xc000001d;
    if (host_signal == SIGFPE) {
        switch (reason) {
        case FPE_FLTDIV: return 0xc000008e;
        case FPE_FLTRES: return 0xc000008f;
        case FPE_FLTINV: return 0xc0000090;
        case FPE_FLTOVF: return 0xc0000091;
        case FPE_FLTUND: return 0xc0000093;
        case FPE_INTDIV: return 0xc0000094;
        case FPE_INTOVF: return 0xc0000095;
        }
    }
    return 0;
}

static int host_signal_for_crt(int signal_number)
{
    switch (signal_number) {
    case CRT_SIGINT: return SIGINT;
    case CRT_SIGILL: return SIGILL;
    case CRT_SIGFPE: return SIGFPE;
    case CRT_SIGSEGV: return SIGSEGV;
    case CRT_SIGTERM: return SIGTERM;
    case CRT_SIGBREAK: return SIGQUIT;
    case CRT_SIGABRT: return SIGABRT;
    }
    return 0;
}

static void crt_host_signal_handler(int host_signal, siginfo_t *information, void *context)
{
    uint32_t status = crt_status_for_host_fault(host_signal, information->si_code);
    if (information->si_code > 0 && (host_signal == SIGILL || host_signal == SIGFPE || host_signal == SIGSEGV)) {
        if (status) {
            CrtExceptionRecord record = {.status = status, .address = information->si_addr};
            for (CrtSehRegistration *frame = crt_seh_chain; frame != CRT_SEH_END; frame = frame->previous) {
                CrtSehRegistration *dispatcher = NULL;
                if (frame->dispatch(&record, frame, context, &dispatcher) == CRT_SEH_CONTINUE_EXECUTION)
                    return;
            }
        }
    } else if (host_signal == SIGINT || host_signal == SIGQUIT) {
        if (rt_capture_console_event(host_signal == SIGQUIT))
            return;
    } else {
        int number = host_signal == SIGABRT ? CRT_SIGABRT : host_signal;
        SignalHandler *slot = crt_user_signal_slot(number);
        CrtExceptionAction *action = slot ? NULL : rt_lookup_signal_action(number);
        if ((slot && *slot) || (action && action->handler)) {
            rt_raise_signal(number);
            return;
        }
    }

    struct sigaction action = {.sa_handler = SIG_DFL};
    sigemptyset(&action.sa_mask);
    sigaction(host_signal, &action, NULL);
    kill(getpid(), host_signal);
}

static void crt_install_startup_fault_handlers(void)
{
    /* A scope callback can leave the signal frame via longjmp. Keep the
     * fault unblocked across that transfer, as on Win32. */
    struct sigaction action = {
        .sa_sigaction = crt_host_signal_handler, .sa_flags = SA_RESTART | SA_SIGINFO | SA_NODEFER,
    };
    sigemptyset(&action.sa_mask);
    sigaction(SIGILL, &action, NULL);
    sigaction(SIGFPE, &action, NULL);
    sigaction(SIGSEGV, &action, NULL);
}

SignalHandler rt_signal(int signal_number, SignalHandler handler)
{
    int host = host_signal_for_crt(signal_number);
    if (!host || handler == (SignalHandler)3 || handler == (SignalHandler)4) {
        native_errno = EINVAL;
        return CRT_SIGNAL_ERROR;
    }

    struct sigaction action = {.sa_flags = SA_RESTART};
    sigemptyset(&action.sa_mask);
    if (!handler && crt_user_signal_slot(signal_number)) {
        action.sa_handler = SIG_DFL;
    } else if (handler == CRT_SIGNAL_IGNORE && crt_user_signal_slot(signal_number)) {
        action.sa_handler = SIG_IGN;
    } else {
        action.sa_sigaction = crt_host_signal_handler;
        action.sa_flags |= SA_SIGINFO;
        if (!crt_user_signal_slot(signal_number))
            action.sa_flags |= SA_NODEFER;
    }

    sigset_t affected, previous;
    sigemptyset(&affected);
    sigaddset(&affected, host);
    if (sigprocmask(SIG_BLOCK, &affected, &previous) != 0) {
        native_errno = EINVAL;
        return CRT_SIGNAL_ERROR;
    }
    SignalHandler old = CRT_SIGNAL_ERROR;
    if (sigaction(host, &action, NULL) == 0) {
        SignalHandler *slot = crt_user_signal_slot(signal_number);
        if (slot) {
            old = *slot;
            *slot = handler;
            if (signal_number == CRT_SIGINT || signal_number == CRT_SIGBREAK)
                native_console_handler_registered = 1;
        } else {
            CrtExceptionAction *entry = rt_lookup_signal_action(signal_number);
            CrtExceptionAction *end = native_exception_table.actions + native_exception_table.action_count;
            old = entry->handler;
            for (; entry < end && entry->signal_number == signal_number; ++entry)
                entry->handler = handler;
        }
    } else {
        native_errno = EINVAL;
    }
    sigprocmask(SIG_SETMASK, &previous, NULL);
    return old;
}

typedef void (*CrtInitializer)(void);
extern CrtInitializer crt_optional_initializer __asm__("ccm_4441545f3030346265656530");
extern CrtInitializer crt_c_initializers[3] __asm__("ccm_4441545f3030346131303038");
extern CrtInitializer crt_cpp_initializers[1] __asm__("ccm_4441545f3030346131303030");
extern CrtInitializer crt_pre_terminators[3] __asm__("ccm_4441545f3030346131303138");
extern CrtInitializer crt_terminators[1] __asm__("ccm_4441545f3030346131303238");
extern CrtInitializer *crt_exit_callbacks __asm__("ccm_4441545f3030346265656463");
extern CrtInitializer *crt_exit_callbacks_end __asm__("ccm_4441545f3030346265656438");
extern unsigned char crt_exit_returns __asm__("ccm_4441545f3030346236353730");
extern int crt_exit_started __asm__("ccm_4441545f3030346236353734");
extern int crt_exit_complete __asm__("ccm_4441545f3030346236353738");
extern int native_conin __asm__("ccm_4441545f3030346236653938");
extern int native_conout __asm__("ccm_4441545f3030346236653963");

static void import_crt_descriptor(int fd, int flags)
{
    CrtDescriptor *descriptor = &descriptors[fd];
    descriptor->host_fd = fd;
    descriptor->text = fd < 3;
    descriptor->append = (flags & O_APPEND) != 0;
    init_descriptor_input(descriptor);
    mark_descriptor_open(fd);
    if ((unsigned int)fd >= descriptor_limit)
        descriptor_limit = ((unsigned int)fd / CRT_DESCRIPTOR_BLOCK + 1) * CRT_DESCRIPTOR_BLOCK;
}

/* Linux exec inherits usable descriptors directly. The CRT's logical
 * descriptors use the same numbers on entry and grow in blocks of 32. */
unsigned int rt_init_io(void)
{
    memset(descriptors, 0, sizeof(descriptors));
    memset(occupied_descriptors, 0, sizeof(occupied_descriptors));
    full_descriptor_blocks = 0;
    descriptor_limit = CRT_DESCRIPTOR_BLOCK;
    for (unsigned int fd = 0; fd < CRT_DESCRIPTOR_LIMIT; ++fd)
        descriptors[fd].host_fd = -1;

    for (int fd = 0; fd < 3; ++fd) {
        int flags = fcntl(fd, F_GETFL);
        if (flags >= 0) {
            import_crt_descriptor(fd, flags);
        } else {
            descriptors[fd].text = descriptors[fd].device = 1;
            mark_descriptor_open(fd);
        }
    }

    DIR *directory = opendir("/proc/self/fd");
    if (directory) {
        int directory_fd = dirfd(directory);
        struct dirent *entry;
        while ((entry = readdir(directory)) != NULL) {
            char *end;
            long fd = strtol(entry->d_name, &end, 10);
            if (*end || fd < 3 || fd >= CRT_DESCRIPTOR_LIMIT || fd == directory_fd)
                continue;
            int flags = fcntl((int)fd, F_GETFL);
            if (flags >= 0)
                import_crt_descriptor((int)fd, flags);
        }
        closedir(directory);
    } else {
        for (int fd = 3; fd < CRT_DESCRIPTOR_LIMIT; ++fd) {
            int flags = fcntl(fd, F_GETFL);
            if (flags >= 0)
                import_crt_descriptor(fd, flags);
        }
    }
    return descriptor_limit;
}

intptr_t rt_init_stdio(void)
{
    if (!crt_stream_count)
        crt_stream_count = CRT_STREAM_LIMIT;
    else if ((int)crt_stream_count < CRT_INITIAL_STREAMS)
        crt_stream_count = CRT_INITIAL_STREAMS;

    windows_streams = rt_calloc(crt_stream_count, sizeof(*windows_streams));
    if (!windows_streams) {
        crt_stream_count = CRT_INITIAL_STREAMS;
        windows_streams = rt_calloc(crt_stream_count, sizeof(*windows_streams));
        if (!windows_streams)
            rt_fatal_crt_error(CRT_ERROR_STDIO);
    }

    for (size_t slot = 0; slot < CRT_INITIAL_STREAMS; ++slot)
        windows_streams[slot] = &crt_initial_streams[slot];
    for (int fd = 0; fd < 3; ++fd)
        if (descriptors[fd].host_fd < 0)
            crt_initial_streams[fd].file = -1;
    return descriptors[2].host_fd;
}

void rt_run_initializers(const CrtInitializer *first, const CrtInitializer *end)
{
    for (; first < end; ++first)
        if (*first)
            (*first)();
}

void rt_init_crt(void)
{
    if (crt_optional_initializer)
        crt_optional_initializer();
    rt_run_initializers(crt_c_initializers, crt_c_initializers + 3);
    rt_run_initializers(crt_cpp_initializers, crt_cpp_initializers + 1);
}

int rt_end_stdio(void)
{
    int flushed = rt_flushall();
    return crt_exit_returns ? rt_fcloseall() : flushed;
}

intptr_t rt_terminate_console(void)
{
    if (native_conout != -1 && native_conout != -2)
        close(native_conout);
    if (native_conin == -1 || native_conin == -2)
        return native_conin;
    return close(native_conin) == 0;
}

void rt_do_exit(unsigned int status, int quick, int return_to_caller)
{
    if (crt_exit_complete == 1)
        _Exit((int)status);
    crt_exit_started = 1;
    crt_exit_returns = (unsigned char)return_to_caller;

    if (!quick) {
        if (crt_exit_callbacks) {
            for (CrtInitializer *callback = crt_exit_callbacks_end; callback > crt_exit_callbacks;) {
                --callback;
                if (*callback)
                    (*callback)();
            }
        }
        rt_run_initializers(crt_pre_terminators, crt_pre_terminators + 3);
    }
    rt_run_initializers(crt_terminators, crt_terminators + 1);
    if (!return_to_caller) {
        crt_exit_complete = 1;
        close_remaining_crt_files();
        if (quick)
            _Exit((int)status);
        exit((int)status);
    }
}

_Noreturn void rt_exit(int status)
{
    rt_do_exit((unsigned int)status, 0, 0);
    __builtin_unreachable();
}

_Noreturn void rt_quick_exit(int status)
{
    rt_do_exit((unsigned int)status, 1, 0);
    __builtin_unreachable();
}

unsigned int __attribute__((stdcall)) rt_GetCurrentProcessId(void){return (unsigned int)getpid();}
int __attribute__((stdcall)) rt_initconin(void){native_conin=open("/dev/tty",O_RDWR|O_NONBLOCK);return native_conin;}
int __attribute__((stdcall)) rt_GetConsoleMode(int fd,unsigned int *mode){if(!isatty(fd))return 0;*mode=7;return 1;}
int __attribute__((stdcall)) rt_GetNumberOfConsoleInputEvents(int fd,unsigned int *count){int n=0;if(ioctl(fd,FIONREAD,&n))return 0;*count=(unsigned int)n;return 1;}
int __attribute__((stdcall)) rt_ReadConsoleInputA(int fd,void *records,unsigned int count,unsigned int *read_count){
 *read_count=0;if(!count)return 1;unsigned char c;if(read(fd,&c,1)!=1)return 0;
 unsigned char *p=records;memset(p,0,20);*(uint16_t*)p=1;*(uint32_t*)(p+4)=1;
 *(uint16_t*)(p+8)=1;*(uint16_t*)(p+10)=c;p[14]=c;*read_count=1;return 1;
}
void rt_qsort(void *p,size_t count,size_t size,int(*compare)(const void*,const void*)){qsort(p,count,size,compare);}
/* 00498ff0 accumulates modulo 32 bits and leaves CRT errno untouched. */
long rt_atol(const char *text)
{
    const unsigned char *digits = (const unsigned char *)text;
    while (rt_isctype(*digits, 8))
        ++digits;
    int sign = *digits;
    if (sign == '-' || sign == '+')
        ++digits;
    uint32_t value = 0;
    while (rt_isctype(*digits, 4))
        value = value * 10u + *digits++ - '0';
    return (int32_t)(sign == '-' ? 0u - value : value);
}
extern int native_console_pending __asm__("ccm_4441545f3030346236396230");
/* Used by the raw keyboard path when it reads a Ctrl-C byte. */
void rt_raise_console_interrupt(void)
{
    rt_raise_signal(CRT_SIGINT);
}

/* CRT streams retain the original ILP32 descriptor slot. */
int rt_fileno(const WinFile *stream)
{
    return stream->file;
}

int rt_isatty(int descriptor)
{
    struct stat status;
    return fstat(descriptor, &status) == 0 && S_ISCHR(status.st_mode) ? 0x40 : 0;
}

static int console_enter_raw(int descriptor, struct termios *saved)
{
    if (tcgetattr(descriptor, saved) != 0)
        return -1;
    struct termios direct = *saved;
    cfmakeraw(&direct);
    return tcsetattr(descriptor, TCSANOW, &direct);
}

/* Test the Linux queue without consuming the next character. */
int rt_console_event_available(int descriptor)
{
    struct termios saved;
    if (console_enter_raw(descriptor, &saved) != 0)
        return 0;
    struct pollfd fd = { .fd = descriptor, .events = POLLIN };
    int ready = poll(&fd, 1, 0) > 0 && (fd.revents & POLLIN);
    tcsetattr(descriptor, TCSANOW, &saved);
    return ready;
}

/* 00499350. Console scan codes index the four code pairs in the PE data.
 * The enhanced table adds a 16-bit scan number before each set of pairs. */
struct win_key_event {
    int32_t down;
    uint16_t count, virtual_key, scan_code, character;
    uint32_t controls;
};
_Static_assert(sizeof(struct win_key_event) == 16 &&
               offsetof(struct win_key_event, controls) == 12, "Win32 KEY_EVENT_RECORD");

extern const struct extended_key_map extended_key_map[12] __asm__("ccm_4441545f3030346236363730");
extern const unsigned char normal_key_map[89][4][2] __asm__("ccm_4441545f3030346236366538");

const unsigned char *rt_get_extended_keycode(const struct win_key_event *key)
{
    unsigned int column = key->controls & 3 ? 3 : key->controls & 12 ? 2 : key->controls & 16 ? 1 : 0;
    if (key->controls & 0x100) {
        for (size_t i = 0; i < sizeof(extended_key_map) / sizeof(*extended_key_map); ++i) {
            if (extended_key_map[i].scan_code == key->scan_code)
                return extended_key_map[i].code[column];
        }
        return NULL;
    }
    if (key->scan_code >= sizeof(normal_key_map) / sizeof(*normal_key_map))
        return NULL;
    const unsigned char *pair = normal_key_map[key->scan_code][column];
    return ((!pair[0] || pair[0] == 224) && pair[1]) ? pair : NULL;
}

static int console_read_byte(int timeout)
{
    struct pollfd fd = { .fd = native_conin, .events = POLLIN };
    unsigned char key;
    if (poll(&fd, 1, timeout) <= 0 || read(native_conin, &key, 1) != 1)
        return -1;
    return key;
}

/* The terminal sends CSI or SS3, and the CRT consumes DOS scan codes. The
 * original PE table selects normal, Shift, Ctrl and Alt bytes. */
static const unsigned char *console_escape_key(const char *sequence)
{
    static const unsigned char arrow_scan[] = {72, 80, 77, 75};
    static const unsigned char numbered_scan[25] = {
        [2]=82, [3]=83, [5]=73, [6]=81, [15]=63, [17]=64, [18]=65, [19]=66,
        [20]=67, [21]=68, [23]=87, [24]=88,
    };

    const char *parameters = sequence + 1;
    char *end;
    unsigned long number = strtoul(parameters, &end, 10);
    unsigned long modifier = 1;
    if (*end == ';')
        modifier = strtoul(end + 1, &end, 10);
    if (!*end || end[1] || !modifier || modifier > 8)
        return NULL;

    struct win_key_event key = {0};
    unsigned int modifiers = (unsigned int)modifier - 1;
    if (modifiers & 1)
        key.controls |= 16;
    if (modifiers & 2)
        key.controls |= 2;
    if (modifiers & 4)
        key.controls |= 8;

    if (*end >= 'A' && *end <= 'D' && number <= 1) {
        /* Wine's terminal path reports the unshifted and Ctrl cursor keys. */
        if (modifiers != 0 && modifiers != 4)
            return NULL;
        key.scan_code = arrow_scan[*end - 'A'];
    } else if (*end == 'H' && number <= 1) {
        key.scan_code = 71;
    } else if (*end == 'F' && number <= 1) {
        key.scan_code = 79;
    } else if (*end >= 'P' && *end <= 'S' && number <= 1) {
        key.scan_code = 59 + *end - 'P';
    } else if (*end == '~' && number < sizeof(numbered_scan)) {
        key.scan_code = numbered_scan[number];
    }
    return key.scan_code ? rt_get_extended_keycode(&key) : NULL;
}

/* 00499150. Temporarily enter raw terminal mode and resolve a key. An
 * escape prefix gets a short wait so a literal Escape remains usable. */
int rt_getch(void)
{
    if (native_console_pending != -1) {
        int pending = (unsigned char)native_console_pending;
        native_console_pending = -1;
        return pending;
    }
    if (native_conin == -2)
        rt_initconin();
    if (native_conin < 0)
        return -1;

    struct termios saved;
    if (console_enter_raw(native_conin, &saved) != 0)
        return -1;
    int result;
    for (;;) {
        result = console_read_byte(-1);
        if (result != '\033')
            break;
        int prefix = console_read_byte(30);
        if (prefix == -1)
            break;

        if (prefix != '[' && prefix != 'O') {
            native_console_pending = prefix;
            break;
        }
        char sequence[12] = {(char)prefix};
        for (size_t i = 1; i < sizeof(sequence) - 1; ++i) {
            int byte = console_read_byte(30);
            if (byte < 0)
                break;
            sequence[i] = (char)byte;
            if (byte >= '@' && byte <= '~') {
                sequence[i + 1] = '\0';
                break;
            }
        }
        if (strcmp(sequence, "[Z") == 0) {
            result = '\t';
            break;
        }
        const unsigned char *pair = console_escape_key(sequence);
        if (pair) {
            result = pair[0];
            native_console_pending = pair[1];
            break;
        }
    }
    tcsetattr(native_conin, TCSANOW, &saved);
    if (result == '\r')
        return '\n';
    if (result == '\177')
        return '\b';
    if (result >= 128 && native_console_pending == -1)
        return result & 127; /* The reference console is captured in the C locale. */
    return result;
}

int rt_atoi(const char *text)
{
    return (int)rt_atol(text);
}

/* CRT time32 data from the layouts used by 0049b650 and 0049e450. */
extern int32_t crt_timezone_seconds __asm__("ccm_4441545f3030346236656538");
extern int crt_daylight __asm__("ccm_4441545f3030346236656563");
extern int32_t crt_daylight_bias __asm__("ccm_4441545f3030346236656630");
extern int crt_zone_initialized __asm__("ccm_4441545f3030346236666134");
extern int crt_zone_from_os __asm__("ccm_4441545f3030346263333330");
extern int32_t crt_dst_start_year __asm__("ccm_4441545f3030346236663838");
extern int32_t crt_dst_start_day __asm__("ccm_4441545f3030346236663863");
extern int32_t crt_dst_start_ms __asm__("ccm_4441545f3030346236663930");
extern int32_t crt_dst_end_year __asm__("ccm_4441545f3030346236663938");
extern int32_t crt_dst_end_day __asm__("ccm_4441545f3030346236663963");
extern int32_t crt_dst_end_ms __asm__("ccm_4441545f3030346236666130");
extern const int crt_regular_month_end[13] __asm__("ccm_4441545f3030346237303338");
extern const int crt_leap_month_end[13] __asm__("ccm_4441545f3030346237303030");
extern SdsCrtTm32 crt_calendar_buffer __asm__("ccm_4441545f3030346236666438");
extern SdsCrtTimeb32 crt_clock_epoch __asm__("ccm_4441545f3030346236353830");

static char crt_standard_name[64] = "PST";
static char crt_daylight_name[64] = "PDT";
char *rt_timezone_names[2] = {crt_standard_name, crt_daylight_name};
static char *cached_crt_timezone;

/* 0049d1f0. TZ is the old three-character CRT syntax. The OS branch
 * uses the local timezone supplied by glibc. A zone without dates for
 * daylight transitions leaves the CRT defaults in place. */
void rt_tzset(void)
{
    crt_zone_from_os = 0;
    crt_dst_start_year = crt_dst_end_year = -1;
    const char *zone = getenv("TZ");
    if (!zone) {
        tzset();
        if (daylight) {
            crt_zone_from_os = 1;
            crt_timezone_seconds = timezone;
            crt_daylight = 1;
            snprintf(rt_timezone_names[0], sizeof(crt_standard_name), "%s", tzname[0]);
            snprintf(rt_timezone_names[1], sizeof(crt_daylight_name), "%s", tzname[1]);
        }
        return;
    }
    if (!*zone || (cached_crt_timezone && strcmp(zone, cached_crt_timezone) == 0))
        return;

    free(cached_crt_timezone);
    cached_crt_timezone = strdup(zone);
    if (!cached_crt_timezone)
        return;

    size_t standard_length = strnlen(zone, 3);
    strncpy(rt_timezone_names[0], zone, 3);
    rt_timezone_names[0][3] = '\0';
    const char *offset = zone + standard_length;
    int negative = *offset == '-';
    if (negative)
        ++offset;

    uint32_t bias = (uint32_t)rt_atol(offset) * 3600u;
    offset += strspn(offset, "+0123456789");
    if (*offset == ':') {
        bias += (uint32_t)rt_atol(++offset) * 60u;
        offset += strspn(offset, "0123456789");
        if (*offset == ':') {
            bias += (uint32_t)rt_atol(++offset);
            offset += strspn(offset, "0123456789");
        }
    }
    crt_timezone_seconds = (int32_t)(negative ? 0u - bias : bias);
    crt_daylight = (signed char)*offset;
    if (crt_daylight) {
        strncpy(rt_timezone_names[1], offset, 3);
        rt_timezone_names[1][3] = '\0';
    } else {
        rt_timezone_names[1][0] = '\0';
    }
}

/* 0049d1d0 initializes the CRT timezone only on its first call. */
void rt_ensure_tz(void)
{
    if (!crt_zone_initialized) {
        rt_tzset();
        ++crt_zone_initialized;
    }
}

/* 0049d700 converts a calendar transition to year day and milliseconds.
 * The original cutoff correction adjusts the milliseconds field itself. */
int rt_cvtdate(int entering_dst, int recurring, int year, int month, int week,
               int weekday, int day, int hour, int minute, int second, int millis)
{
    const int *month_end = (year & 3) ? crt_regular_month_end : crt_leap_month_end;
    int date;
    if (recurring == 1) {
        int first = month_end[month - 1] + 1;
        int first_weekday = (365 * year + ((year - 1) >> 2) + first - 25563) % 7;
        int weeks = first_weekday >= weekday ? week : week - 1;
        date = first + weekday - first_weekday + 7 * weeks;
        if (week == 5 && date > month_end[month])
            date -= 7;
    } else {
        date = month_end[month - 1] + day;
    }

    int32_t time_of_day = millis + 1000 * (second + 60 * (minute + 60 * hour));
    if (entering_dst == 1) {
        crt_dst_start_year = year;
        crt_dst_start_day = date;
        crt_dst_start_ms = time_of_day;
        return millis;
    }

    time_of_day += 1000 * crt_daylight_bias;
    crt_dst_end_year = year;
    crt_dst_end_day = date;
    crt_dst_end_ms = time_of_day;
    enum { MILLISECONDS_PER_DAY = 24 * 60 * 60 * 1000 };
    if (time_of_day < 0)
        crt_dst_end_ms += MILLISECONDS_PER_DAY - 1;
    else if (time_of_day >= MILLISECONDS_PER_DAY)
        crt_dst_end_ms -= MILLISECONDS_PER_DAY - 1;
    return time_of_day;
}

/* 0049d4a0. A supplied TZ uses the CRT's April and October rules.
 * For an OS-provided zone, ask glibc about the equivalent standard time. */
int rt_isindst(const SdsCrtTm32 *calendar)
{
    if (!crt_daylight)
        return 0;
    if (crt_zone_from_os) {
        struct tm new_year = {.tm_year = calendar->year, .tm_mday = 1};
        time_t instant = timegm(&new_year) + (time_t)calendar->year_day * 86400 +
            (time_t)calendar->hour * 3600 + (time_t)calendar->minute * 60 +
            calendar->second + crt_timezone_seconds;
        struct tm local;
        if (!localtime_r(&instant, &local) || local.tm_isdst <= 0)
            return 0;
        crt_daylight_bias = (int32_t)(-local.tm_gmtoff - crt_timezone_seconds);
        return 1;
    }
    if (calendar->year != crt_dst_start_year || calendar->year != crt_dst_end_year) {
        rt_cvtdate(1, 1, calendar->year, 4, 1, 0, 0, 2, 0, 0, 0);
        rt_cvtdate(0, 1, calendar->year, 10, 5, 0, 0, 2, 0, 0, 0);
    }

    int day = calendar->year_day;
    if (day != crt_dst_start_day && day != crt_dst_end_day) {
        if (crt_dst_end_day <= crt_dst_start_day)
            return day < crt_dst_end_day || day > crt_dst_start_day;
        return day > crt_dst_start_day && day < crt_dst_end_day;
    }
    int32_t millis = 1000 * (calendar->second + 60 * (calendar->minute + 60 * calendar->hour));
    return day == crt_dst_start_day ? millis >= crt_dst_start_ms : millis < crt_dst_end_ms;
}

/* 0049e450 uses the same fixed-size result buffer as localtime. */
SdsCrtTm32 *rt_gmtime32(const int32_t *seconds)
{
    time_t instant = *seconds;
    struct tm utc;
    if (instant < 0 || !gmtime_r(&instant, &utc))
        return NULL;

    crt_calendar_buffer.year = utc.tm_year;
    crt_calendar_buffer.year_day = utc.tm_yday;
    crt_calendar_buffer.month = utc.tm_mon;
    crt_calendar_buffer.day = utc.tm_mday;
    crt_calendar_buffer.weekday = (*seconds / 86400 + 4) % 7;
    crt_calendar_buffer.hour = utc.tm_hour;
    crt_calendar_buffer.minute = utc.tm_min;
    crt_calendar_buffer.second = utc.tm_sec;
    crt_calendar_buffer.daylight = 0;
    return &crt_calendar_buffer;
}

/* Divide a signed field toward the previous calendar boundary. */
static int32_t floor_calendar_field(int32_t value, int unit, int *field)
{
    int remainder = value % unit;
    *field = remainder < 0 ? remainder + unit : remainder;
    return value / unit - (remainder < 0);
}

/* 0049e5a0 avoids shifting a time32 value beyond its range near the epoch
 * and the upper bound. That branch keeps the original calendar corrections. */
SdsCrtTm32 *rt_localtime32(const int32_t *seconds)
{
    if (*seconds < 0)
        return NULL;
    rt_ensure_tz();
    int32_t instant = *seconds;

    enum { BOUNDARY_SECONDS = 3 * 24 * 60 * 60 };
    if (instant > BOUNDARY_SECONDS && instant < INT32_MAX - BOUNDARY_SECONDS) {
        int32_t standard_time = instant - crt_timezone_seconds;
        SdsCrtTm32 *calendar = rt_gmtime32(&standard_time);
        if (calendar && crt_daylight && rt_isindst(calendar)) {
            standard_time -= crt_daylight_bias;
            calendar = rt_gmtime32(&standard_time);
            if (calendar)
                calendar->daylight = 1;
        }
        return calendar;
    }

    SdsCrtTm32 *calendar = rt_gmtime32(seconds);
    int dst = rt_isindst(calendar);
    int32_t adjusted = calendar->second - crt_timezone_seconds;
    if (dst)
        adjusted -= crt_daylight_bias;
    adjusted = floor_calendar_field(adjusted, 60, &calendar->second) + calendar->minute;
    adjusted = floor_calendar_field(adjusted, 60, &calendar->minute) + calendar->hour;
    int days = floor_calendar_field(adjusted, 24, &calendar->hour);
    if (days) {
        calendar->weekday = (calendar->weekday + days + (days < 0 ? 7 : 0)) % 7;
        calendar->day += days;
        if (days < 0 && calendar->day <= 0) {
            calendar->day += 31;
            calendar->year_day = 364;
            calendar->month = 11;
            --calendar->year;
        } else {
            calendar->year_day += days;
        }
    }
    return calendar;
}

/* 0049cf70 checks overflow at every scale before applying the zone.
 * The caller sees the normalized month even on a later failure. */
int32_t rt_make_time32(SdsCrtTm32 *calendar, int local)
{
    int year = calendar->year;
    if (year < 69 || year > 139)
        return -1;

    int month = calendar->month;
    if ((unsigned int)month >= 12) {
        year += floor_calendar_field(month, 12, &calendar->month);
        month = calendar->month;
        if (year < 69 || year > 139)
            return -1;
    }

    struct tm month_start = {.tm_year = year, .tm_mon = month, .tm_mday = 1};
    int32_t days_before_month = (int32_t)(timegm(&month_start) / 86400 - 1);
    int32_t seconds;
    if (__builtin_add_overflow(days_before_month, calendar->day, &seconds) ||
        __builtin_mul_overflow(seconds, 24, &seconds) ||
        __builtin_add_overflow(seconds, calendar->hour, &seconds) ||
        __builtin_mul_overflow(seconds, 60, &seconds) ||
        __builtin_add_overflow(seconds, calendar->minute, &seconds) ||
        __builtin_mul_overflow(seconds, 60, &seconds) ||
        __builtin_add_overflow(seconds, calendar->second, &seconds))
        return -1;

    SdsCrtTm32 *resolved;
    if (local) {
        rt_ensure_tz();
        seconds += crt_timezone_seconds;
        resolved = rt_localtime32(&seconds);
        if (resolved && (calendar->daylight > 0 ||
                         (calendar->daylight < 0 && resolved->daylight > 0))) {
            seconds += crt_daylight_bias;
            resolved = rt_localtime32(&seconds);
        }
    } else {
        resolved = rt_gmtime32(&seconds);
    }
    if (!resolved)
        return -1;
    *calendar = *resolved;
    return seconds;
}

int32_t rt_mktime32(SdsCrtTm32 *calendar)
{
    return rt_make_time32(calendar, 1);
}

/* 0049b650 samples the OS local clock, then interprets the wall calendar
 * with the CRT timezone. Its stored epoch and EAX return are identical. */
int32_t rt_ftime(SdsCrtTimeb32 *sample)
{
    rt_ensure_tz();
    sample->timezone_minutes = crt_timezone_seconds / 60;

    struct timespec now;
    struct tm local;
    if (clock_gettime(CLOCK_REALTIME, &now) != 0 || !localtime_r(&now.tv_sec, &local)) {
        sample->seconds = -1;
        sample->milliseconds = 0;
        sample->daylight = -1;
        return -1;
    }
    sample->milliseconds = now.tv_nsec / 1000000L;
    SdsCrtTm32 calendar = {
        .second = local.tm_sec, .minute = local.tm_min, .hour = local.tm_hour,
        .day = local.tm_mday, .month = local.tm_mon, .year = local.tm_year,
        .daylight = -1,
    };
    sample->seconds = rt_mktime32(&calendar);
    sample->daylight = calendar.daylight;
    return sample->seconds;
}

/* 00497eb0 uses the timeb sample relative to the CRT initializer. */
long rt_clock(void)
{
    SdsCrtTimeb32 now;
    rt_ftime(&now);
    uint32_t elapsed_seconds = (uint32_t)now.seconds - (uint32_t)crt_clock_epoch.seconds;
    return (long)(elapsed_seconds * 1000u + now.milliseconds - crt_clock_epoch.milliseconds);
}

/* 00497ef0 is called by the CRT initializer table. */
void rt_init_clock(void)
{
    rt_ftime(&crt_clock_epoch);
}

/* 0049e2d0 uses the CRT fatal-error writer and exits without stdio cleanup. */
_Noreturn void rt_fptrap(void)
{
    rt_fatal_crt_error(CRT_ERROR_FLOATING_POINT);
}

/* 00498390 starts CRT services in order, publishes the initial environment
 * and hands the arguments supplied by the POSIX loader to the driver. */
_Noreturn void rt_start_compiler(int argc, char **argv)
{
    rt_init_heap();
    fpu_control_t control;
    _FPU_GETCW(control);
    control = (control & ~_FPU_EXTENDED) | _FPU_DOUBLE;
    _FPU_SETCW(control);

    CrtSehFrame frame = {
        .registration = {crt_seh_chain, rt_except_handler3},
        .scopes = &startup_scope,
        .level = 0,
    };
    crt_seh_chain = &frame.registration;
    crt_install_startup_fault_handlers();
    rt_init_io();
    rt_init_multibyte_table();
    crt_argc = argc;
    crt_argv = (unsigned char **)argv;
    crt_startup_environment = rt_get_crt_environment_block();
    if (!crt_startup_environment)
        rt_exit(-1);
    rt_set_crt_environment();
    rt_init_crt();
    crt_initial_environment = crt_environment;

    int result = compiler_entry(argc, (const char **)argv, (const char **)crt_environment);
    rt_exit(result);
}

int main(int argc, char **argv)
{
    rt_start_compiler(argc, argv);
}
