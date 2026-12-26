/* GT PSP EBOOT 0x0030b838 - start an allocation job with kind 3. */
#include "r6_scene.h"

int r6_scene_service_job_3(u32 a, u32 b, u32 c)
{
    return r6_scene_alloc_packet_0030b780(a, b, c, 3u);
}
