/* GT PSP EBOOT 0x00278d30 - leaf helper */
#include "gen_bulk2_26_c.h"

u32 gen_26_c_00278d30(u32 value, u32 value2, s32 value3, GenObj_26_c_arg3_980179 *object4)
{
  GenFrame_00278d30 frame;
  s32 word;
  GenObj_26_c_00278d30_ptr *entry;
  (void) value;
  (void) value2;
  gen_callee_002783a4(&frame.f_24, gt_ptr_from_u32(value2));
  if (value3 == 1)
  {
    if (frame.f_24 == 0)
    {
      gen_callee_00257b7c(gen_str_004ad360);
    }
    gen_callee_0028e548(frame.f_28, object4);
    gen_callee_00278cb8(frame.f_24, frame.f_28);
    gen_callee2_002579ec(frame.f_28);
  }
  else
    if (value3 == 2)
  {
    if (frame.f_24 == 0)
    {
      gen_callee_00257b7c(gen_str_004ad360);
      entry = GT_LOAD_P(GenObj_26_c_00278d30_ptr, object4->f_0);
    }
    else
    {
      entry = GT_LOAD_P(GenObj_26_c_00278d30_ptr, object4->f_0);
    }
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_004ad350);
      word = 0;
    }
    else
    {
      (void) word;
    }
    GT_LOAD_FN(GenVfn_00278d30_1, GT_LOAD_P(GenVt_00278d30_ptr, entry->f_0)->f_5c)(frame.f_2c, entry);
    gen_callee_0028e548(frame.f_30, ((void *) object4) + 4);
    gen_callee_00278b20(frame.f_24, frame.f_2c, frame.f_30);
    gen_callee2_002579ec(frame.f_30);
    gen_callee_00265d68(frame.f_2c);
  }
  return gen_callee_002579ec(&frame.f_24);
}
