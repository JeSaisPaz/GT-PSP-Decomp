/* GT PSP EBOOT 0x00118840 - call leaf operation */
#include "r2_call_ops.h"
void r2_call_00118840_store_undefined4_0x200(R2CallObjS *self)
{
    r2_ext_00122c2c(self);
    self->u32_200 = 0;
    self->u32_1fc = 0;
    self->u32_20c = 0;
    self->u32_208 = 0;
    self->u32_218 = 0x3f800000;
    self->u32_214 = 0;
    self->u32_1f8 = 0;
    self->u32_204 = 0;
    self->u32_23c = 0;
    self->u32_210 = 0;
    self->u32_238 = 0;
    return;
}
