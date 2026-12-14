#ifndef CCM1Q_REGISTER_TEXT_H
#define CCM1Q_REGISTER_TEXT_H

extern const char *register_names[];
extern char *register_placeholders[];

const char *ccm_register_text(unsigned char register_index);
void zapreg(const char *text);

#endif
