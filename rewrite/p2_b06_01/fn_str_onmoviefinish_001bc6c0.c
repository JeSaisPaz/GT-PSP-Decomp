/* GT PSP EBOOT 0x001bc6c0 - leaf helper */
#include "p2_b06_01.h"
void fn_str_onmoviefinish_001bc6c0(Arg0Object_c8073c *value, u32 value2)
{
  Frame_001bc6c0 frame;
  u8 state;
  s32 status;
  LocalView_p2_b06_01_001bc6c0_ptr *object_ptr;
  if (value->u8_2ac == '\0')
  {
    FUN_003304e0(((void *) value) + 0x2b0);
    if (GT_LOAD_P(LocalView_p2_b06_01_001bc6c0_ptr, value->ptr_264) != 0)
    {
      GT_LOAD_FN(Vcall_001bc6c0_1, GT_LOAD_P(Vtable_001bc6c0_obj1, ((LocalView_p2_b06_01_001bc6c0_obj1 *) GT_LOAD_P(LocalView_p2_b06_01_001bc6c0_ptr, value->ptr_264))->ptr_0)->ptr_20)(((LocalView_p2_b06_01_001bc6c0_obj1 *) GT_LOAD_P(LocalView_p2_b06_01_001bc6c0_ptr, value->ptr_264)));
      object_ptr = GT_LOAD_P(LocalView_p2_b06_01_001bc6c0_ptr, value->ptr_264);
      if ((-1) < value->s32_2a8)
      {
        if (object_ptr == 0)
        {
          FUN_00257b7c(gen_str_004a1ea4);
          status = 0;
        }
        else
        {
          (void) status;
        }
        status = GT_LOAD_FN(Vcall_001bc6c0_2, GT_LOAD_P(Vtable_001bc6c0_ptr, object_ptr->ptr_0)->ptr_4c)(object_ptr);
        if (status == value->s32_2a8)
        {
          FUN_00381eb8(&frame.slot_2c, ((void *) value) + 0x268, frame.slot_4b);
          FUN_00294c1c(frame.slot_30, 0);
          FUN_00198764(frame.slot_28, value2, value, &frame.slot_2c, frame.slot_30);
          FUN_001a5324(gt_ptr_from_u32(value2), gt_u32_from_ptr(frame.slot_28));
          FUN_002579ec(frame.slot_28);
          FUN_002579ec(frame.slot_30);
          if (((GT_LOAD_P(u8, frame.slot_2c) + (-0xc)) != gen_arru8_00570fd0) && ((status = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_2c) + (-4), 0xffffffff), status < 1)))
          {
            FUN_0038142c(GT_LOAD_P(u8, frame.slot_2c) + (-0xc), &frame.slot_4e);
          }
          value->u32_2a8 = 0xffffffff;
          object_ptr = GT_LOAD_P(LocalView_p2_b06_01_001bc6c0_ptr, value->ptr_264);
        }
        else
        {
          object_ptr = GT_LOAD_P(LocalView_p2_b06_01_001bc6c0_ptr, value->ptr_264);
        }
      }
      if (object_ptr == 0)
      {
        FUN_00257b7c(gen_str_004a1ea4);
        status = 0;
      }
      else
      {
        (void) status;
      }
      status = GT_LOAD_FN(Vcall_001bc6c0_2, GT_LOAD_P(Vtable_001bc6c0_ptr, object_ptr->ptr_0)->ptr_48)(object_ptr);
      if (status == 0)
      {
        state = value->u8_242;
      }
      else
      {
        FUN_00381eb8(&frame.slot_38, gen_str_004a1f04, &frame.slot_4c);
        FUN_00294c1c(frame.slot_3c, 0);
        FUN_00198764(frame.slot_34, value2, value, &frame.slot_38, frame.slot_3c);
        FUN_001a5324(gt_ptr_from_u32(value2), gt_u32_from_ptr(frame.slot_34));
        FUN_002579ec(frame.slot_34);
        FUN_002579ec(frame.slot_3c);
        if ((GT_LOAD_P(u8, frame.slot_38) + (-0xc)) == gen_arru8_00570fd0)
        {
          state = value->u8_242;
        }
        else
        {
          status = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_38) + (-4), 0xffffffff);
          if (status < 1)
          {
            FUN_0038142c(GT_LOAD_P(u8, frame.slot_38) + (-0xc), &frame.slot_4f);
            state = value->u8_242;
          }
          else
          {
            state = value->u8_242;
          }
        }
      }
      if (state == '\0')
      {
        object_ptr = GT_LOAD_P(LocalView_p2_b06_01_001bc6c0_ptr, value->ptr_264);
        if (object_ptr == 0)
        {
          FUN_00257b7c(gen_str_004a1ea4);
          status = 0;
        }
        else
        {
          (void) status;
        }
        status = GT_LOAD_FN(Vcall_001bc6c0_2, GT_LOAD_P(Vtable_001bc6c0_ptr, object_ptr->ptr_0)->ptr_44)(object_ptr);
        if (status != 0)
        {
          FUN_00381eb8(&frame.slot_44, gen_str_004a1f14, &frame.slot_4d);
          FUN_00294c1c(frame.slot_48, 0);
          FUN_00198764(frame.slot_40, value2, value, &frame.slot_44, frame.slot_48);
          FUN_001a5324(gt_ptr_from_u32(value2), gt_u32_from_ptr(frame.slot_40));
          FUN_002579ec(frame.slot_40);
          FUN_002579ec(frame.slot_48);
          if (((GT_LOAD_P(u8, frame.slot_44) + (-0xc)) != gen_arru8_00570fd0) && ((status = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_44) + (-4), 0xffffffff), status < 1)))
          {
            FUN_0038142c(GT_LOAD_P(u8, frame.slot_44) + (-0xc), &frame.slot_50);
          }
        }
      }
    }
    FUN_0033057c(((void *) value) + 0x2b0);
  }
  return;
}
