/* GT PSP EBOOT 0x000ff79c - leaf helper */
#include "p2_b03_01.h"
void gen_p2_b03_01_000ff79c(float fvalue, float fvalue2, float fvalue3, float fvalue4, Arg4Object_eb0c00 *value5, Arg5Object_31e67e *object6, FnPtr_000ff79c_object7 object7, u32 value8)
{
  u32 offset;
  u8 word;
  u32 delta;
  LocalView_p2_b03_01_000ff79c_fval *object_ptr;
  LocalView_p2_b03_01_000ff79c_fval2 *item_ptr;
  u8 state;
  s32 distance;
  s32 stride;
  if ((-1) < object6->s32_4)
  {
    delta = *((u32 *) ((((u8 *) GT_LOAD_P(void, value5->voidptr_78)) + (object6->s32_0 * 0xc)) + 8));
    offset = delta & 0xffffff;
    delta = offset + (delta >> 0x18);
    if (((s32) offset) < ((s32) delta))
    {
      distance = offset << 1;
      stride = 0;
      do
      {
        item_ptr = (void *) (((u8 *) GT_LOAD_P(LocalView_p2_b03_01_000ff79c_fval2, value5->ptr_84)) + ((*((s16 *) (((u8 *) GT_LOAD_P(LocalView_p2_b03_01_000ff79c_fval2, value5->ptr_8c)) + distance))) * 0x10));
        state = item_ptr->f32_0 < fvalue;
        if (fvalue3 < item_ptr->f32_0)
        {
          state = state | 2;
        }
        if (item_ptr->f32_8 < fvalue2)
        {
          state = state | 4;
        }
        if (fvalue4 < item_ptr->f32_8)
        {
          state = state | 8;
          label_1:
          object_ptr = ((void *) item_ptr) + 0x10;

          if (item_ptr->s16_c < 0)
          {
            object_ptr = ((void *) object_ptr) + ((item_ptr->s16_c * 4) * 4);
          }
          word = object_ptr->f32_0 < fvalue;
          if (fvalue3 < object_ptr->f32_0)
          {
            word = word | 2;
          }
          if (object_ptr->f32_8 < fvalue2)
          {
            word = word | 4;
          }
          if (fvalue4 < object_ptr->f32_8)
          {
            word = word | 8;
          }
          if ((word & state) == 0)
            goto label_2;
        }
        else
        {
          if (state != 0)
            goto label_1;
          label_2:
          (*object7)(item_ptr, value8);

        }
        stride = stride + 1;
        distance = distance + 2;
      }
      while ((delta - offset) != stride);
    }
  }
  return;
}
