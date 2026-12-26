/* GT PSP EBOOT 0x001fe68c - leaf helper */
#include "p2r8_b07_00.h"
void p2r8_p2r8_b07_00_001fe68c(Arg0Object_7d8157 *value, Arg1Object_9eba0d *object2)
{
  Frame_001fe68c frame;
  s32 state;
  u32 *aux_ptr;
  u32 status;
  u32 mode;
  u32 *temp_ptr;
  void *call_ptr;
  void *data_ptr;
  data_ptr = GT_LOAD_P(void, object2->voidptr_0);
  call_ptr = GT_LOAD_P(void, value->voidptr_104);
  mode = *((u32 *) (((u8 *) data_ptr) + (-0xc)));
  frame.slot_28 = mode;
  status = *((u32 *) (((u8 *) call_ptr) + (-0xc)));
  aux_ptr = &frame.slot_24;
  if (mode <= status)
  {
    aux_ptr = &frame.slot_28;
  }
  frame.slot_24 = status;
  state = FUN_a961_00332170(data_ptr, call_ptr, *aux_ptr);
  if (state == 0)
  {
    if (mode == status)
    {
      if ((*((s32 *) (((u8 *) call_ptr) + (-0xc)))) == 0)
      {
        return;
      }
      if (value->s32_108 != 0)
      {
        return;
      }
      call_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) data_ptr) + (-0xc))));
    }
    else
    {
      call_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) data_ptr) + (-0xc))));
    }
  }
  else
  {
    call_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) data_ptr) + (-0xc))));
  }
  if (call_ptr == 0)
  {
    GT_STORE_P(frame.slot_2c , (void *) gen_arru8_00570fdc);
    FUN_6c6e_003eaf60(&frame.slot_2c, &value->voidptr_104);
    temp_ptr = (void *) (GT_LOAD_P(u8, frame.slot_2c) + (-0xc));
    if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_2c), gen_arru32_00570fd0))
    {
      FUN_0038142c(temp_ptr, frame.slot_30);
    }
  }
  else
  {
    FUN_6c6e_003815e0(&value->voidptr_104, object2);
  }
  FUN_001fe110(value, 1);
  return;
}
