/* GT PSP EBOOT 0x00387f44 - leaf helper */
#include "p2r9s_b14_00.h"
void p2r9s_p2r9s_b14_00_00387f44(Arg0Object_d3382d *object, u8 *value2, s32 value3)
{
  Frame_00387f44 frame = {0}; /* EBOOT leaves this stack frame unwritten; 0 matches the allowed deterministic choice. */
  u32 offset;
  void *aux_ptr;
  void *temp_ptr = 0; /* original s0 is unwritten if the loop is skipped; 0 matches the allowed deterministic choice. */
  LocalView_p2r9s_b14_00_00387f44_ptr *object_ptr;
  s32 delta;
  void *call_ptr;
  call_ptr = (void *) ((__INTPTR_TYPE__) ((s32) (((s32) ((u32) ((value2 - ((u8 *) object)) >> 3) * 0xaaaaaaabu)))));
  if (0x10 < ((s32) ((__INTPTR_TYPE__) call_ptr)))
  {
    GT_STORE_P(frame.slot_40 , (void *) object);
    frame.slot_3c = value3;
    if (value3 != 0)
    {
      GT_STORE_P(frame.slot_38 , (void *) (&object->ptr_8));
      delta = 0;
      do
      {
        object_ptr = ((void *) object) + (((((s32) ((__INTPTR_TYPE__) call_ptr)) / 2) * 6) * 4);
        value3 = value3 + (-1);
        call_ptr = (void *) FUN_a83d_0038672c(GT_LOAD_P(u16, object->ptr_8), (void *) ((__INTPTR_TYPE__) GT_LOAD_P(u32, frame.slot_38)[1]), GT_LOAD_P(void, object_ptr->voidptr_8), GT_LOAD_P(void, object_ptr->voidptr_c));
        if (call_ptr == 0)
        {
          call_ptr = (void *) FUN_3a29_0038672c(GT_LOAD_P(u16, object->ptr_8), (void *) ((__INTPTR_TYPE__) GT_LOAD_P(u32, frame.slot_38)[1]), *((u32 *) (value2 + (-0x10))), *((u32 *) (value2 + (-0xc))));
          if (call_ptr == 0)
          {
            call_ptr = (void *) FUN_88d2_0038672c(GT_LOAD_P(void, object_ptr->voidptr_8), GT_LOAD_P(void, object_ptr->voidptr_c), *((u32 *) (value2 + (-0x10))), *((u32 *) (value2 + (-0xc))));
            if (call_ptr != 0)
            {
              object_ptr = (void *) (value2 + (-0x18));
            }
            goto label_1;
          }
          frame.slot_54 = object->u32_4;
          object_ptr = (void *) object;
        }
        else
        {
          call_ptr = (void *) FUN_88d2_0038672c(GT_LOAD_P(void, object_ptr->voidptr_8), GT_LOAD_P(void, object_ptr->voidptr_c), *((u32 *) (value2 + (-0x10))), *((u32 *) (value2 + (-0xc))));
          if (call_ptr == 0)
          {
            call_ptr = (void *) FUN_3a29_0038672c(GT_LOAD_P(u16, object->ptr_8), (void *) ((__INTPTR_TYPE__) GT_LOAD_P(u32, frame.slot_38)[1]), *((u32 *) (value2 + (-0x10))), *((u32 *) (value2 + (-0xc))));
            if (call_ptr == 0)
            {
              frame.slot_54 = object->u32_4;
              object_ptr = (void *) object;
              goto label_2;
            }
            object_ptr = (void *) (value2 + (-0x18));
          }
          else
          {
          }
          label_1:
          frame.slot_54 = object_ptr->u32_4;

        }
        label_2:
        frame.slot_58 = object_ptr->u32_0;

        GT_STORE_P(frame.slot_4c , 0);
        offset = (object_ptr->u32_c - object_ptr->u32_8) & 0xfffffffe;
        GT_STORE_P(frame.slot_50 , 0);
        GT_STORE_P(frame.slot_48 , 0);
        GT_STORE_P(frame.slot_50 , (void *) FUN_2dd3_00257c20(offset, 4));
        aux_ptr = GT_LOAD_P(void, frame.slot_50) + offset;
        GT_STORE_P(frame.slot_4c , (void *) GT_LOAD_P(void, frame.slot_50));
        GT_STORE_P(frame.slot_48 , (void *) aux_ptr);
        GT_STORE_P(frame.slot_4c , (void *) FUN_ea2f_fix8f1b37_00386654(GT_LOAD_P(void, object_ptr->voidptr_8), GT_LOAD_P(void, object_ptr->voidptr_c), GT_LOAD_P(void, frame.slot_50), frame.slot_5f));
        temp_ptr = (void *) FUN_003874a4(object, value2, &frame.slot_58, aux_ptr);
        FUN_00386644(GT_LOAD_P(void, frame.slot_50), GT_LOAD_P(void, frame.slot_4c), &frame.slot_60);
        if (GT_LOAD_P(void, frame.slot_50) != 0)
        {
          thunk_FUN_00331254(GT_LOAD_P(void, frame.slot_50), ((((u8 *) GT_LOAD_P(void, frame.slot_48)) - ((u8 *) GT_LOAD_P(void, frame.slot_50))) >> 1) << 1, 4);
        }
        p2r9s_p2r9s_b14_00_00387f44(temp_ptr, value2, value3);
        call_ptr = (void *) ((__INTPTR_TYPE__) ((s32) (((s32) ((u32) ((((u8 *) temp_ptr) - ((u8 *) GT_LOAD_P(Arg0Object_d3382d, frame.slot_40))) >> 3) * 0xaaaaaaabu)))));
        if (((s32) ((__INTPTR_TYPE__) call_ptr)) < 0x11)
        {
          return;
        }
        delta = delta + 1;
        value2 = temp_ptr;
      }
      while (frame.slot_3c != delta);
    }
    FUN_00387c08(object, value2, value2, temp_ptr);
  }
  return;
}
