/* GT PSP EBOOT 0x0032ca6c - leaf helper */
#include "p2r9g_b12_00.h"
void p2r9g_p2r9g_b12_00_0032ca6c(Arg0Object_0f9e03 *value, u32 value2, Arg2Object_112b77 *object3, s32 value4, Arg4Object_5f8e73 *object5)
{
  Frame_0032ca6c frame;
  u32 offset;
  u32 delta;
  s32 distance;
  LocalView_p2r9g_b12_00_0032ca6c_ptr *object_ptr;
  s32 state;
  void *aux_ptr;
  u32 *temp_ptr;
  FnPtr_0032ca6c_ptr3 status;
  void *call_ptr;
  u8 *object5_bytes = (u8 *) object5;
  call_ptr = ((void *) value) + 0x8fc;
  temp_ptr = (void *) object5;
  FUN_003304e0(call_ptr);
  status = (FnPtr_0032ca6c_ptr3) ((__INTPTR_TYPE__) value->u32_14);
  if (status == 0)
  {
    label_1:
    FUN_73c9_0033057c(call_ptr);

    return;
  }
  frame.slot_1e0 = 0;
  frame.slot_1dc = 0;
  frame.slot_1d8 = 0;
  frame.slot_1d4 = 0;
  frame.slot_1d0 = 0;
  GT_STORE_P(frame.slot_1cc , 0);
  if (object3 != 0)
  {
    frame.slot_1d8 = object3->s32_0;
    frame.slot_1d4 = (u32) (*(u8 *) (void *) &object3->u16_4);
  }
  frame.slot_1e0 = FUN_0032b774(value, value2);
  frame.slot_1d0 = value4;
  GT_STORE_P(frame.slot_1cc , (void *) object5);
  if (frame.slot_1e0 == 0xb)
  {
    if (object5 == 0)
    {
      aux_ptr = (void *) GT_LOAD_P(void, value->voidptr_18);
      goto label_2;
    }
    if (0 < value4)
    {
      offset = (((s32) ((__INTPTR_TYPE__) object5)) + 3U) & 3;
      distance = object5->u32_4;
      state = object5->u32_8;
      GT_STORE_P(frame.slot_1cc , (void *) (((void *) object5) + 0xc));
      frame.slot_1d0 = value4 + (-0xc);
      delta = ((u32) ((__UINTPTR_TYPE__) object5)) & 3;
      frame.slot_1dc = ((((*((s32 *) ((object5_bytes + 3U) - offset))) << ((3 - offset) * 8)) | (((u32) ((__UINTPTR_TYPE__) temp_ptr)) & (((u32) (0xffffffffull >> ((offset + 1) * 8)))))) & (((u32) (0xffffffffull << ((4 - delta) * 8))))) | ((*((u32 *) (object5_bytes - delta))) >> (delta * 8));
      if ((((distance != 0) || (state != 0)) && (value->u8_5 != '\0')) && ((value->s32_a0 != distance) || (value->s32_a4 != state)))
      {
        if ((distance == (-1)) && (state == (-1)))
        {
          FUN_0032c8fc(value, GT_LOAD_P(Arg4Object_5f8e73, frame.slot_1cc), frame.slot_1d0, frame.slot_1dc, 1, 1);
        }
        else
        {
          FUN_0032c660(value, 0, distance, state, GT_LOAD_P(void, frame.slot_1cc), frame.slot_1d0, frame.slot_1dc, 1, 1, 0);
        }
      }
      switch (frame.slot_1dc)
      {
        case 3:
          frame.slot_1c8 = GT_LOAD_P(Arg4Object_5f8e73, frame.slot_1cc)->u32_0;
          GT_STORE_P(frame.slot_1c4 , (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(Arg4Object_5f8e73, frame.slot_1cc))[1]));
          GT_STORE_P(frame.slot_124 , (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(Arg4Object_5f8e73, frame.slot_1cc))[3]));
          GT_STORE_P(frame.slot_128 , (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(Arg4Object_5f8e73, frame.slot_1cc))[2]));
          FUN_1533_fix964eb4_00375a88(frame.slot_120, (LocalView_p2r9g_b12_00_NestedView_0032ca6c_1 *) (((u8 *) GT_LOAD_P(Arg4Object_5f8e73, frame.slot_1cc)) + 16), GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(Arg4Object_5f8e73, frame.slot_1cc))[1]));
          frame.slot_1c0 = frame.slot_1d8;
          frame.slot_1bc = frame.slot_1d4;
          FUN_0032b950(value, &frame.slot_1c8);
          status = (FnPtr_0032ca6c_ptr3) ((__INTPTR_TYPE__) value->u32_14);
          break;

        case 4:
          FUN_0032bad0(value, GT_LOAD_P(Arg4Object_5f8e73, frame.slot_1cc), frame.slot_1d0);
          status = (FnPtr_0032ca6c_ptr3) ((__INTPTR_TYPE__) value->u32_14);
          break;

        case 5:
          status = (FnPtr_0032ca6c_ptr3) ((__INTPTR_TYPE__) value->u32_14);
          if (value->u8_5 == '\0')
        {
          aux_ptr = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(Arg4Object_5f8e73, frame.slot_1cc))[1]);
          value->u32_9638 = GT_LOAD_P(Arg4Object_5f8e73, frame.slot_1cc)->u32_0;
          GT_STORE_P(value->ptr_963c , (void *) aux_ptr);
        }
          break;

        case 6:

        case 7:

        case 8:

        case 9:

        case 10:

        case 0xb:
          status = (FnPtr_0032ca6c_ptr3) ((__INTPTR_TYPE__) value->u32_14);
          break;

        case 0xc:

        case 0xd:
          object_ptr = ((void *) value) + 0x95b8;
          distance = 0;
          do
        {
          if ((object_ptr->s32_0 == frame.slot_1d8) && (((u32) object_ptr->s32_4) == frame.slot_1d4))
          {
            value = ((void *) value) + (distance * 8);
            value->u32_95b8 = 0;
            value->u32_95bc = 0;
            break;
          }
          distance = distance + 1;
          object_ptr = ((void *) object_ptr) + 8;
        }
        while (distance != 0x10);
          goto label_1;

        default:
          status = (FnPtr_0032ca6c_ptr3) ((__INTPTR_TYPE__) value->u32_14);

      }

    }
  }
  aux_ptr = (void *) GT_LOAD_P(void, value->voidptr_18);
  label_2:
  (*status)(&frame.slot_1e0, aux_ptr);

  FUN_0033057c(call_ptr);
  return;
}
/* gt-local-literal: compiler-generated switch jump table */
