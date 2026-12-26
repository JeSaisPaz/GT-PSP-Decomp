/* GT PSP EBOOT 0x002e782c - call the 0x53db08 callback when installed. */
#include "r6_scene.h"

void r6_scene_call_cb_0053db08(void)
{
    GT_LOAD_FN(R6SceneCb, r6_scene_cb_0053db08)();
    __asm__ volatile("" ::: "memory");
}
