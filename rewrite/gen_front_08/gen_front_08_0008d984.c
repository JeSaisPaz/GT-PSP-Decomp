/* GT PSP EBOOT 0x0008d984 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_0008d984(GenObj_front_08_arg0_e3ab00 *value)
{
  u32 result;
  u32 result2;
  u32 result3;
  u32 result4;
  u32 result5;
  u32 result6;
  result = gen_callee_1ef8bc_000944d4(value->f_c, value->f_18);
  value->f_24 = result;
  result4 = gen_callee_1ef8bc_000944d4(value->f_c, value->f_1c);
  result2 = *((u32 *) (((void *) (((void *) value) + (value->f_70 * 4))) + 0x44));
  value->f_28 = result4;
  gen_callee_32ed25_0008bbd8(result2, value->f_4, value->f_8, value->f_c, value->f_10, value->f_14, 1, value->f_18);
  result3 = value->f_24;
  result5 = gen_callee_387c00_0008cc5c(*((u32 *) (((void *) (((void *) value) + (value->f_70 * 4))) + 0x44)), 0);
  result6 = gen_callee_e7d247_0008cb20(*((u32 *) (((void *) (((void *) value) + (value->f_70 * 4))) + 0x44)), 0);
  gen_callee_ad4107_0009205c(result3, result5, result6);
  gen_callee_9f0610_000923c4(value->f_24);
  *((u32 *) (((void *) (((void *) value) + (value->f_70 * 4))) + 0x50)) = 0x481907ff;
  value->f_6b = 1;
  return;
}
