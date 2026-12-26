/* GT PSP EBOOT 0x00326370 - leaf helper */
#include "gen_bulk2_2c_p.h"

void gen_2c_p_00326370(float fvalue, void *object, u32 value2, void *object3, u32 value4)
{
  gen_callee_00326330(object, value2, object3, value4, (s32) ((float) (value2 - value4) * fvalue));
}
