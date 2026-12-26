/* GT PSP EBOOT 0x0026a974 - leaf helper */
#include "p2_b09_00.h"
void fn_str_basic_string_substr_0026a974(u32 *object, Arg1Object_5ca0d2 *object2)
{
  Frame_0026a974 frame;
  u32 offset;
  s32 delta;
  LocalView_p2_b09_00_0026a974_ptr *object_ptr;
  object_ptr = GT_LOAD_P(LocalView_p2_b09_00_0026a974_ptr, object2->ptr_0);
  if (object_ptr == 0)
  {
    FUN_00257b7c(gen_str_004ac6b8);
  }
  GT_LOAD_FN(Vcall_0026a974_1, GT_LOAD_P(Vtable_0026a974_ptr, object_ptr->ptr_0)->ptr_c)(&frame.slot_30, object_ptr);
  offset = FUN_00420530(&frame.slot_30, gen_arru8_004ac7c0, 0, 1);
  if (offset == 0xffffffff)
  {
    FUN_00381eb8(&frame.slot_38, gen_arru8_0048addc, &frame.slot_3d);
    FUN_002692d4(&frame.slot_34, &frame.slot_38);
    if (object != (&frame.slot_34))
    {
      FUN_00257ad8(object, frame.slot_34);
    }
    FUN_002579ec(&frame.slot_34);
    if (((GT_LOAD_P(u8, frame.slot_38) + (-0xc)) != gen_arru8_00570fd0) && ((delta = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_38) + (-4), 0xffffffff), delta < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_38) + (-0xc), &frame.slot_3e);
    }
  }
  else
  {
    delta = FUN_004206e4(&frame.slot_30, gen_arru8_004ac7c0, 0xffffffff, 1);
    if ((*((u32 *) (GT_LOAD_P(u8, frame.slot_30) + (-0xc)))) < offset)
    {
      FUN_00356edc(gen_str_004ac7a8);
    }
    fn_str_basic_string_basic_string_7570_0038996c(frame.slot_2c, &frame.slot_30, offset, (delta - offset) + 1);
    FUN_002692d4(&frame.slot_3c, frame.slot_2c);
    if (object != (&frame.slot_3c))
    {
      FUN_00257ad8(object, frame.slot_3c);
    }
    FUN_002579ec(&frame.slot_3c);
    if (((GT_LOAD_P(u8, frame.slot_2c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((delta = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_2c[0]) + (-4), 0xffffffff), delta < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_2c[0]) + (-0xc), &frame.slot_3f);
    }
  }
  if (((GT_LOAD_P(u8, frame.slot_30) + (-0xc)) != gen_arru8_00570fd0) && ((delta = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_30) + (-4), 0xffffffff), delta < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_30) + (-0xc), &frame.slot_40);
  }
  return;
}
