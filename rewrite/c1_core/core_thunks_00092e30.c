/* GT PSP EBOOT 0x00092e30 - jump thunk to 0x00092d94 */
#include "c1_core.h"

extern u32 ext_00092d94(void *);

u32 core_thunks_00092e30(void *object1)
{
    return ext_00092d94(object1);
}
