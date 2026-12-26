/* GT PSP EBOOT 0x0003e604 - leaf helper */
#include "p3_alclean_00.h"
u32 fn_str_mreplayinfo_0003e604(u8 *object, u32 value2, s32 value3, Arg3Object_8d5153 *object4)
{
  Frame_0003e604 frame;
  void *aux_ptr;
  void *cursor;
  s32 state;
  u32 word;
  LocalView_p3_alclean_00_0003e604_ptr *object_ptr;
  (void) value2;
  FUN_0003d8b4(frame.slot_2c, gt_ptr_from_u32(value2));
  if (frame.slot_2c[0] == 0)
  {
    FUN_00257b7c(gen_str_00498584);
  }
  aux_ptr = FUN_0003d77c(frame.slot_2c[0]);
  FUN_4202_002579ec(frame.slot_2c);
  cursor = FUN_0008ab9c(aux_ptr);
  state = FUN_0008ab74(aux_ptr);
  if (0 < value3)
  {
    object_ptr = GT_LOAD_P(LocalView_p3_alclean_00_0003e604_ptr, object4->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_00498520);
    }
    state = GT_LOAD_FN(Vcall_0003e604_1, GT_LOAD_P(Vtable_0003e604_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr);
  }
  if (state < 0)
  {
    state = 0;
  }
  word = *((u32 *) (((state * 4) + cursor) + 0x78));
  FUN_00281b1c(&frame.slot_30, (((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18));
  if (((void *) object) != (&frame.slot_30))
  {
    FUN_70d5_00257ad8(object, frame.slot_30);
  }
  return FUN_002579ec(&frame.slot_30);
}
