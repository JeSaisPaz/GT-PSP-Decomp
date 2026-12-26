/* GT PSP EBOOT 0x0045d364 - r8 field into frame 0045d364 */
#include "r8_field_into_frame.h"

R8FifTargetObj *r8_field_into_frame_0045d364(R8FifTargetObj *self, const R8FifMid_0045d364 *mid)
{
    u32 scratch[4];
    const R8FifLeaf_0045d364 *leaf = GT_LOAD_P(const R8FifLeaf_0045d364, mid->leaf);
    r8_fif_callee_00470a68(self, leaf->value, scratch);
    return self;
}
