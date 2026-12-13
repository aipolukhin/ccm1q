#ifndef CCM1Q_PRAGMA_DIRECTIVES_H
#define CCM1Q_PRAGMA_DIRECTIVES_H

typedef short (__cdecl *PragmaHandler)(void);

typedef struct PragmaDirective {
    const char *spelling;
    PragmaHandler handle;
} PragmaDirective;

extern const PragmaDirective pragma_directives[];

#endif
