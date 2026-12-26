/* GT PSP EBOOT 0x0028e8e8 - leaf helper */
#include "p2_b10_00.h"
u32 gen_p2_b10_00_0028e8e8(Arg0Object_291106 *object, u32 value2, u32 value3, u32 value4)
{
  Frame_0028e8e8 frame;
  void *aux_ptr;
  Vtable_0028e8e8_object *object_ptr;
  (void) value2;
  FUN_0028e548(&frame.slot_2c, gt_ptr_from_u32(value2));
  if (frame.slot_2c == 0)
  {
    FUN_70d5_00257b7c(gen_str_004adfb0, 0);
  }
  FUN_0028e3f4(&frame.slot_30, frame.slot_2c);
  if (((void *) object) != (&frame.slot_30))
  {
    FUN_00257ad8(object, frame.slot_30);
  }
  FUN_4202_002579ec(&frame.slot_30);
  FUN_00272aa0(&frame.slot_28);
  aux_ptr = (void *) GT_LOAD_P(Vtable_0028e8e8_object, object->ptr_0);
  if (aux_ptr == 0)
  {
    FUN_00257b7c(gen_str_004adf74);
  }
  FUN_002734b0(aux_ptr, &frame.slot_28, gen_arru8_004f2f24);
  if (GT_LOAD_P(Arg0Object_291106, frame.slot_28) != 0)
  {
    FUN_00272aa0(frame.slot_24);
    if (GT_LOAD_P(Arg0Object_291106, frame.slot_28) == 0)
    {
      FUN_00257b7c(gen_str_004adf74);
      aux_ptr = 0;
    }
    else
    {
      object_ptr = (void *) GT_LOAD_P(Vtable_0028e8e8_object, GT_LOAD_P(Arg0Object_291106, frame.slot_28)->ptr_0);
    }
    GT_LOAD_FN(Vcall_0028e8e8_1, object_ptr->ptr_cc)(GT_LOAD_P(Arg0Object_291106, frame.slot_28), frame.slot_24, value3, value4);
    FUN_002579ec(frame.slot_24);
  }
  FUN_002579ec(&frame.slot_28);
  return FUN_4202_002579ec(&frame.slot_2c);
}
