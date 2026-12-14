#ifndef CCM1Q_SCANNER_CHARACTER_CLASSES_H
#define CCM1Q_SCANNER_CHARACTER_CLASSES_H

enum {
    SCANNER_CLASS_DIGIT = 0x004,
    SCANNER_CLASS_SPACE = 0x008,
    SCANNER_CLASS_ALPHA = 0x103,
    SCANNER_CLASS_ALNUM = SCANNER_CLASS_ALPHA | SCANNER_CLASS_DIGIT
};

/* The opening delimiter has already been consumed at these entry points. */
enum { SCANNER_BLOCK_COMMENT = 'c', SCANNER_LINE_COMMENT = 'C' };

extern const unsigned short *native_ctype_table;
extern int ctype_maximum_bytes;
int lib_isctype(int character, int flags);

static inline int scanner_character_matches(int character, int class_mask)
{
    if ((unsigned int)character >= 0x80)
        return 0;
    if (ctype_maximum_bytes <= 1)
        return (native_ctype_table[character] & class_mask) != 0;
    return lib_isctype(character, class_mask) != 0;
}

#endif
