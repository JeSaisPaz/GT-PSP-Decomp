/* GT PSP EBOOT 0x0009d55c - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_0009d55c(GenObj_front_08_arg0_564dd5 *value, s32 value2, void *object3)
{
  u32 result;
  if ((value->f_54 == 0) || (value->f_14 <= value2))
  {
    return 0;
  }
  result = gen_callee_3ae831_001551a0(*((u32 *) (((void *) value) + 0x54)), value2, object3, ((u8 *) object3) + 0x4, ((u8 *) object3) + 0x8, ((u8 *) object3) + 0xc, ((u8 *) object3) + 0x10, ((u8 *) object3) + 0x14);
  return result;
}
