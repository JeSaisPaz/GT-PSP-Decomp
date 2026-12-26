/* GT PSP EBOOT 0x0027924c - leaf helper */
#include "p3_v10_r5_up49.h"
void p3v10_p3_v10_r5_up49_0027924c(Arg0Object_cf1334 *value)
{
  Frame_0027924c frame;
  void *aux_ptr;
  LocalView_p3_v10_r5_up49_0027924c_tmp2 *object_ptr;
  s32 state;
  void *temp_ptr;
  void *call_ptr;
  call_ptr = &value->s32_18;
  if (((u32) value->s32_18) != gen_data_004f2fdc)
  {
    FUN_003304e0(gen_arru8_004fb450);
    FUN_0026572c(frame.slot_40, call_ptr);
    FUN_0026623c(call_ptr, gen_arrs32_004f2fdc);
    temp_ptr = ((void *) value) + 0x24;
    for (object_ptr = GT_LOAD_P(LocalView_p3_v10_r5_up49_0027924c_tmp2, value->ptr_2c); object_ptr != temp_ptr; object_ptr = FUN_0035b100(object_ptr))
    {
      state = object_ptr->s32_14;
      if (state == 0)
      {
        FUN_00257b7c(gen_str_004ad358);
      }
      aux_ptr = FUN_00259444(state);
      FUN_002a9700(gen_arru8_004f305c, value, aux_ptr);
      state = object_ptr->s32_14;
      if (state == 0)
      {
        FUN_00257b7c(gen_str_004ad358);
      }
      FUN_00259460(state, value);
    }

    FUN_003fc860(((void *) value) + 0x20, value->u32_28);
    GT_STORE_P(value->ptr_30 , temp_ptr);
    value->u32_34 = 0;
    GT_STORE_P(value->ptr_2c , temp_ptr);
    value->u32_28 = 0;
    FUN_b3b3_0026623c(call_ptr, frame.slot_40);
    FUN_00265d68(frame.slot_40);
    FUN_0033057c(gen_arru8_004fb450);
  }
  return;
}
