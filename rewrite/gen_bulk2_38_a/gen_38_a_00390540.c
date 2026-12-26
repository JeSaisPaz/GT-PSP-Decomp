/* GT PSP EBOOT 0x00390540 - leaf helper */
#include "gen_bulk2_38_a.h"

GenObj_38_a_arg0_9eba0d *gen_38_a_00390540(GenObj_38_a_arg0_9eba0d *object, s32 value2, u32 value3, u8 *object4, s32 value5)
{
  gen_callee_003903a0(object, value2, value3, value5);
  if (value5 != 0)
  {
    if (value5 == 1)
    {
      *((u8 *) (((u8 *) GT_LOAD_P(void, object->f_0)) + value2)) = *object4;
    }
    else
    {
      gen_callee3_00375a88(GT_LOAD_P(void, object->f_0) + value2, object4, value5);
    }
  }
  return object;
}
