/* GT PSP EBOOT 0x00174950 - leaf helper */
#include "p2r9g_b05_00.h"
void p2r9g_p2r9g_b05_00_00174950(Arg0Object_2ad80d *object)
{
  Frame_00174950 frame;
  u32 word;
  u32 *aux_ptr;
  u32 value;
  u32 offset;
  u32 data_word;
  s32 delta;
  u32 *temp_ptr;
  u32 *call_ptr;
  s32 distance;
  u32 stride;
  u32 field_value;
  if (((u32) (((object->s32_84 - object->s32_74) * 8) - object->s32_78)) < 0x20)
  {
    aux_ptr = (void *) FUN_00257c20(4, 4);
    temp_ptr = (void *) GT_LOAD_P(void, object->voidptr_74);
    offset = object->s32_78;
    delta = (object->s32_80 + ((object->s32_7c - ((s32) ((__INTPTR_TYPE__) temp_ptr))) * 8)) - offset;
    stride = 0;
    call_ptr = aux_ptr;
    if (0 < delta)
    {
      distance = 0;
      value = *temp_ptr;
      while (1)
      {
        data_word = 1 << (stride & 0x1f);
        if (((1 << (offset & 0x1f)) & value) == 0)
        {
          *call_ptr = (*call_ptr) & (~data_word);
        }
        else
        {
          *call_ptr = data_word | (*call_ptr);
        }
        offset = offset + 1;
        distance = distance + 1;
        stride = stride + 1;
        if (offset == 0x20)
        {
          temp_ptr = (u32 *) (((u8 *) temp_ptr) + 4);
          offset = 0;
        }
        if (stride == 0x20)
        {
          call_ptr = (u32 *) (((u8 *) call_ptr) + 4);
          stride = 0;
        }
        if (delta == distance)
          break;
        value = *temp_ptr;
      }

    }
    delta = object->s32_74;
    object->s32_80 = stride;
    GT_STORE_P(object->ptr_7c , (void *) ((void *) call_ptr));
    if (delta != 0)
    {
      thunk_FUN_00331254(delta, (object->s32_84 - delta) & 0xfffffffc, 4);
    }
    GT_STORE_P(object->ptr_84 , (void *) ((u32 *) (((u8 *) aux_ptr) + 4)));
    object->s32_78 = 0;
    GT_STORE_P(object->ptr_74 , (void *) ((void *) aux_ptr));
    delta = GT_LOAD_P(Vtable_00174950_object, object->ptr_0);
  }
  else
  {
    delta = GT_LOAD_P(Vtable_00174950_object, object->ptr_0);
  }
  word = gt_fpu_bits(gen_data_004da764);
  field_value = gt_fpu_bits(gen_data_004da760);
  delta = GT_LOAD_FN(Vcall_00174950_2, GT_LOAD_P(Vtable_00174950_object, object->ptr_0)->ptr_110)(object);
  object->s32_180 = delta;
  FUN_00257a28(delta);
  frame.slot_28 = word;
  frame.slot_30 = 0;
  frame.slot_2c = 0;
  frame.slot_24 = field_value;
  FUN_001a54b8(object->s32_180, &frame.slot_30);
  GT_LOAD_FN(Vcall_00174950_1, GT_LOAD_P(Vtable_00174950_obj1, ((LocalView_p2r9g_b05_00_00174950_obj1 *) GT_LOAD_P(void, object->voidptr_180))->ptr_0)->ptr_18c)(((LocalView_p2r9g_b05_00_00174950_obj1 *) GT_LOAD_P(void, object->voidptr_180)));
  object->u8_1b4 = 0;
  return;
}
