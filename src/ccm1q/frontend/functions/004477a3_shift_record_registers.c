/* 004477a3. Shift a register home or the encoded register pieces of a record. */
#include "ccm1q_raw.h"

typedef struct SdsRegisterStorageRecord {
    struct SdsRegisterStorageRecord *next;
    unsigned int location_word;
    unsigned char unknown_08[12];
    signed char record_class;
} SdsRegisterStorageRecord;

_Static_assert(__builtin_offsetof(SdsRegisterStorageRecord, location_word) == 4, "register location word");
_Static_assert(__builtin_offsetof(SdsRegisterStorageRecord, record_class) == 20, "register record class");

extern int __cdecl shift_register(int register_index) __asm__("FUN_00447709");
int __cdecl shift_record_registers(SdsNominalRecordCandidate *record) __asm__("FUN_004477a3");

/* O(n) time for n location pieces and O(1) extra space. */
int __cdecl shift_record_registers(SdsNominalRecordCandidate *record)
{
    enum { REGISTER_HOME = 97, LOCATION_PIECE = 81, REGISTER_LOCATION = 1 };
    const unsigned int location_mask = 0x0fffffffu;
    SdsRegisterStorageRecord *home = (SdsRegisterStorageRecord *)record;

    if (home->record_class == REGISTER_HOME)
    {
        int register_index = (int)home->location_word;
        int shifted_register = shift_register(register_index);
        if (shifted_register != register_index)
            home->location_word = (unsigned int)shifted_register;
        return shifted_register;
    }

    for (SdsRegisterStorageRecord *piece = home->next; piece; piece = piece->next)
    {
        if (piece->record_class != LOCATION_PIECE)
            return piece->record_class;

        unsigned int location = piece->location_word;
        if (((location >> 28) & 7) == REGISTER_LOCATION)
        {
            /* The location payload is a signed 28-bit value. */
            int register_index = (int)((location & location_mask)
                | (location & 0x08000000u ? 0xf0000000u : 0));
            int shifted_register = shift_register(register_index);
            if (shifted_register != register_index)
                piece->location_word = ((unsigned int)shifted_register & location_mask)
                    | (REGISTER_LOCATION << 28);
        }
    }
    return 0;
}
