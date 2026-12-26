/* GT PSP EBOOT 0x001be9e8 - allocate size 0xe0, construct, then hand to init. */
#include "c2r3_makeinst.h"
u32 r3mi_001be9e8_make_instance(R3Holder *out)
{
    R3FactoryBlock block;
    R3Instance *object = fn_00257c20(0xe0u, 4u);
    fn_001bdd64(object);
    GT_STORE_P(block.object_00 , object);
    return fn_0020bd20(out, &block);
}
