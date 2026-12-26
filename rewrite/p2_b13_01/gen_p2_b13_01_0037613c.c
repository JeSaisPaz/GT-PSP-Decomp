/* GT PSP EBOOT 0x0037613c - leaf helper */
#include "p2_b13_01.h"
void gen_p2_b13_01_0037613c(Arg0Object_69cfd5 *object)
{
  s32 offset;
  LocalView_p2_b13_01_0037613c_ptr *object_ptr;
  s32 delta;
  delta = 0;
  GT_STORE_P(object->ptr_8 , ((void *) object) + 0x2c4);
  GT_STORE_P(object->ptr_c , ((void *) object) + 0x320);
  object->u32_0 = 0;
  GT_STORE_P(object->ptr_4 , ((void *) object) + 0x268);
  object->u32_10 = 0;
  object_ptr = (void *) object;
  do
  {
    delta = delta + 1;
    object_ptr->u8_14 = 0;
    object_ptr = (LocalView_p2_b13_01_0037613c_ptr *) (((u8 *) object_ptr) + 1);
  }
  while (delta != 0x19);
  GT_STORE_P(object->ptr_34 , gen_arru8_004b1ee0);
  delta = 0;
  object->u32_30 = 0;
  object->u32_38 = 0;
  object->u32_3c = 0;
  object->u32_40 = 0;
  object->u32_44 = 0;
  object->u32_48 = 0;
  object->u32_4c = 0;
  object->u32_50 = 0;
  object->u32_54 = 0;
  object->u32_58 = 0;
  object->u32_5c = 0;
  object->u8_60 = 0;
  do
  {
    offset = delta + 0x7c;
    delta = delta + 1;
    *(((u8 *) object) + offset) = 0;
  }
  while (delta != 0x24);
  object->u32_a8 = 1;
  object->u32_ac = 0;
  object->u16_b0 = 0x330e;
  object->u16_b2 = 0xabcd;
  object->u16_b4 = 0x1234;
  object->u16_b6 = 0xe66d;
  object->u16_b8 = 0xdeec;
  object->u16_ba = 5;
  object->u16_bc = 0xb;
  object->u32_a0 = 0;
  object->u32_c0 = 0;
  object->u32_c4 = 0;
  object->u32_c8 = 0;
  object->u32_cc = 0;
  object->u32_d0 = 0;
  object->u32_d4 = 0;
  object->u32_fc = 0;
  object->u32_100 = 0;
  object->u32_104 = 0;
  object->u32_108 = 0;
  object->u32_10c = 0;
  object->u32_110 = 0;
  object->u32_114 = 0;
  object->u32_118 = 0;
  object->u32_11c = 0;
  object->u32_120 = 0;
  object->u8_d8 = 0;
  object->u8_e0 = 0;
  object->u32_f8 = 0;
  object->u32_148 = 0;
  object->u32_14c = 0;
  object->u32_150 = 0;
  object->u32_154 = 0;
  object->u32_254 = 0;
  object->u32_1d4 = 0;
  object->u32_258 = 0;
  object->u32_25c = 0;
  object->u32_260 = 0;
  object->u32_264 = 0;
  FUN_00332018(((void *) object) + 0x268, 0, 0x114);
  object->u32_37c = 0;
  return;
}
