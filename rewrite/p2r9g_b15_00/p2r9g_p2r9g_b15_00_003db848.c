/* GT PSP EBOOT 0x003db848 - leaf helper */
#include "p2r9g_b15_00.h"
Arg0Object_7ffe04 *p2r9g_p2r9g_b15_00_003db848(Arg0Object_7ffe04 *object, Arg1Object_f56df3 *object2)
{
  Frame_003db848 frame;
  s32 word;
  u32 *aux_ptr;
  s32 offset;
  u32 *temp_ptr;
  s32 delta;
  s32 distance;
  u32 stride;
  u32 amount;
  if (((void *) object2) != object)
  {
    aux_ptr = (void *) GT_LOAD_P(void, object->voidptr_0);
    distance = object2->s32_4;
    temp_ptr = (void *) GT_LOAD_P(void, object2->voidptr_0);
    word = (distance - ((s32) ((__INTPTR_TYPE__) temp_ptr))) >> 2;
    amount = word * (-0x49249249);
    if (((u32) (((s32) ((u32) ((object->s32_8 - ((s32) ((__INTPTR_TYPE__) aux_ptr))) >> 2) * 0xb6db6db7u)))) < amount)
    {
      offset = 0;
      delta = 0;
      if (amount != 0)
      {
        offset = word << 2;
        delta = FUN_e041_00331da0(offset);
      }
      FUN_003daad8(temp_ptr, distance, delta, &frame.slot_30);
      FUN_5f3d_003d97d8(object->s32_0, object->s32_4, frame.slot_2d);
      if (object->s32_0 != 0)
      {
        FUN_5ca4_00331254(object->s32_0);
      }
      object->s32_8 = delta + offset;
      object->s32_0 = delta;
    }
    else
    {
      offset = object->s32_4;
      stride = ((s32) ((u32) ((offset - ((s32) ((__INTPTR_TYPE__) aux_ptr))) >> 2) * 0xb6db6db7u));
      if (stride < amount)
      {
        if (0 < ((s32) stride))
        {
          amount = 0;
          do
          {
            *aux_ptr = *temp_ptr;
            FUN_003d9fdc((u32 *) (((u8 *) aux_ptr) + 4), (u32 *) (((u8 *) temp_ptr) + 4));
            amount = amount + 1;
            FUN_003dac3c((u32 *) (((u8 *) aux_ptr) + 16), (u32 *) (((u8 *) temp_ptr) + 16));
            temp_ptr = (u32 *) (((u8 *) temp_ptr) + 28);
            aux_ptr = (u32 *) (((u8 *) aux_ptr) + 28);
          }
          while (amount != stride);
          temp_ptr = (void *) GT_LOAD_P(void, object2->voidptr_0);
          distance = object2->s32_4;
          aux_ptr = (void *) GT_LOAD_P(void, object->voidptr_0);
          offset = object->s32_4;
        }
        FUN_c944_003daad8(gt_ptr_from_u32(gt_u32_from_ptr((u8 *) temp_ptr) + ((offset - ((s32) ((__INTPTR_TYPE__) aux_ptr))) & 0xfffffffcU)), distance, offset, &frame.slot_2f);
        offset = word * 4;
      }
      else
      {
        if (0 < ((s32) amount))
        {
          stride = 0;
          do
          {
            *aux_ptr = *temp_ptr;
            FUN_003d9fdc((u32 *) (((u8 *) aux_ptr) + 4), (u32 *) (((u8 *) temp_ptr) + 4));
            stride = stride + 1;
            FUN_003dac3c((u32 *) (((u8 *) aux_ptr) + 16), (u32 *) (((u8 *) temp_ptr) + 16));
            temp_ptr = (u32 *) (((u8 *) temp_ptr) + 28);
            aux_ptr = (u32 *) (((u8 *) aux_ptr) + 28);
          }
          while (amount != stride);
          offset = object->s32_4;
        }
        FUN_003d9cc8(aux_ptr, offset, &frame.slot_2e);
        offset = word * 4;
      }
    }
    object->s32_4 = object->s32_0 + offset;
  }
  return object;
}
