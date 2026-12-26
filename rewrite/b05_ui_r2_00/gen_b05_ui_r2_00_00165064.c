/* GT PSP EBOOT 0x00165064 - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_00165064(Arg0Object_fe1488 *value, Arg1Object_dcc0bc *object2)
{
  u32 word;
  LocalView_b05_ui_r2_00_00165064_tmp2 *object_ptr;
  float value_f;
  float scale_f;
  float ratio_f;
  object_ptr = GT_LOAD_P(LocalView_b05_ui_r2_00_00165064_tmp2, value->ptr_d0);
  if (object_ptr == 0)
  {
    object_ptr = FUN_00164fe4();
    GT_STORE_P(value->ptr_d0 , object_ptr);
  }
  if (((void *) (&object_ptr->f32_10)) == object2)
  {
    word = object_ptr->u32_28;
  }
  else
  {
    value_f = object2->f32_0;
    ratio_f = object2->f32_4;
    scale_f = object2->f32_8;
    object_ptr->f32_1c = object2->f32_c;
    object_ptr->f32_10 = value_f;
    object_ptr->f32_14 = ratio_f;
    object_ptr->f32_18 = scale_f;
    object_ptr = GT_LOAD_P(LocalView_b05_ui_r2_00_00165064_tmp2, value->ptr_d0);
    word = object_ptr->u32_28;
  }
  object_ptr->u32_28 = word | 2;
  return;
}
