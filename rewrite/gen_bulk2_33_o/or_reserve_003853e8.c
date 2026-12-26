/* GT PSP EBOOT 0x003853e8 - leaf helper */
#include "gen_bulk2_33_o.h"

void or_reserve_003853e8(GenObj_33_o_arg0_20387f *object, u32 value2)
{
  GenFrame_003853e8 frame;
  s32 offset;
  GenObj_33_o_arg0_20387f *entry;
  s32 offset2;
  s32 offset3;
  s32 offset4;
  entry = object;
  if (0x7ffffff < value2)
  {
    entry = (void *) gen_str_004946e4;
    gen_callee_00356ddc(gt_u32_from_ptr(gen_str_004946e4));
  }
  offset4 = entry->f_0;
  if (((u32) ((entry->f_8 - offset4) >> 5)) < value2)
  {
    offset3 = entry->f_4;
    offset = gen_callee_00257c20(value2 * 0x20, 4);
    gen_callee_00385238(offset4, offset3, offset, &frame.f_30);
    gen_callee_003851ac(object->f_0, object->f_4, frame.f_2f);
    offset2 = object->f_0;
    if (offset2 != 0)
    {
      gen_callee_00257c54(gt_ptr_from_u32((u32)offset2), ((object->f_8 - offset2) >> 5) << 5, 4);
    }
    object->f_8 = offset + (value2 * 0x20);
    object->f_4 = offset + (((offset3 - offset4) >> 5) * 0x20);
    object->f_0 = offset;
  }
  return;
}
