/* GT PSP EBOOT 0x002d1098 - leaf helper */
#include "p2_b11_00.h"
void gen_p2_b11_00_002d1098(Arg0Object_9266ff *value, Arg1Object_18db60 *object2)
{
  u32 *aux_ptr;
  u32 result;
  u32 word;
  u32 data_word;
  LocalView_p2_b11_00_002d1098_ptr2 *object_ptr;
  u32 *temp_ptr;
  LocalView_p2_b11_00_002d1098_ptr4 *item_ptr;
  s32 offset;
  s32 state;
  if (value->s32_4 == 0)
  {
    gen_fdata_0053c570 = object2->f32_4;
    gen_data_0053c574 = object2->u32_8;
    gen_fdata_0053c578 = object2->f32_c;
    gen_fdata_0053c57c = object2->f32_10;
    gen_data_0053c56c = object2->u32_0;
    FUN_002b5cb0();
    result = 0;
    switch (object2->u32_0)
    {
      case 0:
        result = 5;
        break;

      case 1:

      case 3:
        result = 0;
        break;

      case 2:
        result = 1;
        break;

      case 4:
        result = 2;
        break;

      case 5:
        result = 3;
        break;

      case 6:
        result = 4;
        break;

      case 7:
        result = 6;
        break;

      case 8:
        FUN_002ebc74(0, 1, gt_fpu_trunc_w(GenMulF((float) object2->f32_10, 128.0f)));
        result = 7;
        break;

      case 9:
        FUN_002ebc74(0, 0, gt_fpu_trunc_w(GenMulF((float) object2->f32_c, 128.0f)));
        result = 8;
        break;

      case 10:
        result = 9;

    }

    FUN_002ebb40(0, result);
    FUN_002ebc14(0, gt_fpu_trunc_w(GenMulF((float) object2->f32_4, 128.0f)), gt_fpu_trunc_w(GenMulF((float) object2->f32_4, 128.0f)));
    FUN_002b5cfc();
    return;
  }
  if (value->s32_4 == 1)
  {
    temp_ptr = (void *) object2;
    aux_ptr = gen_arru32_0053c4e4;
    do
    {
      item_ptr = (void *) aux_ptr;
      object_ptr = (void *) temp_ptr;
      result = object_ptr->u32_4;
      word = object_ptr->u32_8;
      data_word = object_ptr->u32_c;
      item_ptr->u32_0 = object_ptr->u32_0;
      temp_ptr = ((void *) object_ptr) + 0x10;
      item_ptr->u32_4 = result;
      item_ptr->u32_8 = word;
      item_ptr->u32_c = data_word;
      aux_ptr = &item_ptr->u32_10;
    }
    while (((void *) temp_ptr) != (((void *) object2) + 0x80));
    result = *temp_ptr;
    item_ptr->u32_14 = object_ptr->u32_14;
    item_ptr->u32_10 = result;
    offset = 0;
    do
    {
      state = offset + 1;
      FUN_002d05c4(gt_fpu_cvt_s_w((s32) object2->u32_8), object2->f32_10, gen_arru8_004fbe40, offset, gt_fpu_bits(object2->f32_4) == 1);
      object2 = ((void *) object2) + 0x44;
      offset = state;
    }
    while (state != 2);
  }
  return;
}
