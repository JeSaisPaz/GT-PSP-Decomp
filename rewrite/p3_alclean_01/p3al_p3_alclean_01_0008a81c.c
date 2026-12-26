/* GT PSP EBOOT 0x0008a81c - leaf helper */
#include "p3_alclean_01.h"
void p3al_p3_alclean_01_0008a81c(Arg0Object_a51fc1 *object, void *value2, void *value3)
{
  Frame_0008a81c frame;
  u32 *aux_ptr;
  s32 state;
  LocalView_p3_alclean_01_0008a81c_tmp2 *object_ptr;
  s32 *temp_ptr;
  s32 offset;
  s32 delta;
  s8 *call_ptr;
  float value_f;
  float scale_f;
  aux_ptr = FUN_7faa_0009017c(GT_LOAD_P(s32, object->ptr_c));
  call_ptr = (void *) GT_LOAD_P(LocalView_p3_alclean_01_NestedView_0008a81c_2, GT_LOAD_P(LocalView_p3_alclean_01_0008a81c_tmp2, object->ptr_4)->ptr_618);
  if ((((*aux_ptr) & 0x10) != 0) || (((*aux_ptr) & 8) != 0))
  {
    ((u32 *) frame.slot_6c)[1] = -1;
    delta = 0;
    offset = 0;
    ((u32 *) frame.slot_6c)[0] = -1;
    state = FUN_1250_000d72c8(GT_LOAD_P(LocalView_p3_alclean_01_0008a81c_tmp2, object->ptr_4), value2);
    temp_ptr = (void *) frame.slot_6c;
    if (state != 0)
    {
      GT_STORE_P(((GT_PTR32(void) *) frame.slot_6c)[0], (void *) value2);
    }
    state = FUN_1250_000d72c8(GT_LOAD_P(LocalView_p3_alclean_01_0008a81c_tmp2, object->ptr_4), value3);
    if (state != 0)
    {
      GT_STORE_P(((GT_PTR32(void) *) frame.slot_6c)[1], (void *) value3);
    }
    do
    {
      state = *temp_ptr;
      if (((((-1) < state) && ((object_ptr = FUN_f2d4_000d6788(GT_LOAD_P(LocalView_p3_alclean_01_0008a81c_tmp2, object->ptr_4), state), object_ptr->s8_25 == '\0'))) && (object_ptr->s8_27 == '\0')) && ((object_ptr->s8_26 == '\0') && ((*call_ptr) != '\0')))
      {
        if (((*aux_ptr) & 8) == 0)
        {
          label_1:
          delta = delta + 1;

        }
        else
        {
          GT_STORE_P(frame.slot_50 , &object_ptr->u32_1bc);
          object_ptr = value3;
          if (offset != 0)
          {
            object_ptr = value2;
          }
          object_ptr = FUN_cbb1_000d6788(GT_LOAD_P(LocalView_p3_alclean_01_0008a81c_tmp2, object->ptr_4), object_ptr);
          ((u32 *) frame.slot_6c)[2] = object_ptr->u32_1bc;
          GT_STORE_P(frame.slot_4c , &object_ptr->u32_1bc);
          ((u32 *) frame.slot_6c)[3] = object_ptr->u32_1c0;
          frame.slot_5c = object_ptr->u32_1c4;
          frame.slot_58 = object_ptr->u32_1c8;
          FUN_003468d4((s32 *) (((u8 *) frame.slot_6c) + 8), (s32 *) (((u8 *) frame.slot_6c) + 8), GT_LOAD_P(void, frame.slot_50));
          value_f = (float) FUN_00346744((s32 *) (((u8 *) frame.slot_6c) + 8));
          if (30.0f < GenMulF(GenSqrtF(value_f), 216.0f))
          {
            value_f = (float) FUN_a96f_00346744(GT_LOAD_P(void, frame.slot_50));
            scale_f = (float) FUN_a96f_00346744(GT_LOAD_P(void, frame.slot_4c));
            if (GenSqrtF(scale_f) < GenSqrtF(value_f))
            {
              frame.slot_70[delta] = (s16) state;
              goto label_1;
            }
          }
        }
      }
      offset = offset + 1;
      temp_ptr = (s32 *) (((u8 *) temp_ptr) + 4);
    }
    while (offset != 2);
    if (0 < delta)
    {
      GT_LOAD_P(LocalView_p3_alclean_01_NestedView_0008a81c_2, GT_LOAD_P(LocalView_p3_alclean_01_0008a81c_tmp2, object->ptr_4)->ptr_618)->u32_0 = 0;
      GT_LOAD_FN(Vcall_0008a81c_1, GT_LOAD_P(Vtable_0008a81c_object, object->ptr_0)->ptr_70)(object, (LocalView_p3_alclean_01_NestedView_0008a81c_1 *) (((u8 *) GT_LOAD_P(LocalView_p3_alclean_01_0008a81c_tmp2, object->ptr_4)) + 4), frame.slot_70, delta, 0, 0);
    }
  }
  return;
}
