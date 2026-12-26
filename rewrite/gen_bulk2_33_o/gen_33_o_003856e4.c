/* GT PSP EBOOT 0x003856e4 - leaf helper */
#include "gen_bulk2_33_o.h"

void gen_33_o_003856e4(u32 value, GenObj_33_o_arg1_5d9bb0 *value2)
{
  GenFrame_003856e4 frame;
  s32 offset;
  (void) value;
  if (value2 != 0)
  {
    gen_callee_002579ec(((void *) value2) + 0x2d8);
    gen_callee_003851ac(value2->f_23c_u32, value2->f_240, frame.f_1f);
    offset = value2->f_23c;
    if (offset != 0)
    {
      gen_callee_00257c54(gt_ptr_from_u32((u32)offset), ((value2->f_244 - offset) >> 5) << 5, 4);
    }
    gen_callee_003851bc(value2->f_230_u32, value2->f_234, &frame.f_20);
    offset = value2->f_230;
    if (offset != 0)
    {
      gen_callee_00257c54(gt_ptr_from_u32((u32)offset), ((value2->f_238 - offset) >> 4) << 4, 4);
    }
    gen_callee3_00360654(value2);
  }
  return;
}
