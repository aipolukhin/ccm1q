#ifndef CCM1Q_LISTING_TEXT_H
#define CCM1Q_LISTING_TEXT_H

enum { LISTING_LINE_DIGITS = 5 };

typedef struct SdsListingLineCache {
  unsigned short line_number;
  char text[LISTING_LINE_DIGITS + 1];
} SdsListingLineCache;

_Static_assert(sizeof(SdsListingLineCache) == 8, "listing line cache layout");

extern SdsListingLineCache listing_line_cache;
const char *format_listing_line_number(unsigned short line_number, SdsListingLineCache *cache);
void listing_source_line(unsigned int source_line);

char *hex_byte_text(char *buffer, int number);
char *hex_text_slot_a(int number);
char *hex_text_slot_b(int number);
char *hex_text_slot_c(int number);

void open_listing_output(void);

#endif
