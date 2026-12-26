/* GT PSP EBOOT 0x00372638 - leaf helper */
#include "p2r9g_b13_01.h"
void p2r9g_p2r9g_b13_01_00372638(Arg0Object_9d3597 *value, Arg1Object_72f152 *object2, Arg2Object_99758f *object3)
{
  Frame_00372638 frame;
  s32 *aux_ptr;
  void *temp_ptr;
  s32 offset;
  LocalView_p2r9g_b13_01_00372638_tmp3 *object_ptr;
  u32 state;
  u32 status;
  void *call_ptr;
  void *data_ptr;
  state = (value->u32_10 & 0x7ff) >> 3;
  data_ptr = (void *) FUN_00371edc(state, value);
  if (object3->s32_0 != 0)
  {
    call_ptr = 0;
    do
    {
      while (object3->s32_4 != 0)
      {
        if (((value->u32_10 & 4) != 0) && ((object_ptr = (LocalView_p2r9g_b13_01_00372638_tmp3 *) (((u8 *) object3) + (((u8 *) ((__INTPTR_TYPE__) 4)) - ((u8 *) GT_LOAD_P(void, object3->voidptr_4)))), call_ptr != object_ptr)))
        {
          state = FUN_77e4_00371f68(object_ptr);
          data_ptr = (void *) FUN_00371edc(state & 0xff, value);
          call_ptr = object_ptr;
        }
        if (state == 0)
        {
          if (object3->s32_8 != 0)
          {
            object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_01_00372638_tmp3, object2->ptr_0);
            goto label_1;
          }
          object_ptr = (void *) GT_LOAD_P(void, object3->voidptr_0);
          goto label_2;
        }
        FUN_e378_00371da0(state & 0xff, data_ptr, &object3->s32_8, frame.slot_40);
        status = FUN_00371c8c(state & 0xff);
        if (status < 4)
        {
          if ((((1 << ((status & 3) << 3)) - 1U) & frame.slot_40[0]) == 0)
          {
            object_ptr = (void *) GT_LOAD_P(void, object3->voidptr_0);
            goto label_3;
          }
          object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_01_00372638_tmp3, object2->ptr_0);
          label_1:
          if (object_ptr == 0)
          {
            object_ptr = (void *) GT_LOAD_P(void, object3->voidptr_0);
          }
          else
          {
            offset = object_ptr->s32_4;
            object_ptr->s32_4 = offset + 1;
            GT_STORE_P(*((GT_PTR32(s32) *) (((u8 *) (((void *) object_ptr) + (offset * 4))) + 8)), (void *) object3);
            object_ptr = (void *) GT_LOAD_P(void, object3->voidptr_0);
          }

          goto label_2;
        }
        if (frame.slot_40[0] != 0)
        {
          object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_01_00372638_tmp3, object2->ptr_0);
          goto label_1;
        }
        object_ptr = (void *) GT_LOAD_P(void, object3->voidptr_0);
        label_3:
        aux_ptr = (void *) (((u8 *) (((void *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((void *) object_ptr) + (u32) (__UINTPTR_TYPE__) object3)))) + 4);

        object3 = (void *) (((u8 *) (((void *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((void *) object_ptr) + (u32) (__UINTPTR_TYPE__) object3)))) + 4);
        if ((*aux_ptr) == 0)
        {
          return;
        }
      }

      object_ptr = (void *) GT_LOAD_P(void, object3->voidptr_0);
      label_2:
      aux_ptr = (void *) (((u8 *) (((void *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((void *) object_ptr) + (u32) (__UINTPTR_TYPE__) object3)))) + 4);

      object3 = (void *) (((u8 *) (((void *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((void *) object_ptr) + (u32) (__UINTPTR_TYPE__) object3)))) + 4);
    }
    while ((*aux_ptr) != 0);
  }
  return;
}
