/* GT PSP EBOOT 0x00008e2c - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_msceneface_00008e2c(u32 *object, u32 value2, s32 value3, GenObj_front_arg3_38a157 *object4)
{
  GenFrame_00008e2c frame;
  s32 state;
  s32 state2;
  GenObj_front_00008e2c_ptr *entry;
  u32 result;
  (void) value2;
  if (0 < value3)
  {
    gen_callee_000078f8(&frame.f_24, gt_ptr_from_u32(value2));
    if (GT_LOAD_P(GenObj_front_GenObjNest_00008e2c_1, frame.f_24) == 0)
    {
      gen_callee_00257b7c(gen_str_0049448c);
      entry = GT_LOAD_P(GenObj_front_00008e2c_ptr, object4->f_0);
    }
    else
    {
      entry = GT_LOAD_P(GenObj_front_00008e2c_ptr, object4->f_0);
    }
    result = GT_LOAD_P(GenObj_front_GenObjNest_00008e2c_1, frame.f_24)->f_e8;
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_00494418);
    }
    GT_LOAD_FN(GenVfn_00008e2c_1, GT_LOAD_P(GenVt_00008e2c_ptr, entry->f_0)->f_c)(&frame.f_28, entry);
    state = gen_callee_00007750(result, &frame.f_28);
    if (((GT_LOAD_P(u8, frame.f_28) + (-0xc)) != gen_arru8_00570fd0) && ((state2 = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_28) + (-4), 0xffffffff), state2 < 1)))
    {
      gen_callee_0038142c(GT_LOAD_P(u8, frame.f_28) + (-0xc), frame.f_30);
    }
    gen_callee2_002579ec(&frame.f_24);
    result = 1;
    if (state != 0)
      goto label_1;
  }
  result = 0;
  label_1:
  gen_callee3_00281b1c(&frame.f_2c, result);

  if (object != (&frame.f_2c))
  {
    gen_callee2_00257ad8(object, frame.f_2c);
  }
  return gen_callee2_002579ec(&frame.f_2c);
}
