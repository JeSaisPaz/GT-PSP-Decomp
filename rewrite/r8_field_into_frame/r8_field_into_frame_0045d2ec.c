/* GT PSP EBOOT 0x0045d2ec - r8 field into frame 0045d2ec */
#include "r8_field_into_frame.h"

R8FifTargetObj *r8_field_into_frame_0045d2ec(R8FifTargetObj *self, const R8FifMid_0045d2ec *mid)
{
    u32 scratch[4];
    const R8FifLeaf_0045d2ec *leaf = GT_LOAD_P(const R8FifLeaf_0045d2ec, mid->leaf);
    r8_fif_callee_00470a68(self, leaf->value, scratch);
    return self;
}
