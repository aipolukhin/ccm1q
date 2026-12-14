#ifndef CCM1Q_LINUX_CRT_WILDCARD_H
#define CCM1Q_LINUX_CRT_WILDCARD_H

typedef struct CrtWildcardArgument {
    unsigned char *text;
    struct CrtWildcardArgument *next;
} CrtWildcardArgument;

int crt_append_wildcard_cell(unsigned char *text);

#endif
