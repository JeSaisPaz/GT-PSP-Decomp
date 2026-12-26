/* GT PSP EBOOT 0x0035faf8 - leaf helper */
#include "p2r9s_b13_00.h"
u32 p2r9s_p2r9s_b13_00_0035faf8(u8 *value, u32 value2, u32 value3, u32 value4, void *value5, u32 value6)
{
  Frame_0035faf8 frame = {0}; /* EBOOT leaves this stack frame unwritten; 0 matches the allowed deterministic choice. */
  u8 word;
  u8 result;
  u8 state;
  LocalView_p2r9s_b13_00_0035faf8_ptr *object_ptr;
  void *aux_ptr = 0; /* original register is unwritten on early label_1 paths; 0 matches the allowed deterministic choice. */
  void *temp_ptr;
  void *call_ptr;
  void *data_ptr;
  u8 *work_ptr;
  void *state_ptr;
  u32 *value_ptr;
  void *context_ptr;
  void *target;
  u32 *handle;
  void *link;
  LocalView_p2r9s_b13_00_0035faf8_ptr5 *item_ptr;
  void *ref;
  void *item;
  void *object;
  void *object_1;
  void *object_2;
  void *object_3;
  void *object_4;
  void *object_5;
  u8 *value5_bytes = (u8 *) value5;
  (void) value2;
  (void) value3;
  (void) value4;
  work_ptr = (void *) frame.slot_40;
  FUN_0035e198(value);
  frame.slot_38 = *((u32 *) (value + (-0xc)));
  object_1 = GT_LOAD_P(void, *((GT_PTR32(void) *) (value + (-0x10))));
  object_2 = GT_LOAD_P(void, *((GT_PTR32(void) *) (value + (-0x18))));
  object_3 = GT_LOAD_P(void, *((GT_PTR32(void) *) (value + (-0x24))));
  FUN_003605b4(*((u32 *) (value + (-0x28))));
  FUN_0035e198(value);
  object_ptr = (void *) FUN_0035e178();
  item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b13_00_0035faf8_ptr5, object_ptr->ptr_0);
  handle = ((void *) item_ptr) + 0x50;
  FUN_0035f7dc(0, object_1, frame.slot_40);
  state_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_0);
  value_ptr = handle;
  temp_ptr = object_2;
  object_4 = (void *) FUN_0035fa70(frame.slot_40, state_ptr, (u32) ((__UINTPTR_TYPE__) value_ptr), (s32) ((__INTPTR_TYPE__) temp_ptr));
  if (object_4 == 0)
  {
    temp_ptr = (void *) FUN_6ca1_0035fa70(frame.slot_40, gen_tbl_004d8048, 0, object_2);
    if (temp_ptr == 0)
    {
      FUN_ed44_00360564(object_3);
    }
    object_ptr = (void *) FUN_0035de98(4);
    GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004d8088);
    FUN_0035e498(object_ptr, gen_tbl_004d8048, gt_u32_from_ptr((const void *)gen_func_00360134));
  }
  FUN_0035e50c();
  GT_STORE_P(frame.slot_c0 , (void *) (value5_bytes + 0x20));
  if (work_ptr != ((u8 *) ((__INTPTR_TYPE__) 0x1)))
  {
    return 3;
  }
  frame.slot_84 = 0;
  if (value_ptr == ((u32 *) ((__INTPTR_TYPE__) 0x432b2b00)))
  {
    frame.slot_84 = (u32) (temp_ptr == ((void *) ((__INTPTR_TYPE__) ((s32) 0x474e5543))));
  }
  frame.slot_80 = (u32) ((__UINTPTR_TYPE__) state_ptr);
  frame.slot_70 = (u32) ((__UINTPTR_TYPE__) object_3);
  GT_STORE_P(frame.slot_6c , (void *) handle);
  frame.slot_68 = (s32) ((__INTPTR_TYPE__) object_2);
  GT_STORE_P(frame.slot_64 , (void *) item_ptr);
  if ((state_ptr != ((void *) ((__INTPTR_TYPE__) 6))) || (frame.slot_84 == 0))
  {
    frame.slot_88 = FUN_0036ea24(value6);
    if (frame.slot_88 == 0)
    {
      return 8;
    }
    object_5 = (void *) FUN_10c0_fix97f268_0035f7dc(value6, frame.slot_88, &frame.slot_ac);
    frame.slot_a4 = FUN_0035f574(frame.slot_98, value6);
    object_4 = (void *) FUN_0036ea14(value6);
    word = ((u32) ((__UINTPTR_TYPE__) object_5)) < frame.slot_9c;
    while (result = frame.slot_97, word)
    {
      object_3 = (void *) FUN_c601_0035f574(frame.slot_97, 0);
      context_ptr = (void *) FUN_0035f6a0(result, object_3, object_5, &frame.slot_bc);
      result = frame.slot_97;
      object_1 = (void *) FUN_c601_0035f574(frame.slot_97, 0);
      context_ptr = (void *) FUN_0035f6a0(result, object_1, context_ptr, &frame.slot_b0);
      result = frame.slot_97;
      object_1 = (void *) FUN_c601_0035f574(frame.slot_97, 0);
      context_ptr = (void *) FUN_0035f6a0(result, object_1, context_ptr, &frame.slot_b4);
      object_5 = (void *) FUN_dbe8_0035f614(context_ptr, &frame.slot_b8);
      if (((u32) ((__UINTPTR_TYPE__) ((void *) (((u8 *) object_4) - 1U)))) < ((u32) (frame.slot_ac + frame.slot_bc)))
        break;
      if (((u32) ((__UINTPTR_TYPE__) ((void *) (((u8 *) object_4) - 1U)))) < ((u32) ((frame.slot_ac + frame.slot_bc) + frame.slot_b0)))
      {
        GT_STORE_P(frame.slot_8c , 0);
        if (GT_LOAD_P(void, frame.slot_b4) != 0)
        {
          GT_STORE_P(frame.slot_8c , (void *) (GT_LOAD_P(void, frame.slot_b4) + frame.slot_a8));
        }
        object_4 = 0;
        if (frame.slot_b8 != 0)
        {
          object_4 = (void *) ((__INTPTR_TYPE__) ((frame.slot_9c + frame.slot_b8) + (-1)));
        }
        if (GT_LOAD_P(void, frame.slot_8c) == 0)
        {
          return 8;
        }
        data_ptr = (void *) ((__INTPTR_TYPE__) 2);
        object_2 = 0;
        if (object_4 == 0)
          goto label_1;
        object_2 = 0;
        if ((((frame.slot_80 & 8) == 0) && (value_ptr == ((u32 *) ((__INTPTR_TYPE__) 0x432b2b00)))) && (temp_ptr == ((void *) ((__INTPTR_TYPE__) ((s32) 0x474e5543)))))
        {
          object_2 = GT_LOAD_P(void, *((GT_PTR32(void) *) (value5_bytes + (-0x30))));
        }
        frame.slot_90 = 0;
        goto label_2;
      }
      word = ((u32) ((__UINTPTR_TYPE__) object_5)) < frame.slot_9c;
    }

    GT_STORE_P(frame.slot_8c , 0);
    data_ptr = (void *) ((__INTPTR_TYPE__) 1);
    object_4 = 0;
    object_2 = 0;
    goto label_1;
  }
  frame.slot_88 = *((s32 *) (value5_bytes + (-0x10)));
  GT_STORE_P(frame.slot_8c , (void *) (GT_LOAD_P(void, *((GT_PTR32(void) *) (value5_bytes + (-0xc))))));
  object_2 = GT_LOAD_P(void, *((GT_PTR32(void) *) (value5_bytes + (-0x18))));
  data_ptr = (void *) ((__INTPTR_TYPE__) 1);
  if (GT_LOAD_P(void, frame.slot_8c) != 0)
  {
    data_ptr = (void *) ((__INTPTR_TYPE__) 3);
  }
  label_3:
  if ((((frame.slot_80 & 8) == 0) && (value_ptr == ((u32 *) ((__INTPTR_TYPE__) 0x432b2b00)))) && (temp_ptr == ((void *) ((__INTPTR_TYPE__) ((s32) 0x474e5543)))))
  {
    if (data_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      FUN_0b9f_0035e198(value5);
      FUN_00360564(*((u32 *) (value5_bytes + (-0x24))));
    }
    if (((s32) ((__UINTPTR_TYPE__) object_2)) < 0)
    {
      FUN_f34c_fix88457f_0035f7dc(value6, frame.slot_88, &frame.slot_ac);
      object_3 = (void *) FUN_c601_0035f574(frame.slot_98, value6);
      GT_STORE_P(*((GT_PTR32(void) *) (value5_bytes + (-0xc))), object_3);
    }
    label_4:
    FUN_0036e9c4(value6, 4, value5);

    FUN_037a_0036e9c4(value6, 5, object_2);
    FUN_0036ea1c(value6, GT_LOAD_P(void, frame.slot_8c));
    return 7;
  }

  if (data_ptr != ((void *) ((__INTPTR_TYPE__) 1)))
  {
    if ((-1) < ((s32) ((__UINTPTR_TYPE__) object_2)))
      goto label_4;
    FUN_003605cc();
  }
  FUN_0036059c();
  label_2:
  data_ptr = (void *) FUN_dbe8_0035f648(object_4, &frame.slot_b8);

  FUN_ffc9_0035f648(data_ptr, &frame.slot_b4);
  if (frame.slot_b8 == 0)
  {
    frame.slot_90 = 1;
  }
  else
    if (frame.slot_b8 < 1)
  {
    if (object_2 == 0)
    {
      FUN_6377_0035f614((frame.slot_a0 - frame.slot_b8) + (-1), &frame.slot_b0, GT_LOAD_P(void, frame.slot_c0));
      state = frame.slot_b0 == 0;
    }
    else
    {
      state = FUN_1250_0035fa70(&frame.slot_ac, object_2, (u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, frame.slot_c0)), frame.slot_b8);
      state = state ^ 1;
    }
    if (state != 0)
    {
      data_ptr = (void *) ((__INTPTR_TYPE__) 3);
      object_2 = (void *) ((__INTPTR_TYPE__) frame.slot_b8);
      goto label_1;
    }
  }
  else
  {
    call_ptr = (void *) FUN_0035f924(&frame.slot_ac, frame.slot_b8);
    if ((call_ptr == 0) || ((object_2 != 0) && ((call_ptr = (void *) FUN_0035f9d8(call_ptr, object_2, &frame.slot_c0), call_ptr != 0))))
    {
      data_ptr = (void *) ((__INTPTR_TYPE__) 3);
      object_2 = (void *) ((__INTPTR_TYPE__) frame.slot_b8);
      goto label_1;
    }
  }
  if (GT_LOAD_P(void, frame.slot_b4) == 0)
    goto label_5;
  aux_ptr = ((u32) ((__UINTPTR_TYPE__) data_ptr)) + GT_LOAD_P(void, frame.slot_b4);
  goto label_2;
  label_5:
  data_ptr = (void *) ((__INTPTR_TYPE__) 2);

  object_2 = 0;
  if (frame.slot_90 == 0)
  {
    return 8;
  }
  label_1:
  if ((frame.slot_80 & 1) != 0)
  {
    if (data_ptr == ((void *) ((__INTPTR_TYPE__) 2)))
    {
      return 8;
    }
    if (frame.slot_84 != 0)
    {
      GT_STORE_P(*((GT_PTR32(void) *) (value5_bytes + (-0x18))), object_2);
      *((s32 *) (value5_bytes + (-0x10))) = frame.slot_88;
      GT_STORE_P(*((GT_PTR32(void) *) (value5 + (-0xc))), (void *) GT_LOAD_P(void, frame.slot_8c));
      GT_STORE_P(*((GT_PTR32(void) *) (value5 + (-0x14))), aux_ptr);
      GT_STORE_P(*((GT_PTR32(void) *) (value5 + (-8))), (void *) GT_LOAD_P(void, frame.slot_c0));
    }
    return 6;
  }

  goto label_3;
}
