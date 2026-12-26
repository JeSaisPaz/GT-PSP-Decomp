/* GT PSP EBOOT 0x0019df08 - allocate size 0xb8, construct, then hand to init. */
#include "c2r3_makeinst.h"
u32 r3mi_0019df08_make_instance(R3Holder *out)
{
    R3FactoryBlock block;
    R3Instance *object = fn_00257c20(0xb8u, 4u);
    fn_0019dda4(object);
    GT_STORE_P(block.object_00 , object);
    return fn_001d4a60(out, &block);
}
