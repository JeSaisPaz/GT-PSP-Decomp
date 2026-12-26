/* GT PSP EBOOT 0x001c7bd8 - allocate size 0x170, construct, then hand to init. */
#include "c2r3_makeinst.h"
u32 r3mi_001c7bd8_make_instance(R3Holder *out)
{
    R3FactoryBlock block;
    R3Instance *object = fn_00257c20(0x170u, 4u);
    fn_001c7ab4(object);
    GT_STORE_P(block.object_00 , object);
    return fn_00209868(out, &block);
}
