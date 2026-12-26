/* GT PSP EBOOT 0x0035d534 - test whether a small value record is non-zero */
#include "r7_cxxrt.h"

u32 cxxrt_small_value_nonzero_0035d534(const CxxSmallValue *value)
{
    return (u8) (value->word != 0);
}
