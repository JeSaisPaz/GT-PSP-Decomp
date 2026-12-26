/* GT PSP EBOOT 0x00286f5c - leaf helper */
#include "gen_bulk2_26_d.h"

u32 gen_26_d_00286f5c(u8 *object, u32 value2, s32 value3, GenObj_26_d_arg3_519060 *object4)
{
  GenFrame_00286f5c frame;
  GenObj_26_d_00286f5c_ptr *entry;
  u64 code;
  (void) value2;
  if (value3 == 1)
  {
    gen_callee_00286e70(frame.f_2c, gt_ptr_from_u32(value2));
    if (frame.f_2c[0] == 0)
    {
      gen_callee_00257b7c(gen_str_004adc50);
    }
    entry = GT_LOAD_P(GenObj_26_d_00286f5c_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_004adbe8);
    }
    code = GT_LOAD_FN(GenVfn_00286f5c_1, GT_LOAD_P(GenVt_00286f5c_ptr, entry->f_0)->f_58)(entry);
    gen_callee_002869bc(frame.f_2c[0], 0, (u32) code, (u32) (code >> 32));
    gen_callee2_002579ec(frame.f_2c);
  }
  gen_callee_00272aa0(&frame.f_30);
  if (((void *) object) != (&frame.f_30))
  {
    gen_callee_00257ad8(object, frame.f_30);
  }
  return gen_callee_002579ec(&frame.f_30);
}
