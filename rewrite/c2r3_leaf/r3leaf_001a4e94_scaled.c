/* GT PSP EBOOT 0x001a4e94 - float at +0x110 scaled by sixty. */
#include "c2r3_leaf.h"
float r3leaf_001a4e94_scaled(R3HLeafScaleObj *obj)
{
    return obj->base_110 * 60.0f;
}
