/* GT PSP EBOOT 0x00190a8c - allocate size 0x120, construct, then hand to init. */
#include "c2r3_makeinst.h"
u32 r3mi_00190a8c_make_instance(R3Holder *out)
{
    R3FactoryBlock block;
    R3Instance *object = fn_00257c20(0x120u, 4u);
    fn_00190660(object);
    GT_STORE_P(block.object_00 , object);
    return fn_001fd3d0(out, &block);
}
