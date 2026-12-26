/* GT PSP EBOOT 0x00417490 - stores the vtable at object + 0 and returns it */
#include "r8_hot_batch_75.h"

const R8Vtbl *r8_hb75_store_vtable_00417490(R8VtblObj *obj)
{
    GT_STORE_P(obj->vtbl , r8_vt_004cde70);
    return r8_vt_004cde70;
}
