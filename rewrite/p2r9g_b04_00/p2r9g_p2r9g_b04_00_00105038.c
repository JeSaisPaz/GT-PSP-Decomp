/* GT PSP EBOOT 0x00105038 - leaf helper */
#include "p2r9g_b04_00.h"
float *p2r9g_p2r9g_b04_00_00105038(Arg0Object_a7aed5 *value, Arg1Object_c76783 *object2, u32 value3_word)
{
  u8 value3 = (u8) value3_word;
  void *aux_ptr;
  u16 *temp_ptr;
  u32 state;
  LocalView_p2r9g_b04_00_00105038_fval *object_ptr;
  s32 offset;
  float *call_ptr;
  float value_f;
  float scale_f;
  void *cursor;
  call_ptr = (float *) ((__INTPTR_TYPE__) GenBitsF32((u32) 0));
  state = (u32) value->u16_4;
  if (state != 0)
  {
    scale_f = 3.4028235e+38f;
    offset = 0;
    cursor = (void *) GT_LOAD_P(void, value->voidptr_24);
    while (1)
    {
      temp_ptr = (offset * 0x10) + cursor;
      object_ptr = (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b04_00_00105038_fval, value->ptr_1c)) + (((u32) (*temp_ptr)) * 0x10));
      value_f = 1.0f;
      if (value3 == '\0')
      {
        value_f = -1.0f;
      }
      if (0.0f < GenMulF(value_f, GenAddF(GenAddF(GenAddF(GenMulF(object_ptr->f32_0, object2->f32_0), GenMulF(object_ptr->f32_4, object2->f32_4)), GenMulF(object_ptr->f32_8, object2->f32_8)), object_ptr->f32_c)))
      {
        value_f = (float) FUN_00104dd0(temp_ptr, object2);
        state = (u32) value->u16_4;
        if (value_f < scale_f)
        {
          call_ptr = (void *) object_ptr;
          scale_f = value_f;
        }
      }
      offset = offset + 1;
      if (((s32) state) <= offset)
        break;
      cursor = (void *) GT_LOAD_P(void, value->voidptr_24);
    }

  }
  return call_ptr;
}
