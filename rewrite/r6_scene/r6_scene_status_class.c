/* GT PSP EBOOT 0x0031430c - map a status code to its class. */
#include "r6_scene.h"

u32 r6_scene_status_class(s32 status)
{
    u32 code = (u32)status;

    if (code == 0x80020321u)
        return 4;
    if (status < (s32)0x80020322u)
        return (code == 0x80020193u || code == 0x80020320u) ? 10 : 21;
    if (status == (s32)0x80020322u)
        return 21;
    if (status <= (s32)0x80020324u)
        return 10;
    if (code == 0x80020325u)
        return 2;
    return 21;
}
