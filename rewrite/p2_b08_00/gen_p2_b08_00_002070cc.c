/* GT PSP EBOOT 0x002070cc - leaf helper */
#include "p2_b08_00.h"
void gen_p2_b08_00_002070cc(Arg0Object_873679 *object, u32 value2)
{
  object->u32_10 = 0xffffffff;
  object->f32_0 = GenBitsF32((u32) 0x3f800000);
  object->f32_c = GenBitsF32((u32) 0x3f800000);
  object->f32_8 = GenBitsF32((u32) 0x3f800000);
  object->f32_4 = GenBitsF32((u32) 0x3f800000);
  FUN_0020709c(gt_u32_from_ptr(object), value2);
  return;
}
