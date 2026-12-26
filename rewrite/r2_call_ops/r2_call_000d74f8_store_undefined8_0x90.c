/* GT PSP EBOOT 0x000d74f8 - call leaf operation */
#include "r2_call_ops.h"
void r2_call_000d74f8_store_undefined8_0x90(R2CallObjN *self)
{
    u64 pair;
    pair = r2_ext_00318490();
    self->u64_90 = pair;
    return;
}
