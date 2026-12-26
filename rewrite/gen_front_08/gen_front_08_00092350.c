/* GT PSP EBOOT 0x00092350 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_00092350(GenObj_front_08_arg0_5e993f *value, u32 *object2, u8 *object3)
{
  u8 result;
  u32 result2;
  result2 = gen_callee_4d3d4e_00127918(value->f_68);
  *object2 = result2;
  result = gen_callee_4c2b2f_00127940(value->f_68);
  *object3 = result;
  return 1;
}
