/* GT PSP EBOOT 0x002044d4 - leaf helper */
#include "p2_b08_00.h"
u32 fn_str_mcolorface_002044d4(u8 *object, u32 value2, s32 value3, Arg3Object_6f78e1 *object4)
{
  Frame_002044d4 frame;
  LocalView_p2_b08_00_002044d4_ptr *object_ptr;
  u32 result;
  (void) value2;
  result = 0xffffffff;
  FUN_1eba_00204228(frame.slot_2c, gt_ptr_from_u32(value2));
  if (0 < value3)
  {
    object_ptr = GT_LOAD_P(LocalView_p2_b08_00_002044d4_ptr, object4->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a50b8);
    }
    result = GT_LOAD_FN(Vcall_002044d4_1, GT_LOAD_P(Vtable_002044d4_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr);
  }
  if (frame.slot_2c[0] == 0)
  {
    FUN_00257b7c(gen_str_004a50c0);
  }
  result = FUN_2dd3_00202e94(frame.slot_2c[0], result);
  FUN_002002f4(&frame.slot_30, result);
  if (((void *) object) != (&frame.slot_30))
  {
    FUN_00257ad8(object, frame.slot_30);
  }
  FUN_002579ec(&frame.slot_30);
  return FUN_4202_002579ec(frame.slot_2c);
}
