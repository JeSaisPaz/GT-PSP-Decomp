/* GT PSP EBOOT 0x0045d454 - r8 field into frame 0045d454 */
#include "r8_field_into_frame.h"

R8FifTargetObj *r8_field_into_frame_0045d454(R8FifTargetObj *self, const R8FifMid_0045d454 *mid)
{
    u32 scratch[4];
    const R8FifLeaf_0045d454 *leaf = GT_LOAD_P(const R8FifLeaf_0045d454, mid->leaf);
    r8_fif_callee_00470a68(self, leaf->value, scratch);
    return self;
}
