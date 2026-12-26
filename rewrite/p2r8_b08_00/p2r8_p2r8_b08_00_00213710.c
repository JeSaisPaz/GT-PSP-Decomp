/* GT PSP EBOOT 0x00213710 - leaf helper */
#include "p2r8_b08_00.h"
void p2r8_p2r8_b08_00_00213710(void *value, s32 value2)
{
  Frame_00213710 frame;
  void *aux_ptr;
  LocalView_p2r8_b08_00_00213710_tmp2 *object_ptr;
  s32 state;
  FUN_003304e0(gen_arru8_004f2250);
  aux_ptr = FUN_00213698();
  FUN_422e_00384f44(&frame.slot_2c, value);
  frame.slot_28 = value2;
  if (value2 != 0)
  {
    FUN_a7cb_00257a08(value2);
  }
  object_ptr = FUN_00257c20(0x10, 4);
  if ((((void *) object_ptr) + 8) != 0)
  {
    FUN_00384f44(((void *) object_ptr) + 8, &frame.slot_2c);
    object_ptr->s32_c = frame.slot_28;
    if (frame.slot_28 != 0)
    {
      FUN_af41_00257a08((void *) ((__INTPTR_TYPE__) frame.slot_28));
    }
  }
  FUN_6c6e_00358078(object_ptr, aux_ptr);
  if (frame.slot_28 != 0)
  {
    FUN_af41_00257930((void *) ((__INTPTR_TYPE__) frame.slot_28));
  }
  if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_2c), gen_arru8_00570fd0))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_2c) + (-0xc), frame.slot_30);
  }
  FUN_0033057c(gen_arru8_004f2250);
  return;
}
