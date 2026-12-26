/* GT PSP EBOOT 0x000fa2b4 - call leaf operation */
#include "r2_call_ops.h"
void r2_call_000fa2b4_store_undefined1_0xc(R2CallObjP *self)
{
    u8 flag;
    flag = r2_ext_000fa2a4(self);
    self->u8_c = flag;
    self->u8_8 = 0;
    return;
}
