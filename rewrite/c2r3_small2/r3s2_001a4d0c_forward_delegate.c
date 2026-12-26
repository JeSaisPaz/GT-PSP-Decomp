/* GT PSP EBOOT 0x001a4d0c - forward to the delegate's virtual slot +8. */
#include "c2r3_small2.h"

void r3s2_001a4d0c_forward_delegate(R3DelegateOwnerB *owner, u32 argument)
{
    R3Delegate *delegate = GT_LOAD_P(R3Delegate, owner->delegate_64);
    if (delegate != 0)
        GT_LOAD_FN(GtFn_R3DelegateVtable_call_08, GT_LOAD_P(const R3DelegateVtable, delegate->vtable)->call_08)(delegate, owner, argument);
}
