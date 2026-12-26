/* GT PSP EBOOT 0x00008134 - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_msceneface_00008134(u8 *object, u32 value2, s32 value3, void *value4)
{
  GenFrame_00008134 frame;
  u32 result;
  (void) value2;
  result = 0;
  if (0 < value3)
  {
    gen_callee_000078f8(frame.f_2c, gt_ptr_from_u32(value2));
    if (GT_LOAD_P(GenObj_front_GenObjNest_00008134_1, frame.f_2c[0]) == 0)
    {
      gen_callee_00257b7c(gen_str_0049448c);
    }
    gen_callee_000080ac(GT_LOAD_P(GenObj_front_GenObjNest_00008134_1, frame.f_2c[0])->f_e8, value4);
    gen_callee2_002579ec(frame.f_2c);
    result = 1;
  }
  gen_callee_00281b1c(&frame.f_30, result);
  if (((void *) object) != (&frame.f_30))
  {
    gen_callee2_00257ad8(object, frame.f_30);
  }
  return gen_callee2_002579ec(&frame.f_30);
}
