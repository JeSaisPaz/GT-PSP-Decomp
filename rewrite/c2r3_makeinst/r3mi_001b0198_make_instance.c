/* GT PSP EBOOT 0x001b0198 - allocate size 0x130, construct, then hand to init. */
#include "c2r3_makeinst.h"
u32 r3mi_001b0198_make_instance(R3Holder *out)
{
    R3FactoryBlock block;
    R3Instance *object = fn_00257c20(0x130u, 4u);
    fn_001b0098(object);
    GT_STORE_P(block.object_00 , object);
    return fn_001fd3d0(out, &block);
}
