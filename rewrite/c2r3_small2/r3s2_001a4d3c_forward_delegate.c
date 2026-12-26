/* GT PSP EBOOT 0x001a4d3c - forward to the delegate's virtual slot +0xc. */
#include "c2r3_small2.h"

void r3s2_001a4d3c_forward_delegate(R3DelegateOwnerB *owner, u32 argument)
{
    R3Delegate *delegate = GT_LOAD_P(R3Delegate, owner->delegate_64);
    if (delegate != 0)
        GT_LOAD_FN(GtFn_R3DelegateVtable_call_0c, GT_LOAD_P(const R3DelegateVtable, delegate->vtable)->call_0c)(delegate, owner, argument);
}
