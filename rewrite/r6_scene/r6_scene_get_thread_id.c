/* GT PSP EBOOT 0x002e7954 - the current thread id from the kernel. */
#include "r6_scene.h"

extern s32 sceKernelGetThreadId(void);

s32 r6_scene_get_thread_id(void);

s32 r6_scene_get_thread_id(void)
{
    return sceKernelGetThreadId();
}
