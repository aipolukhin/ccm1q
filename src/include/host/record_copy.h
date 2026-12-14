#ifndef CCM1Q_RECORD_COPY_H
#define CCM1Q_RECORD_COPY_H

/* A type header is two words. Return the second word from the source. */
unsigned int copy_type_header(void *destination, const void *source);

/* Copy a complete expression record in forward word order. */
void copy_expression_record(void *destination, const void *source);

#endif
