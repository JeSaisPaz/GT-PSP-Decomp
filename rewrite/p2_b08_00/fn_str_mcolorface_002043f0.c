/* GT PSP EBOOT 0x002043f0 - leaf helper */
#include "p2_b08_00.h"
u32 fn_str_mcolorface_002043f0(u8 *object, u32 value2, s32 value3, Arg3Object_458974 *object4)
{
  Frame_002043f0 frame;
  LocalView_p2_b08_00_002043f0_ptr *object_ptr;
  float result;
  (void) value2;
  result = GenBitsF32(0xffffffff);
  FUN_1eba_00204228(frame.slot_2c, gt_ptr_from_u32(value2));
  if (0 < value3)
  {
    object_ptr = GT_LOAD_P(LocalView_p2_b08_00_002043f0_ptr, object4->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a50b8);
    }
    result = GenBitsF32(GT_LOAD_FN(Vcall_002043f0_2, GT_LOAD_P(Vtable_002043f0_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr));
  }
  if (GT_LOAD_P(LocalView_p2_b08_00_002043f0_obj1, frame.slot_2c[0]) == 0)
  {
    FUN_00257b7c(gen_str_004a50c0);
  }
  result = GT_LOAD_FN(Vcall_002043f0_1, GT_LOAD_P(Vtable_002043f0_obj1, GT_LOAD_P(LocalView_p2_b08_00_002043f0_obj1, frame.slot_2c[0])->ptr_0)->ptr_1b0)(GT_LOAD_P(LocalView_p2_b08_00_002043f0_obj1, frame.slot_2c[0]), gt_fpu_bits(result));
  FUN_00283eec(&frame.slot_30, result);
  if (((void *) object) != (&frame.slot_30))
  {
    FUN_00257ad8(object, frame.slot_30);
  }
  FUN_002579ec(&frame.slot_30);
  return FUN_002579ec(frame.slot_2c);
}
