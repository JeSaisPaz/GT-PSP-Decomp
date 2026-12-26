/* GT PSP EBOOT 0x0017b89c - leaf helper */
#include "p2r8_b05_00.h"
void p2r8_p2r8_b05_00_0017b89c(Arg0Object_0b01ff *value)
{
  Frame_0017b89c frame;
  u8 word;
  s32 state;
  u32 *aux_ptr;
  LocalView_p2r8_b05_00_0017b89c_tmp2 *object_ptr;
  u32 status;
  u32 *temp_ptr;
  u32 mode;
  u8 *call_ptr;
  s32 flag;
  FUN_003304e0(gen_arru8_004f0100);
  GT_STORE_P(frame.slot_2c , (void *) gen_arru8_00570fdc);
  if (GT_LOAD_P(void, value->voidptr_1e4) != (&value->s32_1e4))
  {
    FUN_003815e0(&frame.slot_2c, (void *) (((u8 *) GT_LOAD_P(void, value->voidptr_1e4)) + 8));
    object_ptr = GT_LOAD_P(void, value->voidptr_1e4);
    FUN_1eba_00358094(object_ptr);
    temp_ptr = (void *) (((u8 *) GT_LOAD_P(LocalView_p2r8_b05_00_0017b89c_tmp2, object_ptr->ptr_8)) + (-0xc));
    if ((temp_ptr != gen_arru32_00570fd0) && ((state = FUN_643a_0035c804((void *) (((u8 *) GT_LOAD_P(LocalView_p2r8_b05_00_0017b89c_tmp2, object_ptr->ptr_8)) + (-4)), 0xffffffff), state < 1)))
    {
      FUN_0038142c(temp_ptr, frame.slot_2f);
    }
    thunk_FUN_2d65_00257c54(object_ptr, 0xc, 4);
    call_ptr = (void *) GT_LOAD_P(LocalView_p2r8_b05_00_0017b89c_tmp2, frame.slot_2c);
    object_ptr = GT_LOAD_P(void, value->voidptr_1e4);
    if (((void *) object_ptr) != (&value->s32_1e4))
    {
      mode = *((u32 *) (((u8 *) GT_LOAD_P(LocalView_p2r8_b05_00_0017b89c_tmp2, object_ptr->ptr_8)) + (-0xc)));
      frame.slot_28 = mode;
      status = *((u32 *) (((u8 *) GT_LOAD_P(LocalView_p2r8_b05_00_0017b89c_tmp2, frame.slot_2c)) + (-0xc)));
      frame.slot_24 = status;
      aux_ptr = &frame.slot_24;
      if (mode <= status)
      {
        aux_ptr = &frame.slot_28;
      }
      object_ptr = FUN_8f78_00332170(GT_LOAD_P(LocalView_p2r8_b05_00_0017b89c_tmp2, object_ptr->ptr_8), GT_LOAD_P(LocalView_p2r8_b05_00_0017b89c_tmp2, frame.slot_2c), *aux_ptr);
      if (object_ptr == 0)
      {
        if (mode == status)
        {
          word = 0;
        }
        else
        {
          word = 1;
        }
      }
      else
      {
        word = 1;
      }
      goto label_1;
    }
  }
  word = 0;
  call_ptr = (void *) GT_LOAD_P(LocalView_p2r8_b05_00_0017b89c_tmp2, frame.slot_2c);
  label_1:
  if (((call_ptr + (-0xc)) != gen_arru8_00570fd0) && ((flag = FUN_9ed2_0035c804(call_ptr + (-4), 0xffffffff), flag < 1)))
  {
    FUN_0038142c(call_ptr + (-0xc), &frame.slot_30);
  }

  FUN_0033057c(gen_arru8_004f0100);
  if (word)
  {
    FUN_0017a2e0(value);
  }
  return;
}
