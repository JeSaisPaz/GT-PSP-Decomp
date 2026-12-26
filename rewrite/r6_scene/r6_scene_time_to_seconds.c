/* GT PSP EBOOT 0x003175e0 - convert hours/minutes/seconds to seconds. */
#include "r6_scene.h"

s32 r6_scene_time_to_seconds(s32 hours, s32 minutes, s32 seconds)
{
    return hours * 3600 + minutes * 60 + seconds;
}
