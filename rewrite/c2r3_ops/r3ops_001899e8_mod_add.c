/* GT PSP EBOOT 0x001899e8 - signed wrap-add with modulus and no borrow flag. */
#include "c2r3_ops.h"
u32 r3ops_001899e8_mod_add(R3ModuloContext *context, R3Counter *counter, u32 modulus, u32 delta)
{
    u32 value = counter->accumulator + delta;
    int below = (s32)value < (s32)modulus;
    counter->accumulator = value;
    if (!below) {
        value -= modulus;
        counter->accumulator = value;
    }
    if ((s32)value < 0)
        counter->accumulator = modulus + value;
    (void)context;
    return below ? 1u : 0u;
}
