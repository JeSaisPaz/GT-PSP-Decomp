/* GT PSP EBOOT 0x001a2a68 - jump thunk to 0x00272ac4 */
#include "c1_core.h"

extern u32 ext_00272ac4(void *, void *);

u32 core_thunks_001a2a68(void *object1, void *object2)
{
    return ext_00272ac4(object1, object2);
}
