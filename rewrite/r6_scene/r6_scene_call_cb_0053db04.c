/* GT PSP EBOOT 0x002e7808 - call the 0x53db04 callback when installed. */
#include "r6_scene.h"

void r6_scene_call_cb_0053db04(void)
{
    GT_LOAD_FN(R6SceneCb, r6_scene_cb_0053db04)();
    __asm__ volatile("" ::: "memory");
}
