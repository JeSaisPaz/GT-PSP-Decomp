/* GT PSP EBOOT 0x00305bf4 - leaf helper */
#include "gen_bulk2_2c_i.h"

u32 gen_2c_i_00305bf4(GenObj_2c_i_arg0_3d00f9 *object, u32 value2, u32 value3)
{
  gen_callee_003304e0(gen_arru8_005433e8);
  GT_LOAD_P(GenObj_2c_i_GenObjNest_00305bf4_1, object->f_0)->f_114 = value2;
  GT_LOAD_P(GenObj_2c_i_GenObjNest_00305bf4_1, object->f_0)->f_118 = value3;
  return gen_callee_0033057c(gen_arru8_005433e8);
}
