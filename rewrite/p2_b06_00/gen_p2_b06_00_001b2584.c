/* GT PSP EBOOT 0x001b2584 - leaf helper */
#include "p2_b06_00.h"
void gen_p2_b06_00_001b2584(Arg0Object_479e60 *object)
{
  Frame_001b2584 frame;
  FUN_0019e528(object);
  GT_STORE_P(object->ptr_0 , gen_tbl_004c6c10);
  GT_STORE_P(object->ptr_38 , gen_tbl_004c6e6c);
  object->u32_120 = 0;
  object->u32_124 = 0;
  object->u32_128 = 0;
  FUN_00272aa0(((void *) object) + 0x12c);
  FUN_00272aa0(((void *) object) + 0x130);
  FUN_00272aa0(((void *) object) + 0x134);
  object->u32_140 = 1;
  object->u8_144 = 1;
  object->u32_13c = 0;
  object->u8_145 = 0;
  object->u32_138 = 0;
  object->u32_148 = 0;
  object->u32_150 = 0;
  object->u32_14c = 0;
  object->u32_168 = 0;
  object->u8_15a = 1;
  object->u32_154 = 0;
  object->u8_158 = 0;
  object->u8_159 = 0;
  object->u32_15c = 0;
  object->u32_160 = 0;
  object->u32_164 = 0;
  object->u32_170 = 0;
  object->u32_16c = 0;
  object->u32_174 = 0;
  frame.slot_1c[0] = 0x43000000;
  frame.slot_20 = 0x41c00000;
  FUN_294a_001669c4(object, 0, 0, frame.slot_1c, &frame.slot_20);
  object->u32_110 = object->u32_110 & 0xfffffffe;
  object->u32_e0 = object->u32_e0 | 0x20000;
  object->u8_144 = 0;
  return;
}
