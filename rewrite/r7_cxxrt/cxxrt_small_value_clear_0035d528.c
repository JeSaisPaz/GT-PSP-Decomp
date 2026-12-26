/* GT PSP EBOOT 0x0035d528 - clear a small value record */
#include "r7_cxxrt.h"

void cxxrt_small_value_clear_0035d528(CxxSmallValue *value)
{
    value->flag = 0;
    value->word = 0;
}
