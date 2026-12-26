/* GT PSP EBOOT 0x001b95d4 - jump thunk to 0x001b94dc */
#include "c1_core.h"

extern u32 ext_001b94dc(void *);

u32 core_thunks_001b95d4(void *object1)
{
    return ext_001b94dc(object1);
}
