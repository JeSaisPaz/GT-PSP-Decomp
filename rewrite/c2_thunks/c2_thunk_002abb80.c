/* GT PSP EBOOT 0x002abb80 - jump thunk to 0x002abb74. */
#include "c2_thunks.h"

u32 c2_thunk_002abb80(void)
{
    return c2_thunk_target_002abb74();
}
