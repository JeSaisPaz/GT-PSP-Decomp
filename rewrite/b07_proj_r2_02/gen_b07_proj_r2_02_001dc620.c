/* GT PSP EBOOT 0x001dc620 - leaf helper */
#include "b07_proj_r2_02.h"
void gen_b07_proj_r2_02_001dc620(Arg0Object_f27f66 *value, u32 value2)
{
  Frame_001dc620 frame;
  s16 word;
  LocalView_b07_proj_r2_02_001dc620_tmp *object_ptr;
  LocalView_b07_proj_r2_02_001dc620_ptr *item_ptr;
  LocalView_b07_proj_r2_02_001dc620_tmp2 *node_ptr;
  if (value->s32_224 == 1)
  {
    value->s32_224 = 0;
    FUN_003304e0(gen_arru8_004f15fc);
    FUN_f34c_001a7194(value2, &value->ptr_210, ((void *) value) + 0x20c);
    FUN_f34c_001a7194(value2, ((void *) value) + 0x218, ((void *) value) + 0x214);
    FUN_f34c_001a7194(value2, ((void *) value) + 0x220, ((void *) value) + 0x21c);
    FUN_0033057c(gen_arru8_004f15fc);
    item_ptr = (void *) GT_LOAD_P(LocalView_b07_proj_r2_02_001dc620_tmp, value->ptr_210);
  }
  else
  {
    item_ptr = (void *) GT_LOAD_P(LocalView_b07_proj_r2_02_001dc620_tmp, value->ptr_210);
  }
  if (((item_ptr != 0) && ((object_ptr = (void *) GT_LOAD_FN(Vcall_001dc620_1, GT_LOAD_P(Vtable_001dc620_ptr, item_ptr->ptr_0)->ptr_28)(item_ptr), object_ptr != 0))) && (value->s32_228 != 0))
  {
    node_ptr = (void *) GT_LOAD_P(LocalView_b07_proj_r2_02_001dc620_tmp, value->ptr_210);
    object_ptr = (void *) node_ptr;
    if (node_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a379c);
      object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_02_001dc620_tmp, value->ptr_210);
    }
    word = node_ptr->s16_12;
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a379c);
    }
    frame.slot_30 = gt_fpu_cvt_s_w((s32) object_ptr->s16_14);
    frame.slot_2c[0] = gt_fpu_cvt_s_w((s32) word);
    FUN_b940_001669c4(value, 0, 0, frame.slot_2c, &frame.slot_30);
    value->u32_228 = 0;
  }
  return;
}
