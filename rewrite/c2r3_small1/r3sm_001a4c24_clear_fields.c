/* GT PSP EBOOT 0x001a4c24 - clear the state bytes and two words. */
#include "c2r3_small1.h"

void r3sm_001a4c24_clear_fields(R3ClearFieldsObj *obj)
{
    obj->byte_151 = 0;
    obj->byte_118 = 0;
    obj->word_170 = 0;
    obj->word_174 = 0;
    obj->byte_152 = 0;
    obj->byte_150 = 0;
}
