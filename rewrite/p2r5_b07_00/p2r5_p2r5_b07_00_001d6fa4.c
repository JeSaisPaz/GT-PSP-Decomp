/* GT PSP EBOOT 0x001d6fa4 - leaf helper */
#include "p2r5_b07_00.h"
void p2r5_p2r5_b07_00_001d6fa4(float fvalue, float fvalue2, float fvalue3, float fvalue4, Arg4Object_c56dc9 *value5, s32 value6)
{
  LocalView_p2r5_b07_00_001d6fa4_fval *object_ptr;
  object_ptr = (LocalView_p2r5_b07_00_001d6fa4_fval *) ((GT_LOAD_P(u8, *((GT_PTR32(u8) *) (((u8 *) (((void *) value5) + (((value5->s32_140 << 0x17) >> 0x1f) * (-0xc)))) + 0x104)))) + (value6 * 8));
  object_ptr->f32_4 = GenAddF(fvalue2, 0.0f);
  object_ptr->f32_0 = GenAddF(fvalue, 0.0f);
  object_ptr = (LocalView_p2r5_b07_00_001d6fa4_fval *) ((GT_LOAD_P(u8, *((GT_PTR32(u8) *) (((u8 *) (((void *) value5) + (((value5->s32_140 << 0x17) >> 0x1f) * (-0xc)))) + 0x104)))) + ((value6 + 1) * 8));
  object_ptr->f32_4 = GenAddF(fvalue2, 0.0f);
  object_ptr->f32_0 = GenAddF(fvalue, fvalue3);
  object_ptr = (LocalView_p2r5_b07_00_001d6fa4_fval *) ((GT_LOAD_P(u8, *((GT_PTR32(u8) *) (((u8 *) (((void *) value5) + (((value5->s32_140 << 0x17) >> 0x1f) * (-0xc)))) + 0x104)))) + ((value6 + 2) * 8));
  object_ptr->f32_0 = GenAddF(fvalue, fvalue3);
  object_ptr->f32_4 = GenAddF(fvalue2, fvalue4);
  object_ptr = (LocalView_p2r5_b07_00_001d6fa4_fval *) ((GT_LOAD_P(u8, *((GT_PTR32(u8) *) (((u8 *) (((void *) value5) + (((value5->s32_140 << 0x17) >> 0x1f) * (-0xc)))) + 0x104)))) + ((value6 + 3) * 8));
  object_ptr->f32_4 = GenAddF(fvalue2, fvalue4);
  object_ptr->f32_0 = GenAddF(fvalue, 0.0f);
  return;
}
