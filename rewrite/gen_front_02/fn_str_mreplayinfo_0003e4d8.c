/* GT PSP EBOOT 0x0003e4d8 - leaf helper */
#include "gen_front_02.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void *fn_str_mreplayinfo_0003e4d8(u8 *object, u32 value2, s32 value3, GenObj_front02_arg3_3b9ea3 *object4)
{
  GenFrame_0003e4d8 frame;
  void *handle;
  u32 result;
  s32 state;
  u32 result2;
  GenObj_front02_0003e4d8_ptr *entry;
  (void) value2;
  gen_callee_0003d8b4(frame.f_2c, gt_ptr_from_u32(value2));
  if (frame.f_2c[0] == 0)
  {
    gen_callee_00257b7c(gen_str_00498584);
  }
  handle = gen_callee2_0003d77c(frame.f_2c[0]);
  gen_callee2_002579ec(frame.f_2c);
  result = gen_callee_0008ab74(handle);
  if (0 < value3)
  {
    entry = GT_LOAD_P(GenObj_front02_0003e4d8_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_00498520);
      state = 0;
    }
    else
    {
      (void) state;
    }
    result = GT_LOAD_FN(GenVfn_0003e4d8_1, GT_LOAD_P(GenVt_0003e4d8_ptr, entry->f_0)->f_3c)(entry);
  }
  result2 = 0;
  if (1 < value3)
  {
    entry = GT_LOAD_P(GenObj_front02_0003e4d8_ptr, object4->f_4);
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_00498520);
      state = 0;
    }
    else
    {
      (void) state;
    }
    result2 = GT_LOAD_FN(GenVfn_0003e4d8_1, GT_LOAD_P(GenVt_0003e4d8_ptr, entry->f_0)->f_3c)(entry);
  }
  state = gen_callee_0008abf4(handle, result, result2);
  if (state != 0)
  {
    gen_callee_0004b674(&frame.f_30, state);
    if (((void *) object) != (&frame.f_30))
    {
      gen_callee4_00257ad8(object, frame.f_30);
    }
    return gt_ptr_from_u32(gen_callee_002579ec(&frame.f_30));
  }
  return gt_ptr_from_u32(state);
}
