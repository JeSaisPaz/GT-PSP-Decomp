/* GT PSP EBOOT 0x001852ec - store the flag byte and mark it dirty only when the value changes. */
#include "c2r3_small1.h"

void r3sm_001852ec_set_flag_byte(R3FlagBytePairObj *obj, u32 value_word)
{
    u8 value = (u8) value_word;
    if (obj->field_1e9 != value) {
        obj->flag_1b4 = 1;
        obj->field_1e9 = value;
    }
}
