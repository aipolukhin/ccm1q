#ifndef CCM1Q_IR_DATA_ACTIONS_H
#define CCM1Q_IR_DATA_ACTIONS_H

enum SdsDataSection {
  SDS_DATA_WRITABLE = 2,
  SDS_DATA_UNINITIALIZED = 3,
  SDS_DATA_CONSTANT = 4
};

/* Address and label actions can return null when home-frame output is disabled. */
SdsAction *add_data_address(unsigned int section, unsigned int size_bytes, unsigned int type_code, char *address_text);
SdsAction *add_data_label(int section, int alignment, char *label);
SdsAction *add_data_space(unsigned int section, char export_symbol, unsigned int alignment, unsigned int size_bytes, char *name);

SdsAction *add_data_pad(unsigned int section, unsigned int padding_bytes);

#endif
