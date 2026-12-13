#ifndef CCM1Q_IR_DATA_ACTIONS_H
#define CCM1Q_IR_DATA_ACTIONS_H

/* Data actions are consumed by genblk (genblk). Address and label actions can
 * return null when home-frame output is disabled. */
extern SdsAction *__cdecl add_data_address(unsigned int section, unsigned int size_bytes, unsigned int type_code, char *address_text);
extern SdsAction *__cdecl add_data_label(int section, int alignment, char *label);
extern SdsAction *__cdecl add_data_space(unsigned int section, char export_symbol, unsigned int alignment, unsigned int size_bytes, char *name);

#endif
