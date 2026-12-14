#ifndef CCM1Q_DRIVER_UNIT_H
#define CCM1Q_DRIVER_UNIT_H

struct SdsSymbol;
#ifndef CCM1Q_DATA_SECTION
extern struct SdsSymbol *unit_symbol;
#endif

void reset_internal_labels(void);
char init_unit_modes(void);
void begin_unit(char *source, int include_mode);
void close_unit_symbol(void);
void compile_unit(void);

#endif
