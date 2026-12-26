/* GT PSP EBOOT 0x001f61f4 - leaf helper */
#include "b07_proj_03.h"
void *gen_b07_proj_03_001f61f4(Arg0Object_570bc0 *object, Arg1Object_31e67e *object2)
{
  Frame_001f61f4 frame;
  u32 offset;
  s32 delta;
  s32 result;
  s32 distance;
  s32 call_result;
  s32 stride;
  s32 out_value;
  distance = object2->s32_4;
  delta = object2->s32_0;
  object->s32_4 = 0;
  offset = (distance - delta) & 0xffffffe0;
  object->s32_0 = 0;
  object->s32_8 = 0;
  stride = fn_str_pdi_ablock_2dd3_00331840(0x10, offset);
  object->s32_0 = stride;
  object->s32_4 = stride;
  result = object2->s32_4;
  call_result = object2->s32_0;
  object->s32_8 = stride + offset;
  out_value = FUN_004097f8(call_result, result, stride, frame.slot_20);
  object->s32_c = -1;
  object->s32_4 = out_value;
  return gt_ptr_from_u32(out_value);
}
