/* GT PSP EBOOT 0x00001774 - run the first no-argument initialiser and the imposition-set target. */
#include "r1_raceui.h"

extern const u8 r1_ref_0056550c[];
extern u32 raceui_value_00565524;
extern void fn_002b3754(void);
extern void fn_00345414(const void *target, u32 value);

void wrap_sceimposesetlan_caller(void)
{
    fn_002b3754();
    fn_00345414(r1_ref_0056550c, raceui_value_00565524);
}
