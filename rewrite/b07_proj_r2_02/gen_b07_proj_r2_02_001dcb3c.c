/* GT PSP EBOOT 0x001dcb3c - leaf helper */
#include "b07_proj_r2_02.h"
void gen_b07_proj_r2_02_001dcb3c(Arg0Object_ccd953 *value, Arg1Object_49b034 *object2, s32 value3)
{
  Frame_001dcb3c frame;
  LocalView_b07_proj_r2_02_001dcb3c_tmp *object_ptr;
  void *aux_ptr;
  LocalView_b07_proj_r2_02_001dcb3c_ptr *item_ptr;
  u32 word;
  FnPtr_001dcb3c_ptr2 data_word;
  if (value3 != 0)
  {
    if (FUN_00202ec8(value) == 1u)
    {
      data_word = GT_LOAD_FN(FnPtr_001dcb3c_ptr2, GT_LOAD_P(Vtable_001dcb3c_object2, object2->ptr_0)->ptr_108);
      aux_ptr = FUN_00202e94(value, 0);
      (*data_word)(object2, aux_ptr);
      if ((((value->u32_1a0 & 0x20) != 0) || ((value->u32_1b0 & 0x40) == 0)) || (1.1920929e-07f <= GenAbsF(value->f32_11c)))
      {
        FUN_001dc768(0, 0, value, object2, value3, 0, (value->u32_1a0 & 0xff) >> 6);
      }
      else
      {
        object_ptr = FUN_cbb1_001a4b20(object2, object2);
        if (GenAbsF(object_ptr->f32_4) < 1.1920929e-07f)
        {
          if (GenAbsF(object_ptr->f32_c) < 1.1920929e-07f)
          {
            FUN_001dc2c4(value, object2, value3, (value->u32_1a0 & 0xff) >> 6);
            return;
          }
          word = value->u32_1a0;
        }
        else
        {
          word = value->u32_1a0;
        }
        FUN_001dc768(0, 0, value, object2, value3, 0, (word & 0xff) >> 6);
      }
    }
    else
    {
      if (FUN_00202ec8(value) == 4u)
      {
        frame.slot_70[3] = 0x3f800000;
        item_ptr = (void *) frame.slot_70;
        while (1)
        {
          item_ptr->u32_8 = 0x3f800000;
          item_ptr->u32_4 = 0x3f800000;
          item_ptr->u32_0 = 0x3f800000;
          if ((((void *) item_ptr) + 0x10) == (frame.slot_40 + 0x10))
            break;
          item_ptr->u32_1c = 0x3f800000;
          item_ptr = ((void *) item_ptr) + 0x10;
        }

        aux_ptr = FUN_00202e94(value, 0);
        FUN_3978_001601c4(frame.slot_70, aux_ptr);
        aux_ptr = FUN_00202e94(value, 1);
        FUN_0043_001601c4(frame.slot_60, aux_ptr);
        aux_ptr = FUN_00202e94(value, 2);
        FUN_0043_001601c4(frame.slot_50, aux_ptr);
        aux_ptr = FUN_00202e94(value, 3);
        FUN_0043_001601c4(frame.slot_40, aux_ptr);
        FUN_dce3_001dc768(0, 0, value, object2, value3, frame.slot_70, (value->u32_1a0 & 0xff) >> 6);
      }
    }
  }
  return;
}
