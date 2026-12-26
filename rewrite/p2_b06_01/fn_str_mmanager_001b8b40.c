/* GT PSP EBOOT 0x001b8b40 - leaf helper */
#include "p2_b06_01.h"
void fn_str_mmanager_001b8b40(Arg0Object_7c8000 *value)
{
  Frame_001b8b40 frame;
  s32 word;
  LocalView_p2_b06_01_001b8b40_ptr *object_ptr;
  LocalView_p2_b06_01_001b8b40_tmp2 *item_ptr;
  s32 state;
  item_ptr = GT_LOAD_P(LocalView_p2_b06_01_001b8b40_tmp2, value->ptr_44);
  if (item_ptr != 0)
  {
    object_ptr = GT_LOAD_P(LocalView_p2_b06_01_001b8b40_ptr, item_ptr->ptr_c);
    while (1)
    {
      if (object_ptr == 0)
      {
        item_ptr = GT_LOAD_P(LocalView_p2_b06_01_001b8b40_tmp2, item_ptr->ptr_18);
      }
      else
      {
        (void) word;
        while (1)
        {
          GT_LOAD_FN(Vcall_001b8b40_1, GT_LOAD_P(Vtable_001b8b40_ptr, object_ptr->ptr_0)->ptr_130)(object_ptr);
          object_ptr = GT_LOAD_P(LocalView_p2_b06_01_001b8b40_ptr, object_ptr->ptr_54);
          if (object_ptr == 0)
            break;
          (void) word;
        }

        item_ptr = GT_LOAD_P(LocalView_p2_b06_01_001b8b40_tmp2, item_ptr->ptr_18);
      }
      if (item_ptr == 0)
        break;
      object_ptr = GT_LOAD_P(LocalView_p2_b06_01_001b8b40_ptr, item_ptr->ptr_c);
    }

  }
  FUN_001c5c34(&frame.slot_2c);
  if (frame.slot_2c == 0)
  {
    FUN_00257b7c(gen_str_004a1d54);
  }
  FUN_001c47a8(frame.slot_28, frame.slot_2c, value);
  FUN_4202_002579ec(&frame.slot_2c);
  if ((*((s32 *) (GT_LOAD_P(u8, frame.slot_28[0]) + (-0xc)))) != 0)
  {
    FUN_001c1bb8(frame.slot_28, value);
  }
  if (((GT_LOAD_P(u8, frame.slot_28[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_28[0]) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_28[0]) + (-0xc), frame.slot_30);
  }
  return;
}
