/* GT PSP EBOOT 0x00195680 - jump thunk to 0x00195674 */
#include "c1_core.h"

extern u32 ext_00195674(void);

u32 core_thunks_00195680(void)
{
    return ext_00195674();
}
