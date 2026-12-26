/* GT PSP EBOOT 0x002300c4 - jump thunk to 0x00230088 */
#include "c1_core.h"

extern u32 ext_00230088(void);

u32 core_thunks_002300c4(void)
{
    return ext_00230088();
}
