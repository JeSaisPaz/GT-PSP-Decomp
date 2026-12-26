/* GT PSP EBOOT 0x0010e8e8 - leaf helper */
#include "p2r5_b04_00.h"
void p2r5_p2r5_b04_00_0010e8e8(float fvalue, Arg1Object_2368e5 *object2, u32 value3, Arg3Object_f49925 *object4, u32 value5_word, void *value6)
{
  s8 value5 = (s8) value5_word;
  LocalView_p2r5_b04_00_0010e8e8_ptr *object_ptr;
  s32 offset;
  LocalView_p2r5_b04_00_0010e8e8_ptr2 *item_ptr;
  s32 state;
  float value_f;
  float scale_f;
  state = 0;
  scale_f = 0.0f;
  if (0 < value5)
  {
    offset = 0;
    value_f = object2->f32_4;
    object_ptr = (void *) object2;
    while (1)
    {
      if (scale_f < value_f)
      {
        state = offset;
        scale_f = value_f;
      }
      offset = offset + 1;
      if (value5 == offset)
        break;
      value_f = object_ptr->f32_8;
      object_ptr = ((void *) object_ptr) + 4;
    }

    if (scale_f <= 0.0f)
    {
      item_ptr = GT_LOAD_P(LocalView_p2r5_b04_00_0010e8e8_ptr2, object4->ptr_0);
      goto label_1;
    }
    if (object2->s8_0 != state)
    {
      object2->s8_0 = (s8) state;
      FUN_2cf2_0010df48(value3, object4, *((u32 *) ((state * 4) + value6)));
    }
  }
  item_ptr = GT_LOAD_P(LocalView_p2r5_b04_00_0010e8e8_ptr2, object4->ptr_0);
  label_1:
  if (item_ptr == 0)
  {
    return;
  }

  GT_LOAD_FN(Vcall_0010e8e8_1, GT_LOAD_P(Vtable_0010e8e8_ptr2, item_ptr->ptr_0)->ptr_48)(scale_f, item_ptr);
  GT_LOAD_FN(Vcall_0010e8e8_1, GT_LOAD_P(Vtable_0010e8e8_ptr2, item_ptr->ptr_0)->ptr_44)(GenMulF(*((float *) (((u8 *) (((void *) object2) + (state * 4))) + 0x18)), fvalue), item_ptr);
  GT_LOAD_FN(Vcall_0010e8e8_2, GT_LOAD_P(Vtable_0010e8e8_ptr2, item_ptr->ptr_0)->ptr_50)(item_ptr);
  return;
}
