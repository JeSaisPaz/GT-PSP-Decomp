/* GT PSP EBOOT 0x001ef7ac - leaf helper */
#include "b07_proj_03.h"
void gen_b07_proj_03_001ef7ac(Arg1Object_e7f829 *value, Arg1Object_e7f829 *value2)
{
  u8 *value_bytes = (u8 *) value;
  Frame_001ef7ac frame;
  float value_f;
  thunk_FUN_d970_00257ab8(&frame.slot_24, gen_arrs32_004f2ed8);
  if ((((void *) value) + 0x24c) != (&frame.slot_24))
  {
    FUN_70d5_00257ad8(((void *) value) + 0x24c, frame.slot_24);
  }
  FUN_002579ec(&frame.slot_24);
  thunk_FUN_d970_00257ab8(&frame.slot_28, gen_arrs32_004f2ed8);
  if ((((void *) value) + 0x250) != (&frame.slot_28))
  {
    FUN_70d5_00257ad8(((void *) value) + 0x250, frame.slot_28);
  }
  FUN_002579ec(&frame.slot_28);
  thunk_FUN_d970_00257ab8(&frame.slot_2c, gen_arrs32_004f2ed8);
  if ((((void *) value) + 0x254) != (&frame.slot_2c))
  {
    FUN_70d5_00257ad8(((void *) value) + 0x254, frame.slot_2c);
  }
  FUN_002579ec(&frame.slot_2c);
  thunk_FUN_d970_00257ab8(&frame.slot_30, gen_arrs32_004f2ed8);
  if (((void *) (value_bytes + 600)) != (&frame.slot_30))
  {
    FUN_70d5_00257ad8((Arg1Object_e7f829 *) (value_bytes + 600), frame.slot_30);
  }
  FUN_002579ec(&frame.slot_30);
  thunk_FUN_d970_00257ab8(&frame.slot_34, gen_arrs32_004f2ed8);
  if (((void *) (value_bytes + 0x25c)) != (&frame.slot_34))
  {
    FUN_70d5_00257ad8((Arg1Object_e7f829 *) (value_bytes + 0x25c), frame.slot_34);
  }
  FUN_002579ec(&frame.slot_34);
  thunk_FUN_d970_00257ab8(&frame.slot_38, gen_arrs32_004f2ed8);
  if (((void *) (value_bytes + 0x260)) != (&frame.slot_38))
  {
    FUN_70d5_00257ad8((Arg1Object_e7f829 *) (value_bytes + 0x260), frame.slot_38);
  }
  FUN_002579ec(&frame.slot_38);
  thunk_FUN_d970_00257ab8(&frame.slot_3c, gen_arrs32_004f2ed8);
  if (((void *) (value_bytes + 0x264)) != (&frame.slot_3c))
  {
    FUN_70d5_00257ad8((Arg1Object_e7f829 *) (value_bytes + 0x264), frame.slot_3c);
  }
  FUN_002579ec(&frame.slot_3c);
  thunk_FUN_d970_00257ab8(&frame.slot_40, gen_arrs32_004f2ed8);
  if (((void *) (value_bytes + 0x268)) != (&frame.slot_40))
  {
    FUN_70d5_00257ad8((Arg1Object_e7f829 *) (value_bytes + 0x268), frame.slot_40);
  }
  FUN_002579ec(&frame.slot_40);
  FUN_001ddf4c(value, value2);
  if (value2 != 0)
  {
    FUN_6c6e_003815e0((Arg1Object_e7f829 *) (value_bytes + 0x22c), (Arg1Object_e7f829 *) (((u8 *) value2) + 0x22c));
    FUN_6c6e_003815e0(((Arg1Object_e7f829 *) ((void *) value + 0x230)), ((Arg1Object_e7f829 *) ((void *) value2 + 0x230)));
    FUN_6c6e_003815e0(((Arg1Object_e7f829 *) ((void *) value + 0x234)), ((Arg1Object_e7f829 *) ((void *) value2 + 0x234)));
    FUN_6c6e_003815e0(((Arg1Object_e7f829 *) ((void *) value + 0x238)), ((Arg1Object_e7f829 *) ((void *) value2 + 0x238)));
    FUN_6c6e_003815e0(((Arg1Object_e7f829 *) ((void *) value + 0x23c)), ((Arg1Object_e7f829 *) ((void *) value2 + 0x23c)));
    FUN_6c6e_003815e0(((Arg1Object_e7f829 *) ((void *) value + 0x240)), ((Arg1Object_e7f829 *) ((void *) value2 + 0x240)));
    FUN_6c6e_003815e0(((Arg1Object_e7f829 *) ((void *) value + 0x244)), ((Arg1Object_e7f829 *) ((void *) value2 + 0x244)));
    FUN_6c6e_003815e0(((Arg1Object_e7f829 *) ((void *) value + 0x248)), ((Arg1Object_e7f829 *) ((void *) value2 + 0x248)));
    value_f = value2->f32_26c;
    value->f32_270 = value2->f32_270;
    value->f32_26c = value_f;
  }
  return;
}
