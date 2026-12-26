/* GT PSP EBOOT 0x0021517c - leaf helper */
#include "p2r2_b08_00.h"
void *fn_str_nodevalue_0021517c(void *value, Arg1Object_6dbca2 *value2)
{
  Frame_0021517c frame;
  void *aux_ptr;
  LocalView_p2r2_b08_00_0021517c_ptr *object_ptr;
  s32 state;
  u32 result;
  void *temp_ptr;
  FUN_002a75dc(frame.slot_28);
  FUN_002a7a8c(frame.slot_28, gen_str_004a5cb0);
  aux_ptr = FUN_00259454(value2);
  result = FUN_002a7a8c(frame.slot_28, aux_ptr);
  FUN_0ed3_002a7a8c(result, gen_arru8_004a5cbc);
  object_ptr = GT_LOAD_P(LocalView_p2r2_b08_00_0021517c_ptr, value2->ptr_14);
  if (object_ptr == 0)
  {
    FUN_002a7a8c(frame.slot_28, gen_str_004a5cc0);
  }
  else
  {
    GT_LOAD_FN(Vcall_0021517c_1, GT_LOAD_P(Vtable_0021517c_ptr, object_ptr->ptr_0)->ptr_c)(&frame.slot_2c, object_ptr);
    FUN_002a7710(frame.slot_28, &frame.slot_2c);
    if ((GT_LOAD_P(u8, frame.slot_2c) + (-0xc)) != gen_arru8_00570fd0)
    {
      state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_2c) + (-4), 0xffffffff);
      if (state < 1)
      {
        FUN_0038142c(GT_LOAD_P(u8, frame.slot_2c) + (-0xc), frame.slot_2f);
      }
    }
  }
  FUN_002a7a8c(frame.slot_28, gen_arru8_004a5cc8);
  temp_ptr = FUN_002a7540(frame.slot_28);
  FUN_e187_00384f44(value, temp_ptr);
  if (((GT_LOAD_P(u8, frame.slot_28[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_28[0]) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_28[0]) + (-0xc), &frame.slot_30);
  }
  return value;
}
