/* GT PSP EBOOT 0x000522a8 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void *fn_str_mcarparameter_000522a8(u8 *object, u32 value2, s32 value3, GenObj_front_04_arg3_65e258 *object4)
{
  GenFrame_000522a8 frame;
  void *handle;
  u32 result;
  GenObj_front_04_000522a8_ptr *entry;
  (void) value2;
  gen_callee_cc26a2_000507c4(frame.f_2c, gt_ptr_from_u32(value2));
  if (frame.f_2c[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049a188);
  }
  handle = gen_callee_18f7a7_00050678(frame.f_2c[0]);
  gen_callee_5725f3_002579ec(frame.f_2c);
  if (value3 < 1)
  {
    handle = gen_callee_577776_000a195c(handle);
    gen_callee_6e05c0_00281b1c(&frame.f_30, handle);
    if (((void *) object) != (&frame.f_30))
    {
      gen_callee_a4acde_00257ad8(object, frame.f_30);
    }
    return gt_ptr_from_u32(gen_callee_3403e7_002579ec(&frame.f_30));
  }
  else
  {
    entry = GT_LOAD_P(GenObj_front_04_000522a8_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_0049a14c);
    }
    result = GT_LOAD_FN(GenVfn_000522a8_1, GT_LOAD_P(GenVt_000522a8_ptr, entry->f_0)->f_3c)(entry);
    return gen_callee_7faf08_000a1968(handle, result);
  }
}
