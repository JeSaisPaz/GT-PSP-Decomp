/* GT PSP EBOOT 0x001963f0 - allocate size 0x140, construct, then hand to init. */
#include "c2r3_makeinst.h"
u32 r3mi_001963f0_make_instance(R3Holder *out)
{
    R3FactoryBlock block;
    R3Instance *object = fn_00257c20(0x140u, 4u);
    fn_00196300(object);
    GT_STORE_P(block.object_00 , object);
    return fn_001f85d0(out, &block);
}
