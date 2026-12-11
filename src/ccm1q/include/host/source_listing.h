#ifndef CCM1Q_SOURCE_LISTING_H
#define CCM1Q_SOURCE_LISTING_H

/* Include stack cell of pragma_srcfile (00418f7d). The suspension flag uses a spare byte. */
typedef struct {
  unsigned int previous;
  unsigned int unit_symbol;
  unsigned char labels_used;
  unsigned char listing_suspended;
  unsigned short reserved;
} CcmIncludeEntry;

_Static_assert(sizeof(CcmIncludeEntry) == 12, "include stack cell layout");

#endif
