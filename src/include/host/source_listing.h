#ifndef CCM1Q_SOURCE_LISTING_H
#define CCM1Q_SOURCE_LISTING_H

/* Save the current source unit and label state when entering an include. */
struct SdsSymbol;

typedef struct CcmIncludeEntry {
  struct CcmIncludeEntry *previous;
  struct SdsSymbol *unit_symbol;
  unsigned char labels_used;
  unsigned char tail_padding[3];
} CcmIncludeEntry;

_Static_assert(sizeof(CcmIncludeEntry) == 12, "include stack cell layout");
#ifndef CCM1Q_DATA_SECTION
extern CcmIncludeEntry *include_stack;
#endif

/* Save a listing stream position while processing an included file. */
typedef struct {
  unsigned int previous;
  int saved_position;
  int last_line;
} CcmListingFrame;

_Static_assert(sizeof(CcmListingFrame) == 12, "listing stack cell layout");

#endif
