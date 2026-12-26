/* GT PSP EBOOT 0x003d0724 - leaf helper */
#include "p2r4_b15_00.h"
#include "../include/gt_fpu.h"
void gen_p2r4_b15_00_003d0724(Arg0Object_14419a *value, void *value2)
{
  Frame_003d0724 frame;
  u8 result;
  float value_f;
  u32 scene_index;
  s32 state;
  u32 call_result;
  LocalView_p2r4_b15_00_003d0724_ptr *object_ptr;
  s32 offset;
  s32 delta;
  LocalView_p2r4_b15_00_003d0724_tmp6 *item_ptr;
  s32 status;
  float scale_f;
  scene_index = (u32) FUN_003cedc4(value2, (s32) value->s8_14);
  if (value->s32_10 == 1)
  {
    object_ptr = FUN_002ee96c(value2);
    FUN_003cf210(object_ptr, GT_LOAD_P(void, object_ptr->voidptr_0), GT_LOAD_P(u32, object_ptr->ptr_4));
    frame.slot_40 = FUN_9d07_003cee5c(frame.slot_5c, value2, 0);
    offset = value->s32_c;
    item_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r4_b15_00_003d0724_ptr, value->ptr_4)->voidptr_0);
    if (offset < 0)
    {
      offset = item_ptr->s32_30;
      status = offset + (((u32) item_ptr->u16_10) * 0x30);
      delta = 0;
      for (; offset != status; offset = offset + 0x30)
      {
        state = FUN_001023a8(item_ptr, scene_index, delta);
        if (state != 0)
        {
          frame.slot_60 = delta;
          call_result = FUN_003ceeb4(value, &frame.slot_60);
          scale_f = FUN_cf73_fixb52544_00102304(frame.slot_40, offset + 4);
          FUN_5b02_002ed0c4(scale_f, object_ptr, call_result);
        }
        delta = delta + 1;
      }

    }
    else
    {
      delta = FUN_001023a8(item_ptr, scene_index, offset);
      if (delta != 0)
      {
        value_f = FUN_c4ea_fixbafd7a_00102304(frame.slot_40, (void *) ((((u8 *) GT_LOAD_P(void, item_ptr->voidptr_30)) + (offset * 0x30)) + 4));
        FUN_002ed0c4(value_f, object_ptr, value);
      }
    }
    FUN_002ed124(object_ptr);
    result = FUN_002ee9c4(value2);
    FUN_002ed068(object_ptr, value2, result ^ 1);
  }
  else
  {
    object_ptr = GT_LOAD_P(LocalView_p2r4_b15_00_003d0724_ptr, value->ptr_4);
    if (value->s32_c < 0)
    {
      FUN_002f60f0(object_ptr->u32_0, object_ptr, scene_index);
    }
    else
    {
      FUN_1967_002f6170(object_ptr->u32_0, value->s32_c, object_ptr, scene_index);
    }
  }
  return;
}
