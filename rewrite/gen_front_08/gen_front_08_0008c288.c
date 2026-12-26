/* GT PSP EBOOT 0x0008c288 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_0008c288(GenObj_front_08_arg0_cd63f9 *object, u32 value2, u32 value3)
{
  s32 state;
  state = gen_callee_e668a0_0008bc28(value2, value3);
  if (state != 0)
  {
    object->f_0 = value2;
    object->f_4 = value3;
    gen_callee_9a421b_0008c068(object);
  }
  return (u8) (state != 0);
}
