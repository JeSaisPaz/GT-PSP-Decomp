/* GT PSP EBOOT 0x0018e090 - allocate size 0xa4, construct, then hand to init. */
#include "c2r3_makeinst.h"
u32 r3mi_0018e090_make_instance(R3Holder *out)
{
    R3FactoryBlock block;
    R3Instance *object = fn_00257c20(0xa4u, 4u);
    fn_0018db54(object);
    GT_STORE_P(block.object_00 , object);
    return fn_001fbc94(out, &block);
}
