/* GT PSP EBOOT 0x00103e44 - leaf helper */
#include "p2r9g_b04_00.h"
s32 p2r9g_p2r9g_b04_00_00103e44(float fvalue, float fvalue2, float fvalue3, Arg3Object_d245ed *value4, s32 *object5, s32 value6, u32 value7)
{
  s32 offset;
  s32 delta;
  s32 distance;
  LocalView_p2r9g_b04_00_00103e44_tmp5 *object_ptr;
  LocalView_p2r9g_b04_00_00103e44_tmp5 *item_ptr;
  void *aux_ptr;
  s32 stride;
  void *cursor;
  s32 index;
  LocalView_p2r9g_b04_00_00103e44_ptr *node_ptr;
  float value_f;
  float scale_f;
  float ratio_f;
  u8 *temp_ptr;
  u8 *call_ptr;
  void *work_ptr;
  void *state_ptr;
  offset = FUN_00103d64(value4, value7);
  delta = FUN_00103d5c(value4, value7);
  distance = FUN_00103d6c(fvalue, value4, value7);
  value_f = GenMulF(fvalue3, 0.25f);
  if (fvalue2 < value_f)
  {
    value_f = fvalue2;
  }
  index = 0;
  if (distance < 0)
  {
    return 0;
  }
  work_ptr = (void *) ((__INTPTR_TYPE__) (offset + distance));
  cursor = (void *) GT_LOAD_P(void, value4->voidptr_30);
  ratio_f = *((float *) (((((s32) ((__INTPTR_TYPE__) work_ptr)) * 0x30) + cursor) + 0x10));
  state_ptr = work_ptr;
  stride = distance;
  node_ptr = (void *) object5;
  scale_f = fvalue;
  do
  {
    object_ptr = (LocalView_p2r9g_b04_00_00103e44_tmp5 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) state_ptr)) << 6));
    while (1)
    {
      while (1)
      {
        stride = stride + (-1);
        if (value_f <= GenSubF(ratio_f, *((float *) (((u8 *) (((u32) ((__UINTPTR_TYPE__) (((void *) object_ptr) + (((s32) ((__INTPTR_TYPE__) state_ptr)) * (-0x10))))) + cursor)) + 0x10))))
          goto label_1;
        state_ptr = (void *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) work_ptr)) * 0x10));
        if (value6 <= index)
        {
          work_ptr = (void *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) work_ptr)) * 0x40));
          while (1)
          {
            item_ptr = cursor + (((u8 *) work_ptr) - ((u8 *) state_ptr));
            distance = distance + 1;
            work_ptr = (void *) ((__INTPTR_TYPE__) (offset + distance));
            if (fvalue < item_ptr->f32_10)
            {
              return index;
            }
            if (value6 <= index)
              break;
            if (fvalue < item_ptr->f32_14)
            {
              object5[index] = (s32) ((__INTPTR_TYPE__) item_ptr);
              index = index + 1;
              cursor = (void *) GT_LOAD_P(void, value4->voidptr_30);
            }
            state_ptr = (void *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) work_ptr)) * 0x10));
            if (delta <= distance)
            {
              fvalue = GenSubF(fvalue, fvalue3);
              distance = distance - delta;
              work_ptr = (void *) ((__INTPTR_TYPE__) (offset + distance));
              label_1:
              state_ptr = (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) work_ptr)) << 4));

            }
            work_ptr = (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) work_ptr)) << 6));
          }

          return index;
        }
        if (stride < 0)
        {
          ratio_f = GenAddF(ratio_f, fvalue3);
          scale_f = GenAddF(scale_f, fvalue3);
          stride = stride + delta;
        }
        state_ptr = (void *) ((__INTPTR_TYPE__) (stride + offset));
        object_ptr = cursor + (((s32) ((__INTPTR_TYPE__) state_ptr)) * 0x30);
        if (object_ptr->f32_10 <= scale_f)
          break;
        object_ptr = (LocalView_p2r9g_b04_00_00103e44_tmp5 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) state_ptr)) * 0x40));
      }

      if (scale_f < object_ptr->f32_14)
        break;
      object_ptr = (LocalView_p2r9g_b04_00_00103e44_tmp5 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) state_ptr)) * 0x40));
    }

    GT_STORE_P(node_ptr->ptr_0 , (void *) object_ptr);
    index = index + 1;
    node_ptr = ((void *) node_ptr) + 4;
    cursor = (void *) GT_LOAD_P(void, value4->voidptr_30);
  }
  while (1);
}
