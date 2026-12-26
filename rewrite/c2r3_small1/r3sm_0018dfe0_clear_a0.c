/* GT PSP EBOOT 0x0018dfe0 - run the deactivate helper and clear the word at +0xa0. */
#include "c2r3_small1.h"

void r3sm_0018dfe0_clear_a0(R3DeactivateObj *obj)
{
    r3_small_base_0018de44(obj);
    obj->cleared_a0 = 0;
}
