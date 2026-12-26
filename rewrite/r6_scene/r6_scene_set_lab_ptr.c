/* GT PSP EBOOT 0x002ee0e8 - store the label pointer at 0x004bbe70 and return it. */
#include "r6_scene.h"

const void *r6_scene_set_lab_ptr(GT_PTR32(const void) *slot)
{
    GT_STORE_P(*slot, (const void *)r6_scene_lab_004bbe70);
    return GT_LOAD_P(const void, *slot);
}
