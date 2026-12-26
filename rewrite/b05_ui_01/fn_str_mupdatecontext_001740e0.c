/* GT PSP EBOOT 0x001740e0 - leaf helper */
#include "b05_ui_01.h"
void fn_str_mupdatecontext_001740e0(u32 value, u32 value2, s32 value3, Arg3Object_b0e1bb *value4)
{
  Frame_001740e0 frame;
  u32 result;
  s32 word;
  LocalView_b05_ui_01_001740e0_ptr *object_ptr;
  u32 call_result;
  u32 out_value;
  (void) value;
  (void) value2;
  if (0 < value3)
  {
    FUN_00174000(&frame.slot_40, gt_ptr_from_u32(value2));
    FUN_00268410(&frame.slot_3c, value4);
    FUN_0031c920(frame.slot_38, gen_arru8_00487dac);
    if (frame.slot_3c == 0)
    {
      FUN_00257b7c(gen_str_0049ef8c);
    }
    result = FUN_e041_00267ffc(frame.slot_3c);
    result = FUN_0031ca54(frame.slot_38, result, 0);
    call_result = 0x3f800000;
    out_value = 0;
    if (1 < value3)
    {
      object_ptr = GT_LOAD_P(LocalView_b05_ui_01_001740e0_ptr, value4->ptr_4);
      if (object_ptr == 0)
      {
        FUN_00257b7c(gen_str_0049ef84);
        word = 0;
      }
      else
      {
        (void) word;
      }
      out_value = 0;
      call_result = gt_fpu_bits(GT_LOAD_FN(Vcall_001740e0_1, GT_LOAD_P(Vtable_001740e0_ptr, object_ptr->ptr_0)->ptr_54)(object_ptr));
      if (2 < value3)
      {
        object_ptr = GT_LOAD_P(LocalView_b05_ui_01_001740e0_ptr, value4->ptr_8);
        if (object_ptr == 0)
        {
          FUN_00257b7c(gen_str_0049ef84);
          word = 0;
        }
        else
        {
          (void) word;
        }
        out_value = gt_fpu_bits(GT_LOAD_FN(Vcall_001740e0_1, GT_LOAD_P(Vtable_001740e0_ptr, object_ptr->ptr_0)->ptr_54)(object_ptr));
      }
    }
    if (frame.slot_40 == 0)
    {
      FUN_650c_00257b7c(gen_str_0049ef94);
    }
    FUN_001732c0(gt_fpu_from_bits(call_result), gt_fpu_from_bits(out_value), frame.slot_40, result);
    FUN_4202_002579ec(&frame.slot_3c);
    FUN_4202_002579ec(&frame.slot_40);
  }
  return;
}
