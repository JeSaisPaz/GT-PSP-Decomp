/* GT PSP EBOOT 0x0005b3ac - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_04_0005b3ac(GenObj_front_04_arg0_c24fd1 *object, u32 value2_word)
{
  u8 value2 = (u8) value2_word;
  GT_LOAD_P(GenObj_front_04_GenObjNest_0005b3ac_1, object->f_0)->f_3fcc = value2;
  return;
}
