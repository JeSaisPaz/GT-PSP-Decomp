/* GT PSP EBOOT 0x0026ecc0 - jump thunk to 0x0026ecb4. */
#include "c2_thunks.h"

u32 c2_thunk_0026ecc0(void)
{
    return c2_thunk_target_0026ecb4();
}
