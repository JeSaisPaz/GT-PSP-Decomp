/* GT PSP EBOOT 0x0040a30c - leaf helper */
#include "gen_bulk2_3d_p.h"

void gen_3d_p_0040a30c(GenObj_3d_p_arg0_20387f *object, s32 value2, GenObj_3d_p_arg2_31e67e *object3)
{
  GenFrame_0040a30c frame;
  u32 offset;
  s32 offset2;
  s32 result;
  s32 offset3;
  s32 offset4;
  if (value2 != 0)
  {
    offset4 = 0;
    do
    {
      offset3 = object3->f_4;
      offset2 = object3->f_0;
      object->f_4 = 0;
      offset = (offset3 - offset2) & 0xffffffe0;
      object->f_0 = 0;
      offset4 = offset4 + 1;
      object->f_8 = 0;
      offset2 = gen_callee_00331840(0x10, offset);
      object->f_0 = offset2;
      object->f_4 = offset2;
      offset3 = object3->f_0;
      result = object3->f_4;
      object->f_8 = offset2 + offset;
      offset2 = gen_callee_004097f8(offset3, result, offset2, frame.f_30);
      object->f_4 = offset2;
      object = ((void *) object) + 0xc;
    }
    while (value2 != offset4);
  }
  return;
}
