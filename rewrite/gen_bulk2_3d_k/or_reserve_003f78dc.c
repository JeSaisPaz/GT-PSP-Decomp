/* GT PSP EBOOT 0x003f78dc - leaf helper */
#include "gen_bulk2_3d_k.h"

void or_reserve_003f78dc(GenObj_3d_k_arg0_20387f *object, u32 value2)
{
  GenFrame_003f78dc frame;
  s32 offset;
  GenObj_3d_k_arg0_20387f *entry;
  s32 offset2;
  s32 offset3;
  s32 offset4;
  entry = object;
  if (0x3fffffff < value2)
  {
    entry = (void *) gen_str_004a1130;
    gen_callee_00356ddc(gt_u32_from_ptr(gen_str_004a1130));
  }
  offset4 = entry->f_0;
  if (((u32) ((entry->f_8 - offset4) >> 2)) < value2)
  {
    offset3 = entry->f_4;
    offset = gen_callee2_00257c20(value2 * 4, 4);
    gen_callee2_003f4dbc(offset4, offset3, offset, &frame.f_30);
    gen_callee2_003f4b48(object->f_0, object->f_4, frame.f_2f);
    offset2 = object->f_0;
    if (offset2 != 0)
    {
      gen_callee2_00257c54(offset2, ((object->f_8 - offset2) >> 2) << 2, 4);
    }
    object->f_8 = offset + (value2 * 4);
    object->f_4 = offset + (((offset3 - offset4) >> 2) * 4);
    object->f_0 = offset;
  }
  return;
}
