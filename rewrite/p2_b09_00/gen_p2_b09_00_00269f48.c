/* GT PSP EBOOT 0x00269f48 - leaf helper */
#include "p2_b09_00.h"
void gen_p2_b09_00_00269f48(u32 *object, Arg3Object_a7ce59 *object2, s32 value3, Arg3Object_a7ce59 *object4)
{
  Frame_00269f48 frame;
  u32 offset;
  s32 state;
  LocalView_p2_b09_00_00269f48_ptr *object_ptr;
  if (value3 == 1)
  {
    object_ptr = GT_LOAD_P(LocalView_p2_b09_00_00269f48_ptr, object4->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004ac6b8);
      state = 0;
    }
    else
    {
      (void) state;
    }
    offset = GT_LOAD_FN(Vcall_00269f48_1, GT_LOAD_P(Vtable_00269f48_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr);
    object_ptr = GT_LOAD_P(LocalView_p2_b09_00_00269f48_ptr, object2->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004ac6b8);
    }
    GT_LOAD_FN(Vcall_00269f48_2, GT_LOAD_P(Vtable_00269f48_ptr, object_ptr->ptr_0)->ptr_c)(&frame.slot_24, object_ptr);
    if (offset < (*((u32 *) (GT_LOAD_P(u8, frame.slot_24) + (-0xc)))))
    {
      if ((-1) < (*((s32 *) (GT_LOAD_P(u8, frame.slot_24) + (-4)))))
      {
        FUN_00384ff8(&frame.slot_24);
      }
      FUN_00281b1c(&frame.slot_28, *(GT_LOAD_P(u8, frame.slot_24) + offset));
      if (object != (&frame.slot_28))
      {
        FUN_00257ad8(object, frame.slot_28);
      }
      FUN_002579ec(&frame.slot_28);
      if ((GT_LOAD_P(u8, frame.slot_24) + (-0xc)) == gen_arru8_00570fd0)
      {
        return;
      }
      state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_24) + (-4), 0xffffffff);
      if (state < 1)
      {
        FUN_0038142c(GT_LOAD_P(u8, frame.slot_24) + (-0xc), frame.slot_30);
        return;
      }
      return;
    }
    if (((GT_LOAD_P(u8, frame.slot_24) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_24) + (-4), 0xffffffff), state < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_24) + (-0xc), frame.slot_30);
    }
  }
  FUN_00272aa0(&frame.slot_2c);
  if (object != (&frame.slot_2c))
  {
    FUN_00257ad8(object, frame.slot_2c);
  }
  FUN_002579ec(&frame.slot_2c);
  return;
}
