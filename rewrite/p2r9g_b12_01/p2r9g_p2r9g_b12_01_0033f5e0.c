/* GT PSP EBOOT 0x0033f5e0 - leaf helper */
#include "p2r9g_b12_01.h"
u32 p2r9g_p2r9g_b12_01_0033f5e0(Arg0Object_4f75fa *object, s16 value2)
{
  s32 *aux_ptr;
  s16 state;
  s32 *temp_ptr;
  LocalView_p2r9g_b12_01_0033f5e0_ptr3 *object_ptr;
  s32 index;
  s32 *cursor;
  s32 *call_ptr;
  LocalView_p2r9g_b12_01_0033f5e0_ptr6 *item_ptr;
  call_ptr = ((void *) object) + 0x12c;
  FUN_003304e0(call_ptr);
  cursor = ((void *) object) + 0x454;
  if (object->s32_8d4 != 0)
  {
    index = 0;
    temp_ptr = cursor;
    object_ptr = (void *) cursor;
    do
    {
      aux_ptr = (s32 *) (((u8 *) temp_ptr) + 1024);
      temp_ptr = (s32 *) (((u8 *) temp_ptr) + 1);
      if ((((s8) (*aux_ptr)) != '\0') && (((s32) value2) == object_ptr->s32_200))
      {
        if (((-1) < index) && ((((u32 *) ((__INTPTR_TYPE__) cursor[index])) != 0) && ((item_ptr = (void *) (GT_LOAD_P(s16, *((GT_PTR32(s16) *) ((__INTPTR_TYPE__) cursor[index])))), item_ptr != 0))))
        {
          state = item_ptr->s16_16;
          index = GT_LOAD_FN(Vcall_0033f5e0_1, GT_LOAD_P(Vtable_0033f5e0_object, object->ptr_0)->ptr_90)(object, 0, gt_ptr_from_u32(*((u32 *) (((void *) object) + 0x8d4))), gt_u32_from_ptr(((void *) object) + 0x454));
          if (state == index)
          {
            item_ptr->s16_16 = 0;
            FUN_0033f554(object, (s32) item_ptr->s16_0, 0);
          }
          FUN_0033057c(call_ptr);
          return 1;
        }
        break;
      }
      index = index + 1;
      object_ptr = ((void *) object_ptr) + 4;
    }
    while (object->s32_8d4 != index);
  }
  FUN_0033057c(call_ptr);
  return 0;
}
