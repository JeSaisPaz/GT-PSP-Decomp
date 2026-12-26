/* GT PSP EBOOT 0x001c3f40 - leaf helper */
#include "b07_proj_r2_00.h"
void fn_str_mcomposite_001c3f40(Arg0Object_c0ea49 *value, Arg1Object_3d1120 *object2)
{
  Frame_001c3f40 frame;
  s32 result;
  u32 call_result;
  LocalView_b07_proj_r2_00_001c3f40_tmp3 *object_ptr;
  u32 *aux_ptr;
  s32 state;
  LocalView_b07_proj_r2_00_001c3f40_tmp5 *item_ptr;
  object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_00_001c3f40_tmp3, object2->ptr_0);
  if (object_ptr == 0)
  {
    FUN_00257b7c(gen_str_004a25fc);
  }
  object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_00_001c3f40_tmp3, object_ptr->ptr_44);
  if (object_ptr != 0)
  {
    item_ptr = GT_LOAD_P(LocalView_b07_proj_r2_00_001c3f40_tmp5, object_ptr->ptr_c);
    while (1)
    {
      if (item_ptr == 0)
      {
        object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_00_001c3f40_tmp3, object_ptr->ptr_18);
      }
      else
      {
        do
        {
          FUN_00273444(frame.slot_44, item_ptr);
          FUN_001b73a8(frame.slot_40, frame.slot_44);
          FUN_002579ec(frame.slot_44);
          state = value->s32_40;
          if (state == 0)
          {
            FUN_00257b7c(gen_str_004a2384);
          }
          result = frame.slot_40[0];
          if (frame.slot_40[0] == 0)
          {
            FUN_00257b7c(gen_str_004a2444);
          }
          call_result = FUN_00277cc0(result);
          thunk_FUN_422e_001b6c2c(frame.slot_48, frame.slot_40);
          FUN_003fca44(state, call_result, frame.slot_48);
          FUN_002579ec(frame.slot_48);
          state = frame.slot_40[0];
          FUN_00381eb8(&frame.slot_4c, gen_arru8_00488c2c, frame.slot_4f);
          FUN_0409_001c39f0(value, 0x22, state, &frame.slot_4c);
          aux_ptr = (void *) (GT_LOAD_P(u8, frame.slot_4c) + (-0xc));
          if ((aux_ptr != gen_arru32_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_4c) + (-4), 0xffffffff), state < 1)))
          {
            FUN_0038142c(aux_ptr, &frame.slot_50);
          }
          FUN_4202_002579ec(frame.slot_40);
          item_ptr = GT_LOAD_P(LocalView_b07_proj_r2_00_001c3f40_tmp5, item_ptr->ptr_54);
        }
        while (item_ptr != 0);
        object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_00_001c3f40_tmp3, object_ptr->ptr_18);
      }
      if (object_ptr == 0)
        break;
      item_ptr = GT_LOAD_P(LocalView_b07_proj_r2_00_001c3f40_tmp5, object_ptr->ptr_c);
    }

  }
  return;
}
