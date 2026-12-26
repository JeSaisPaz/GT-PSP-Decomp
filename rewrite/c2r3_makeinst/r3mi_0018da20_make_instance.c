/* GT PSP EBOOT 0x0018da20 - allocate size 0x1c, construct, then hand to init. */
#include "c2r3_makeinst.h"
u32 r3mi_0018da20_make_instance(R3Holder *out)
{
    R3FactoryBlock block;
    R3Instance *object = fn_00257c20(0x1cu, 4u);
    fn_0018d66c(object);
    GT_STORE_P(block.object_00 , object);
    return fn_00272ab4(out, &block);
}
