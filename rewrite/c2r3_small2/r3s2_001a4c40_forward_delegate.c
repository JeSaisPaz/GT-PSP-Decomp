/* GT PSP EBOOT 0x001a4c40 - forward to the delegate's virtual slot +0x24. */
#include "c2r3_small2.h"

void r3s2_001a4c40_forward_delegate(R3DelegateOwnerA *owner, u32 argument)
{
    R3Delegate *delegate = GT_LOAD_P(R3Delegate, owner->delegate_11c);
    if (delegate != 0)
        GT_LOAD_FN(GtFn_R3DelegateVtable_call_24, GT_LOAD_P(const R3DelegateVtable, delegate->vtable)->call_24)(delegate, owner, argument);
}
