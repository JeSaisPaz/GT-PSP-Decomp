/* GT PSP EBOOT 0x003d08fc - leaf helper */
#include "p2r4_b15_00.h"
void gen_p2r4_b15_00_003d08fc(Arg0Object_c0a6c5 *value, void *value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, float fvalue8)
{
  Frame_003d08fc frame;
  void *aux_ptr;
  u32 result;
  s32 state;
  u32 call_result;
  LocalView_p2r4_b15_00_003d08fc_ptr *object_ptr;
  s32 offset;
  s32 delta;
  LocalView_p2r4_b15_00_003d08fc_tmp7 *item_ptr;
  s32 status;
  float value_f;
  if (value->s32_10 == 3)
  {
    FUN_002ee978(value->f32_18, value2, value);
  }
  else
    if (value->s32_10 == 2)
  {
    aux_ptr = FUN_003cee04(frame.slot_4c, value2, 0);
    object_ptr = GT_LOAD_P(LocalView_p2r4_b15_00_003d08fc_ptr, value->ptr_4);
    result = FUN_003ceddc(value2, (s32) value->s8_14);
    offset = value->s32_c;
    item_ptr = GT_LOAD_P(LocalView_p2r4_b15_00_003d08fc_tmp7, object_ptr->ptr_0);
    if (offset < 0)
    {
      offset = item_ptr->s32_30;
      status = offset + (((u32) item_ptr->u16_10) * 0x30);
      delta = 0;
      for (; offset != status; offset = offset + 0x30)
      {
        state = FUN_001023a8(item_ptr, result, delta);
        if (state != 0)
        {
          frame.slot_50 = delta;
          call_result = FUN_003ceeb4(value, &frame.slot_50);
          value_f = FUN_6761_00102304(aux_ptr, offset + 4);
          FUN_e79e_002ee978(value_f, value2, call_result);
        }
        delta = delta + 1;
      }

    }
    else
    {
      delta = FUN_001023a8(item_ptr, result, offset);
      if (delta != 0)
      {
        aux_ptr = gt_ptr_from_u32(gt_fpu_bits(FUN_0c8a_00102304(aux_ptr, (void *) ((((u8 *) GT_LOAD_P(void, item_ptr->voidptr_30)) + (offset * 0x30)) + 4))));
        FUN_e4c3_002ee978(gt_fpu_from_bits(gt_u32_from_ptr(aux_ptr)), value2, value);
      }
    }
  }
  else
  {
    FUN_af41_002ee13c(value, value2, value3, value4, value5, fvalue6, fvalue7, fvalue8);
  }
  return;
}
