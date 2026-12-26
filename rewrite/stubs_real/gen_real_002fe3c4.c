/* GT PSP EBOOT 0x002fe3c4 - leaf helper */
#include "stubs_real.h"
LocalView_real_002fe3c4_ptr *gen_real_002fe3c4(Arg0Object_cdb653 *object, Arg1Object_1ab53e *value2)
{
  s16 word;
  s32 offset;
  LocalView_real_002fe3c4_ptr *object_ptr;
  if ((value2->u16_e2 & 0x4000) == 0)
  {
    object_ptr = (void *) FUN_002fe25c(gt_u32_from_ptr(object));
    if (object_ptr != 0)
    {
      object_ptr->s16_4 = (s16) object->s32_98;
      word = ((s16) ((((s32) ((__INTPTR_TYPE__) object_ptr)) - GT_LOAD_P(LocalView_real_NestedView_002fe3c4_1, object->ptr_a0)->s32_0) >> 1)) * (-0x5555);
      if (((s16) object->s32_98) == (-1))
      {
        object->s16_9a = word;
      }
      object->s16_98 = word;
      object->s32_9c = object->s32_9c + 1;
      offset = object->s32_7c;
      value2->u16_ee = 0xffff;
      value2->u16_e2 = value2->u16_e2 | 0x4000;
      value2->s16_ea = ((s16) ((((s32) ((__INTPTR_TYPE__) object_ptr)) - offset) >> 1)) * (-0x5555);
      object_ptr->s16_0 = ((s16) (((u32) (((s32) (((s32) ((__INTPTR_TYPE__) ((void *) value2))) - object->s32_0)) >> 4)))) * (-0x1111);
      object_ptr->s16_2 = (((u16) object_ptr->s16_2) & 0xc000U) | ((((s16) (((s32) (((u32) ((u16) object_ptr->s16_2)) << 0x12)) >> 0x12)) + 1U) & 0x3fff);
    }
  }
  else
  {
    object_ptr = (void *) (((u8 *) GT_LOAD_P(void, object->voidptr_7c)) + (value2->s16_ea * 6));
  }
  return object_ptr;
}
