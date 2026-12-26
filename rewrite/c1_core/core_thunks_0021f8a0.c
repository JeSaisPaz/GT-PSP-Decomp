/* GT PSP EBOOT 0x0021f8a0 - jump thunk to 0x0021f838 */
#include "c1_core.h"

extern u32 ext_0021f838(void *);

u32 core_thunks_0021f8a0(void *object1)
{
    return ext_0021f838(object1);
}
