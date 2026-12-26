/* GT PSP EBOOT 0x002f426c - classify x against the global threshold fractions. */
#include "r6_scene.h"

u32 r6_scene_threshold_class(float x)
{
    float threshold = r6_scene_global_004dca14;

    if (threshold < x)
        return 0;
    if (threshold * 0.5f < x)
        return 1;
    if (threshold * 0.25f < x)
        return 2;
    return 3;
}
