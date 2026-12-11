#ifndef CCM1Q_ELF_LABEL_H
#define CCM1Q_ELF_LABEL_H

/* Some older objects export plain ELF names. The build encodes literal
 * COFF labels before preprocessing, so spell an existing ELF name this way. */
#define CCM1Q_ELF_LABEL(name) __asm__(#name)

#endif
