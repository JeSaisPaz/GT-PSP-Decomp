/* GT PSP EBOOT 0x00197d1c - allocate size 0x48, construct, then hand to init. */
#include "c2r3_makeinst.h"
u32 r3mi_00197d1c_make_instance(R3Holder *out)
{
    R3FactoryBlock block;
    R3Instance *object = fn_00257c20(0x48u, 4u);
    fn_00197c2c(object);
    GT_STORE_P(block.object_00 , object);
    return fn_0016fd98(out, &block);
}
