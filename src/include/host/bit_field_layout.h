#ifndef CCM1Q_BIT_FIELD_LAYOUT_H
#define CCM1Q_BIT_FIELD_LAYOUT_H

/* A bit-field mode word holds the field width and its offset from the high bit. */
static inline unsigned int bit_field_mode_width(unsigned int mode_word)
{
    return (unsigned char)(mode_word >> 8);
}

static inline unsigned int bit_field_mode_offset(unsigned int mode_word)
{
    return (unsigned char)(mode_word >> 16);
}

#endif
