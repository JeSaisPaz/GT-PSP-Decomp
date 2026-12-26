/* GT PSP EBOOT 0x001bd60c - jump thunk to 0x00257a78 */
#include "c1_core.h"

extern u32 ext_00257a78(void *, void *);

u32 core_thunks_001bd60c(void *object1, void *object2)
{
    return ext_00257a78(object1, object2);
}
