/* GT PSP EBOOT 0x0019e904 - allocate size 0x120, construct, then hand to init. */
#include "c2r3_makeinst.h"
u32 r3mi_0019e904_make_instance(R3Holder *out)
{
    R3FactoryBlock block;
    R3Instance *object = fn_00257c20(0x120u, 4u);
    fn_0019e564(object);
    GT_STORE_P(block.object_00 , object);
    return fn_00209868(out, &block);
}
