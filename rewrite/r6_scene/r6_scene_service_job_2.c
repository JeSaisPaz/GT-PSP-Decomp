/* GT PSP EBOOT 0x0030b824 - start an allocation job with kind 2. */
#include "r6_scene.h"

int r6_scene_service_job_2(u32 a, u32 b, u32 c)
{
    return r6_scene_alloc_packet_0030b780(a, b, c, 2u);
}
