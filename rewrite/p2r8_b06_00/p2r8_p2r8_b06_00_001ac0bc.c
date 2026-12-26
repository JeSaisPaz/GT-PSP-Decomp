/* GT PSP EBOOT 0x001ac0bc - leaf helper */
#include "p2r8_b06_00.h"
void p2r8_p2r8_b06_00_001ac0bc(Arg0Object_4a082b *value)
{
  Frame_001ac0bc frame;
  LocalView_p2r8_b06_00_001ac0bc_tmp *object_ptr;
  LocalView_p2r8_b06_00_001ac0bc_tmp *item_ptr;
  void *aux_ptr;
  void *temp_ptr;
  u32 result;
  s32 state;
  state = FUN_0033053c(gen_arru8_004f0a04);
  if (state == 0)
  {
    return;
  }
  object_ptr = FUN_001a648c(value);
  if (object_ptr != 0)
  {
    FUN_00257a08(object_ptr);
  }
  item_ptr = FUN_001a7068(value);
  if (item_ptr != 0)
  {
    FUN_00257a08(item_ptr);
  }
  temp_ptr = 0;
  if ((object_ptr != 0) && ((temp_ptr = object_ptr, object_ptr->s32_4 == 0)))
  {
    temp_ptr = 0;
  }
  aux_ptr = 0;
  if ((item_ptr != 0) && ((aux_ptr = item_ptr, item_ptr->s32_4 == 0)))
  {
    aux_ptr = 0;
  }
  if (temp_ptr != aux_ptr)
  {
    if ((object_ptr != 0) && (object_ptr->s32_4 != 0))
    {
      result = value->u32_14;
      temp_ptr = object_ptr;
      if (object_ptr->s32_4 == 0)
      {
        temp_ptr = 0;
      }
      FUN_001f1948(frame.slot_2c, value, temp_ptr);
      FUN_3d38_0017383c(result, frame.slot_2c);
      FUN_002579ec(frame.slot_2c);
    }
    temp_ptr = 0;
    if ((item_ptr != 0) && ((temp_ptr = item_ptr, item_ptr->s32_4 == 0)))
    {
      temp_ptr = 0;
    }
    FUN_001ac044(value, temp_ptr);
    if (item_ptr == 0)
      goto label_1;
    if (item_ptr->s32_4 != 0)
    {
      result = value->u32_14;
      temp_ptr = item_ptr;
      if (item_ptr->s32_4 == 0)
      {
        temp_ptr = 0;
      }
      FUN_001f1f9c(frame.slot_30, value, temp_ptr);
      FUN_3d38_0017383c(result, frame.slot_30);
      FUN_002579ec(frame.slot_30);
    }
  }
  if (item_ptr != 0)
  {
    FUN_00257930(item_ptr);
  }
  label_1:
  if (object_ptr != 0)
  {
    FUN_00257930(object_ptr);
  }

  FUN_0033057c(gen_arru8_004f0a04);
  return;
}
