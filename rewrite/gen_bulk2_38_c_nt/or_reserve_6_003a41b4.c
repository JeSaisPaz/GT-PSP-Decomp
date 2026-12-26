/* GT PSP EBOOT 0x003a41b4 - leaf helper */
#include "gen_bulk2_38_c_nt.h"

void or_reserve_6_003a41b4(GenObj_38_c_nt_arg0_20387f *object, u32 value2)
{
  GenFrame_003a41b4 frame;
  GenObj_38_c_nt_arg0_20387f *entry;
  s32 offset;
  s32 offset2;
  s32 offset3;
  s32 offset4;
  entry = object;
  if (0x1fffffff < value2)
  {
    entry = (void *) gen_str_0049c708;
    gen_callee_00356ddc(gt_u32_from_ptr(gen_str_0049c708));
  }
  offset = entry->f_0;
  offset3 = 0;
  if (((u32) ((entry->f_8 - offset) >> 3)) < value2)
  {
    offset2 = entry->f_4;
    offset4 = 0;
    if (value2 != 0)
    {
      offset4 = value2 << 3;
      offset3 = gen_callee_00331da0(offset4);
    }
    gen_callee_003a4164(offset, offset2, offset3, &frame.f_30);
    gen_callee2_0038a5d8(object->f_0, object->f_4, frame.f_2f);
    if (object->f_0 != 0)
    {
      gen_callee2_00331254(*((u32 *) (((void *) object) + 0x0)));
    }
    object->f_8 = offset3 + offset4;
    object->f_4 = offset3 + (((offset2 - offset) >> 3) * 8);
    object->f_0 = offset3;
  }
  return;
}
