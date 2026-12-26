/* GT PSP EBOOT 0x000636f0 - leaf helper */
#include "p3_alclean_00.h"
void p3al_p3_alclean_00_000636f0(Arg0Object_d4821d *value, u32 value2, Arg2Object_5e4e02 *object3, s32 *object4, s32 *object5, u32 value6)
{
  Frame_000636f0 frame;
  void *cursor;
  float *aux_ptr;
  LocalView_p3_alclean_00_000636f0_ptr *object_ptr;
  u32 result;
  float *temp_ptr;
  s32 state;
  LocalView_p3_alclean_00_000636f0_tmp4 *item_ptr;
  u32 car;
  s32 offset;
  LocalView_p3_alclean_00_000636f0_fval4 *node_ptr;
  float scale_f;
  float ratio_f;
  (void) value2;
  GT_STORE_P(frame.slot_4c , (void *) object5);
  frame.slot_48 = value6;
  cursor = FUN_0008f788(((void *) value) + 0x600);
  temp_ptr = GT_LOAD_P(void, object3->voidptr_4);
  aux_ptr = GT_LOAD_P(void, object3->voidptr_0);
  if (temp_ptr != aux_ptr)
  {
    offset = 0;
    ratio_f = 1.0f;
    node_ptr = (void *) aux_ptr;
    GT_STORE_P(frame.slot_50 , temp_ptr);
    while (1)
    {
      state = ((((u8 *) temp_ptr) - ((u8 *) aux_ptr)) >> 3) - offset;
      scale_f = GenAddF(GenMulF(GenSubF(GenAbsF(node_ptr->f32_0), 100.0f), -0.01f), ratio_f);
      car = node_ptr->u32_4;
      if (scale_f < 0.0f)
      {
        scale_f = 0.0f;
      }
      else
        if (ratio_f < scale_f)
      {
        scale_f = 1.0f;
      }
      if (1 < state)
      {
        scale_f = GenMulF(scale_f, 0.4f);
      }
      if (3 < state)
      {
        scale_f = 0.0f;
      }
      item_ptr = ((void *) value) + (car * 4);
      item_ptr->f32_4260 = GenAddF(item_ptr->f32_4260, GenMulF(GenSubF(scale_f, item_ptr->f32_4260), 0.08f));
      GT_LOAD_P(LocalView_p3_alclean_00_NestedView_000636f0_1, frame.slot_4c)->u32_0 = GT_LOAD_P(LocalView_p3_alclean_00_NestedView_000636f0_1, frame.slot_4c)->u32_0 + 1;
      offset = offset + 1;
      if ((((0.0f < item_ptr->f32_4260) && ((*object4) < 6)) && (state < 5)) && ((object_ptr = FUN_000d6588(value->u32_5ac, car), object_ptr != 0)))
      {
        *((float *) ((((*object4) * 4) + cursor) + 0x22c4)) = item_ptr->f32_4260;
        *((u32 *) ((((*object4) * 4) + cursor) + 0x22f4)) = car;
        state = *object4;
        result = GT_LOAD_FN(Vcall_000636f0_1, GT_LOAD_P(Vtable_000636f0_ptr, object_ptr->ptr_0)->ptr_50)(object_ptr);
        FUN_0008ef74(cursor, state, result);
        state = *object4;
        result = GT_LOAD_FN(Vcall_000636f0_1, GT_LOAD_P(Vtable_000636f0_ptr, object_ptr->ptr_0)->ptr_54)(object_ptr);
        FUN_0008efe4(cursor, state, result);
        state = FUN_000d8d28(value->u32_5ac, car);
        if ((state == 0) || (car == frame.slot_48))
        {
          *((u32 *) ((((*object4) * 4) + cursor) + 0x2644)) = 0;
          *((u32 *) ((((*object4) * 4) + cursor) + 0x265c)) = 0;
          *((u32 *) ((((*object4) * 4) + cursor) + 0x2674)) = 0;
        }
        else
        {
          FUN_0009fbd0(state, frame.slot_d0, frame.slot_90);
          *((u32 *) ((((*object4) * 4) + cursor) + 0x2644)) = frame.slot_b8;
          *((u32 *) ((((*object4) * 4) + cursor) + 0x265c)) = frame.slot_b4;
          *((u32 *) ((((*object4) * 4) + cursor) + 0x2674)) = frame.slot_bc;
          *object4 = (*object4) + 1;
        }
      }
      node_ptr = ((void *) node_ptr) + 8;
      if (((void *) GT_LOAD_P(float, frame.slot_50)) == node_ptr)
        break;
      temp_ptr = GT_LOAD_P(void, object3->voidptr_4);
      aux_ptr = GT_LOAD_P(void, object3->voidptr_0);
    }

  }
  return;
}
