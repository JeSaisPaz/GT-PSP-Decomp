/* GT PSP EBOOT 0x00161454 - jump thunk to 0x00161418 */
#include "c1_core.h"

extern u32 ext_00161418(void);

u32 core_thunks_00161454(void)
{
    return ext_00161418();
}
