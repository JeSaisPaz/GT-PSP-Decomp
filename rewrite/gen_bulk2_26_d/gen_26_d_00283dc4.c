/* GT PSP EBOOT 0x00283dc4 - leaf helper */
#include "gen_bulk2_26_d.h"

u32 gen_26_d_00283dc4(u8 *object, u32 value2, s32 value3, GenObj_26_d_arg3_bc8c9f *object4)
{
  GenFrame_00283dc4 frame;
  GenObj_26_d_00283dc4_ptr *entry;
  float fvalue;
  (void) value2;
  if (value3 == 1)
  {
    gen_callee_00283cd8(frame.f_2c, gt_ptr_from_u32(value2));
    if (frame.f_2c[0] == 0)
    {
      gen_callee_00257b7c(gen_str_004ad9c4);
    }
    entry = GT_LOAD_P(GenObj_26_d_00283dc4_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_004ad95c);
    }
    fvalue = GT_LOAD_FN(GenVfn_00283dc4_1, GT_LOAD_P(GenVt_00283dc4_ptr, entry->f_0)->f_54)(entry);
    gen_callee_00283814(frame.f_2c[0], fvalue);
    gen_callee2_002579ec(frame.f_2c);
  }
  gen_callee_00272aa0(&frame.f_30);
  if (((void *) object) != (&frame.f_30))
  {
    gen_callee_00257ad8(object, frame.f_30);
  }
  return gen_callee_002579ec(&frame.f_30);
}
