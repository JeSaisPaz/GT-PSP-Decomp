/* GT PSP EBOOT 0x0019c710 - run the helper and clear the word at +0xb4. */
#include "c2r3_small1.h"

void r3sm_0019c710_clear_b4(R3ClearB4Obj *obj)
{
    r3_small_base_0020c5b8(obj);
    obj->cleared_b4 = 0;
}
