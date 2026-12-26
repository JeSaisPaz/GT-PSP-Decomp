/* GT PSP EBOOT 0x0015a63c - clear the record fields around +0x64 and +0x0..+0x5C. */
#include "r3_leaves.h"

void leaf_0015a63c_record_clear_100(R3CarTuneRecord *self)
{
    self->field_64 = 0u;
    self->flag_68 = 0u;
    self->field_18 = 0u;
    self->field_1C = 0u;
    self->field_20 = 0u;
    self->field_00 = 0u;
    self->field_04 = 0u;
    self->field_08 = 0u;
    self->field_0C = 0u;
    self->field_10 = 0u;
    self->field_14 = 0u;
    self->field_24 = 0u;
    self->field_28 = 0u;
    self->field_2C = 0u;
    self->flag_69 = 0u;
    self->field_30 = 0u;
    self->field_34 = 0u;
    self->field_38 = 0u;
    self->field_3C = 0u;
    self->field_44 = 0u;
    self->field_48 = 0u;
    self->field_4C = 0u;
    self->field_54 = 0u;
    self->field_50 = 0u;
    self->field_58 = 0u;
    self->field_5C = 0u;
}
