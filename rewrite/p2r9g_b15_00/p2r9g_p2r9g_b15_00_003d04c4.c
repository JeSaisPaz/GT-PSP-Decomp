/* GT PSP EBOOT 0x003d04c4 - leaf helper */
#include "p2r9g_b15_00.h"
void p2r9g_p2r9g_b15_00_003d04c4(Arg0Object_9f2b00 *value, void *value2)
{
  Frame_003d04c4 frame;
  void *aux_ptr;
  u32 result;
  s32 state;
  void *temp_ptr;
  void *call_ptr;
  LocalView_p2r9g_b15_00_003d04c4_ptr *object_ptr;
  s32 call_result;
  LocalView_p2r9g_b15_00_003d04c4_tmp7 *item_ptr;
  u8 *data_ptr;
  data_ptr = ((void *) value) + 0xc;
  FUN_00105b30(data_ptr, value2);
  if (value->s32_20 == 3)
  {
    FUN_002ee978(value->f32_28, value2, value);
  }
  else
    if (value->s32_20 == 2)
  {
    aux_ptr = (void *) FUN_003cee04(frame.slot_80, value2, 0);
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d04c4_ptr, value->ptr_4);
    result = FUN_003ceddc(value2, (s32) value->s8_24);
    state = FUN_001059a0(data_ptr);
    if (state != 0)
    {
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d04c4_tmp7, object_ptr->ptr_0);
      if (state == 1)
      {
        call_result = FUN_3b73_001059fc(data_ptr, 0);
        aux_ptr = (void *) gt_ptr_from_u32(gt_fpu_bits(FUN_0c8a_00102304(aux_ptr, (void *) ((((u8 *) GT_LOAD_P(void, item_ptr->voidptr_30)) + (call_result * 0x30)) + 4))));
        FUN_e4c3_002ee978(gt_fpu_from_bits(gt_u32_from_ptr(aux_ptr)), value2, value);
      }
      else
      {
        temp_ptr = (void *) FUN_edc6_00105a28(gt_u32_from_ptr(data_ptr), 0);
        call_ptr = (void *) FUN_00105a38((s32) gt_u32_from_ptr(data_ptr));
        GT_STORE_P(frame.slot_70 , (void *) value2);
        GT_STORE_P(frame.slot_6c , (void *) value);
        frame.slot_68 = result;
        GT_STORE_P(frame.slot_64 , (void *) item_ptr);
        frame.slot_60 = (u32) ((__UINTPTR_TYPE__) aux_ptr);
        FUN_003cf2f8(frame.slot_40, temp_ptr, call_ptr, &frame.slot_70);
      }
    }
  }
  else
  {
    FUN_002ee13c(value, value2, 0, 0, 0, 0.0f, 0.0f, 0.0f);
  }
  return;
}
