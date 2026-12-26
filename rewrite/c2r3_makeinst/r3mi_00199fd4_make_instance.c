/* GT PSP EBOOT 0x00199fd4 - allocate size 0x170, construct, then hand to init. */
#include "c2r3_makeinst.h"
u32 r3mi_00199fd4_make_instance(R3Holder *out)
{
    R3FactoryBlock block;
    R3Instance *object = fn_00257c20(0x170u, 4u);
    fn_00199908(object);
    GT_STORE_P(block.object_00 , object);
    return fn_0019e74c(out, &block);
}
