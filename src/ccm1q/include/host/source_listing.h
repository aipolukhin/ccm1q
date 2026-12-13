#ifndef CCM1Q_SOURCE_LISTING_H
#define CCM1Q_SOURCE_LISTING_H

/* Include stack cell of pragma_srcfile (pragma_srcfile). PE stores only through labels_used. */
typedef struct {
  unsigned int previous;
  unsigned int unit_symbol;
  unsigned char labels_used;
  unsigned char listing_suspended; /* Archived inverse bookkeeping in padding. */
  unsigned short reserved;
} CcmIncludeEntry;

_Static_assert(sizeof(CcmIncludeEntry) == 12, "include stack cell layout");

/* Listing suspension cell of push/pop_source_listing (push_source_listing/pop_source_listing).
   PE stores the previous cell at +0, ftell offset at +4, and last line at +8. */
typedef struct {
  unsigned int previous;
  int saved_position;
  int last_line;
} CcmListingFrame;

_Static_assert(sizeof(CcmListingFrame) == 12, "listing stack cell layout");

#endif
