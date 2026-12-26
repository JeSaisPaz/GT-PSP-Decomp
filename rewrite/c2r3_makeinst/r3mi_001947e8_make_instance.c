/* GT PSP EBOOT 0x001947e8 - allocate size 0x190, construct, then hand to init. */
#include "c2r3_makeinst.h"
u32 r3mi_001947e8_make_instance(R3Holder *out)
{
    R3FactoryBlock block;
    R3Instance *object = fn_00257c20(0x190u, 4u);
    fn_0019465c(object);
    GT_STORE_P(block.object_00 , object);
    return fn_001908f4(out, &block);
}
