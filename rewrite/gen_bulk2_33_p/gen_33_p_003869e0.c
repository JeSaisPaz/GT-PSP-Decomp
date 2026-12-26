/* GT PSP EBOOT 0x003869e0 - leaf helper */
#include "gen_bulk2_33_p.h"

void gen_33_p_003869e0(GenObj_33_p_arg0_2e1a70 *value, void *value2)
{
  GenFrame_003869e0 frame;
  s32 *handle;
  s32 offset;
  while (value != value2)
  {
    gen_callee_00386644(value->f_8_u32, value->f_c, frame.f_20);
    offset = value->f_8;
    handle = (void *) (((void *) value) + 0x10);
    value = ((void *) value) + 0x18;
    if (offset != 0)
    {
      gen_callee2_00257c54(gt_ptr_from_u32((u32)offset), (((*handle) - offset) >> 1) << 1, 4);
    }
  }

  return;
}
