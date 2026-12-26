/* GT PSP EBOOT 0x0001cbd4 - clear the event callback: reset the object then both callbacks. */
#include "r1_net.h"

extern u32 fn_0030579c(void);
extern void fn_00306bc0(u32 a, u32 b, u32 c);
extern void fn_0001ca54(u32 a);
extern u32 fn_0001cb68(u32 a);

u32 adhoc_init_01CC98_clearEventCallback(void)
{
    u32 object = fn_0030579c();

    fn_00306bc0(object, 0u, 0u);
    fn_0001ca54(0u);
    return fn_0001cb68(0u);
}
