/* GT PSP EBOOT 0x00025320 - clear the organizer's network game information. */
#include "r1_raceui.h"

extern u32 fn_0030579c(void);
extern u32 fn_0030580c(u32 value);
extern void fn_00304ae0(u32 value);

void MOrganizer_clearNetworkGameInformation(void)
{
    u32 first = fn_0030579c();
    u32 second = fn_0030580c(first);

    fn_00304ae0(second);
}
