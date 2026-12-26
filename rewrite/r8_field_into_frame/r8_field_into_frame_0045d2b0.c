/* GT PSP EBOOT 0x0045d2b0 - r8 field into frame 0045d2b0 */
#include "r8_field_into_frame.h"

R8FifTargetObj *r8_field_into_frame_0045d2b0(R8FifTargetObj *self, const R8FifMid_0045d2b0 *mid)
{
    u32 scratch[4];
    const R8FifLeaf_0045d2b0 *leaf = GT_LOAD_P(const R8FifLeaf_0045d2b0, mid->leaf);
    r8_fif_callee_00470a68(self, leaf->value, scratch);
    return self;
}
