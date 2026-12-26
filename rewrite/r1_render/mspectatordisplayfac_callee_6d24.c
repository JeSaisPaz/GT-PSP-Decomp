/* GT PSP EBOOT 0x00006d24 - register the spectator tag and tail-call the display step. */
#include "r1_render.h"

extern const u8 r1_ref_004f2ed8[];
extern void render_insert_00165190(GtObjectPrefix *owner, const void *slot);
extern u32 render_display_00006c18(GtObjectPrefix *self, void *argument);

u32 mspectatordisplayfac_callee_6d24(GtObjectPrefix *self, void *argument)
{
    render_insert_00165190(self, r1_ref_004f2ed8);
    return render_display_00006c18(self, argument);
}
