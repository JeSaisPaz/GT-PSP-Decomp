/* GT PSP EBOOT 0x003504b0 - leaf helper */
#include "p2r9g_b13_00.h"
void p2r9g_p2r9g_b13_00_003504b0(u32 value, u32 value2, s32 value3, u32 value4)
{
  u32 word;
  u32 offset;
  s32 data_word;
  LocalView_p2r9g_b13_00_003504b0_ptr *object_ptr;
  u32 field_value;
  u32 delta;
  s32 distance;
  u32 stride;
  offset = (value3 + 3U) & 0xfffffffc;
  distance = 3;
  field_value = offset + 3;
  if ((-1) < ((s32) offset))
  {
    field_value = offset;
  }
  GT_STORE_P(gen_ptr_00568de4 , ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) + 2);
  data_word = 2;
  if (0 < ((s32) value4))
  {
    delta = 0;
    stride = 0;
    object_ptr = GT_LOAD_P(void, gen_ptr_00568e5c);
    do
    {
      word = delta & 0x3ff;
      object_ptr->u32_8 = (stride & 0x3ff) | 0xeb000000;
      delta = delta + 1;
      object_ptr->u32_c = (word << 10) | 0xec000000;
      stride = stride + (((s32) field_value) >> 2);
      object_ptr->u32_10 = (((((s32) field_value) >> 2) - 1U) & 0x3ff) | 0xee000000;
      object_ptr->u32_14 = 0xea000000;
      object_ptr = (void *) (&object_ptr->u32_10);
    }
    while (value4 != delta);
    distance = (value4 * 4) + 3;
    data_word = (value4 * 4) + 2;
  }
  object_ptr = (LocalView_p2r9g_b13_00_003504b0_ptr *) (((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) + distance);
  ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c))[data_word] = 0xb000000;
  ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c))[1] = (((u32) ((__UINTPTR_TYPE__) object_ptr)) & 0xffffff) | 0x8000000;
  *((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) = ((((u32) ((__UINTPTR_TYPE__) object_ptr)) >> 0x18) << 0x10) | 0x10000000;
  GT_STORE_P(gen_ptr_00568e5c , object_ptr);
  FUN_00351af8(0, value, 4, 0x40);
  FUN_00351860(value2, 3, 0x10);
  FUN_00351924(0, 0x20, 0x20);
  FUN_003517e0(gt_fpu_from_bits(0), gt_fpu_from_bits(0));
  FUN_00351820(GenMulF(gt_fpu_cvt_s_w((s32) offset), gen_fdata_004b2198), GenMulF(gt_fpu_cvt_s_w((s32) value4), gen_fdata_004b2198));
  FUN_00351aac(9, 0);
  FUN_00351aac(0xd, 0);
  FUN_00351aac(8, 0);
  FUN_00351aac(0x10, 0);
  FUN_00351aac(0xe, 0);
  FUN_00351aac(0xf, 0xff);
  FUN_00351aac(5, 1);
  FUN_00351aac(6, 1);
  FUN_00351aac(4, 1);
  FUN_00351aac(3, 1);
  FUN_00355838();
  return;
}
