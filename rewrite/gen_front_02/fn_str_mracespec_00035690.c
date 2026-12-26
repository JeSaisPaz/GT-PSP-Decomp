/* GT PSP EBOOT 0x00035690 - leaf helper */
#include "gen_front_02.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_mracespec_00035690(u8 *object, u32 value2, s32 value3, GenObj_front02_arg3_063f98 *object4)
{
  GenFrame_00035690 frame;
  u32 result;
  u32 result2;
  GenObj_front02_00035690_ptr *entry;
  (void) value2;
  if (0 < value3)
  {
    gen_callee_00034fbc(frame.f_2c, gt_ptr_from_u32(value2));
    if (frame.f_2c[0] == 0)
    {
      gen_callee_00257b7c(gen_str_00497bf8);
    }
    result = gen_callee_00034dc4(frame.f_2c[0]);
    gen_callee2_002579ec(frame.f_2c);
    entry = GT_LOAD_P(GenObj_front02_00035690_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_00497b94);
    }
    result2 = GT_LOAD_FN(GenVfn_00035690_1, GT_LOAD_P(GenVt_00035690_ptr, entry->f_0)->f_3c)(entry);
    result = gen_callee_0012d990(result, result2);
    gen_callee_00281b1c(&frame.f_30, result);
    if (((void *) object) != (&frame.f_30))
    {
      gen_callee4_00257ad8(object, frame.f_30);
    }
    gen_callee_002579ec(&frame.f_30);
  }
  return;
}
