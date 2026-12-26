/* GT PSP EBOOT 0x00200e84 - leaf helper */
#include "p2_b08_00.h"
u32 gen_p2_b08_00_00200e84(Arg0Object_7f5331 *value, u32 value2)
{
  Frame_00200e84 frame;
  LocalView_p2_b08_00_00200e84_ptr *object_ptr;
  u32 result;
  fn_str_oneffectend_e9bb_0020bec8(value, value2);
  FUN_00259438(&frame.slot_3c);
  object_ptr = FUN_91c7_0020b8c8(value);
  result = GT_LOAD_FN(Vcall_00200e84_1, GT_LOAD_P(Vtable_00200e84_ptr, object_ptr->ptr_0)->ptr_24)(object_ptr);
  FUN_00272724(frame.slot_38, ((void *) value) + 0x78);
  FUN_00279a34(frame.slot_40, result, &frame.slot_3c, frame.slot_38);
  FUN_002579ec(frame.slot_40);
  FUN_00271a88(frame.slot_38);
  if (GT_LOAD_P(LocalView_p2_b08_00_00200e84_obj1, frame.slot_3c) != 0)
  {
    result = GT_LOAD_FN(Vcall_00200e84_1, GT_LOAD_P(Vtable_00200e84_obj1, GT_LOAD_P(LocalView_p2_b08_00_00200e84_obj1, frame.slot_3c)->ptr_0)->ptr_24)(GT_LOAD_P(LocalView_p2_b08_00_00200e84_obj1, frame.slot_3c));
    value->u32_b4 = result;
  }
  return FUN_002579ec(&frame.slot_3c);
}
