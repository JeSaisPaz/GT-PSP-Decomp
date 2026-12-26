/* GT PSP EBOOT 0x00340528 - leaf helper */
#include "p2r9g_b13_00.h"
s32 p2r9g_p2r9g_b13_00_00340528(Arg0Object_0960f3 *object, u16 value2)
{
  Frame_00340528 frame;
  s32 *aux_ptr;
  s16 state;
  s16 status;
  s32 mode;
  s32 *temp_ptr;
  LocalView_p2r9g_b13_00_00340528_ptr3 *object_ptr;
  LocalView_p2r9g_b13_00_00340528_tmp2 *item_ptr;
  s32 *cursor;
  s32 *call_ptr;
  call_ptr = ((void *) object) + 0x12c;
  FUN_003304e0(call_ptr);
  cursor = ((void *) object) + 0x454;
  if (object->s32_8d4 != 0)
  {
    item_ptr = 0;
    temp_ptr = cursor;
    object_ptr = (void *) cursor;
    do
    {
      aux_ptr = (s32 *) (((u8 *) temp_ptr) + 1024);
      temp_ptr = (s32 *) (((u8 *) temp_ptr) + 1);
      if ((((s8) (*aux_ptr)) != '\0') && (((s32) ((s16) value2)) == object_ptr->s32_200))
      {
        if (((-1) < ((s32) ((__UINTPTR_TYPE__) item_ptr))) && ((((s32 *) ((__INTPTR_TYPE__) cursor[(__UINTPTR_TYPE__) item_ptr])) != 0) && ((item_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) ((__INTPTR_TYPE__) cursor[(__UINTPTR_TYPE__) item_ptr]))), item_ptr != 0))))
        {
          state = item_ptr->s16_16;
          mode = GT_LOAD_FN(Vcall_00340528_1, GT_LOAD_P(Vtable_00340528_object, object->ptr_0)->ptr_90)(object, 0, gt_ptr_from_u32(*((u32 *) (((void *) object) + 0x8d4))), gt_u32_from_ptr(((void *) object) + 0x454));
          status = item_ptr->s16_16;
          if ((state != mode) && (status == 0))
          {
            mode = GT_LOAD_FN(Vcall_00340528_2, GT_LOAD_P(Vtable_00340528_object, object->ptr_0)->ptr_a0)(object);
            if (mode == 0)
            {
              frame.slot_30 = 0;
              frame.slot_28 = (u32) value2;
              frame.slot_2c = 0;
              FUN_0033e9d0(object, 7, &frame.slot_30, 0xc, 1);
              status = item_ptr->s16_16;
            }
            else
            {
              state = GT_LOAD_FN(Vcall_00340528_1, GT_LOAD_P(Vtable_00340528_object, object->ptr_0)->ptr_90)(object, 0, 0, 0);
              item_ptr->s16_16 = state;
              FUN_0033f554(object, (s32) ((s16) value2), (s32) state);
              status = item_ptr->s16_16;
            }
          }
          FUN_0033057c(call_ptr);
          return (s32) status;
        }
        break;
      }
      item_ptr = ((void *) item_ptr) + 1;
      object_ptr = ((void *) object_ptr) + 4;
    }
    while (GT_LOAD_P(void, object->voidptr_8d4) != item_ptr);
  }
  FUN_0033057c(call_ptr);
  return -1;
}
