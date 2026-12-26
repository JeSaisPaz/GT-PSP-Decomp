/* GT PSP EBOOT 0x0004c574 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_mcarparameter_0004c574(u8 *object, u32 value2, s32 value3, GenObj_front_04_arg3_0fdbdb *object4)
{
  GenFrame_0004c574 frame;
  void *handle;
  u32 result;
  s32 word;
  GenObj_front_04_0004c574_ptr *entry;
  (void) value2;
  if (value3 < 1)
  {
    gen_callee_cc26a2_000507c4(&frame.f_2c, gt_ptr_from_u32(value2));
    if (frame.f_2c == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004993bc);
    }
    handle = gen_callee_c5c541_00050678(frame.f_2c);
    gen_callee_5725f3_002579ec(&frame.f_2c);
    handle = gen_callee_0d1ac6_000a1d24(handle);
    gen_callee_6e05c0_00281b1c(&frame.f_30, handle);
    if (((void *) object) != (&frame.f_30))
    {
      gen_callee_a4acde_00257ad8(object, frame.f_30);
    }
    gen_callee_3403e7_002579ec(&frame.f_30);
  }
  else
  {
    gen_callee_cc26a2_000507c4(frame.f_28, gt_ptr_from_u32(value2));
    if (frame.f_28[0] == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004993bc);
    }
    handle = gen_callee_18f7a7_00050678(frame.f_28[0]);
    gen_callee_5725f3_002579ec(frame.f_28);
    entry = GT_LOAD_P(GenObj_front_04_0004c574_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00499394);
      word = 0;
    }
    else
    {
      (void) word;
    }
    result = GT_LOAD_FN(GenVfn_0004c574_1, GT_LOAD_P(GenVt_0004c574_ptr, entry->f_0)->f_3c)(entry);
    gen_callee_ec1fd1_000a1d30(handle, result);
  }
  return;
}
