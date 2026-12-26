/* GT PSP EBOOT 0x00087208 - clear session object fields */
#include "r1b_leaves.h"

void r1b_session_object_clear_00087208(R1bSessionObject *self)
{
    self->field_34 = 0;
    self->field_1c = 0;
    self->field_20 = 0;
    self->field_24 = 0;
    self->field_28 = 0;
    self->field_2c = 0;
}
