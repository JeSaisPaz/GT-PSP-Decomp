/* GT PSP EBOOT 0x0040a054 - leaf helper */
#include "gen_bulk2_3d_p.h"

GenObj_3d_p_arg2_20387f *gen_3d_p_0040a054(GenObj_3d_p_arg0_31e67e *object, s32 *object2, GenObj_3d_p_arg2_20387f *object3)
{
  GenFrame_0040a054 frame;
  u32 offset;
  s32 offset2;
  s32 result;
  s32 offset3;
  for (; ((void *) object) != object2; object = ((void *) object) + 0xc)
  {
    offset3 = object->f_4;
    offset2 = object->f_0;
    object3->f_4 = 0;
    offset = (offset3 - offset2) & 0xffffffe0;
    object3->f_0 = 0;
    object3->f_8 = 0;
    offset2 = gen_callee_00331840(0x10, offset);
    object3->f_0 = offset2;
    object3->f_4 = offset2;
    offset3 = object->f_0;
    result = object->f_4;
    object3->f_8 = offset2 + offset;
    offset2 = gen_callee_004097f8(offset3, result, offset2, frame.f_30);
    object3->f_4 = offset2;
    object3 = ((void *) object3) + 0xc;
  }

  return object3;
}
