/* GT PSP EBOOT 0x003d72f4 - initialises object fields and vtable */
#include "r8_hot_batch_58.h"

void r8_hb58_init_obj_003d72f4(R8InitObj58 *obj, u8 a, u8 b)
{
    obj->w4 = 0u;
    obj->w8 = 0u;
    obj->wc = 0u;
    GT_STORE_P(obj->vtbl , r8_vt_004d30e0);
    obj->byte14 = a;
    obj->byte15 = b;
}
