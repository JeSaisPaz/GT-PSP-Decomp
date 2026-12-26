/* GT PSP EBOOT 0x00126978 - jump thunk to 0x0031dc64 */
#include "c1_core.h"

extern u32 ext_0031dc64(void *);

u32 core_thunks_00126978(void *object1)
{
    return ext_0031dc64(object1);
}
