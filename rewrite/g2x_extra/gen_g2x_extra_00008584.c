/* GT PSP EBOOT 0x00008584 - leaf helper */
#include "g2x_extra.h"
u32 gen_g2x_extra_00008584(Arg0Object_8b12b2 *value, s32 value2, s32 value3, s32 value4)
{
  Frame_00008584 frame;
  s32 state;
  u32 result;
  u32 *aux_ptr;
  u32 *temp_ptr;
  s32 status;
  FUN_00272aa0(&frame.slot_3c);
  FUN_003304e0(value);
  if ((&frame.slot_3c) != ((void *) (&value->u32_208)))
  {
    FUN_00257ad8(&frame.slot_3c, value->u32_208);
  }
  status = value->s32_200;
  FUN_0033057c(value);
  if ((frame.slot_3c == 0) || (status == 0))
  {
    return FUN_002579ec(&frame.slot_3c);
  }
  FUN_00294c1c(frame.slot_38, 2);
  if (value2 == 0)
  {
    if (value3 != 0)
    {
      aux_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_g2x_extra_NestedView_00008584_1, frame.slot_38[0])->voidptr_14);
      FUN_00381eb8(&frame.slot_48, value3, &frame.slot_5d);
      FUN_002692d4(&frame.slot_44, &frame.slot_48);
      if (aux_ptr != (&frame.slot_44))
      {
        FUN_70d5_00257ad8(aux_ptr, frame.slot_44);
      }
      FUN_1eba_002579ec(&frame.slot_44);
      if (((GT_LOAD_P(u8, frame.slot_48) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_48) + (-4), 0xffffffff), state < 1)))
      {
        FUN_0038142c(GT_LOAD_P(u8, frame.slot_48) + (-0xc), &frame.slot_5f);
      }
      goto label_1;
    }
    temp_ptr = &frame.slot_4c;
    aux_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_g2x_extra_NestedView_00008584_1, frame.slot_38[0])->voidptr_14);
    FUN_00281b1c(temp_ptr, 0);
    if (aux_ptr != temp_ptr)
    {
      FUN_70d5_00257ad8(aux_ptr, frame.slot_4c);
    }
  }
  else
  {
    temp_ptr = &frame.slot_40;
    aux_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_g2x_extra_NestedView_00008584_1, frame.slot_38[0])->voidptr_14);
    FUN_00281b1c(temp_ptr, value2);
    if (aux_ptr != temp_ptr)
    {
      FUN_70d5_00257ad8(aux_ptr, frame.slot_40);
    }
  }
  FUN_1eba_002579ec(temp_ptr);
  label_1:
  if (value4 == 0)
  {
    aux_ptr = (void *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(LocalView_g2x_extra_NestedView_00008584_1, frame.slot_38[0])->voidptr_14)) + 4);
    thunk_FUN_00257ab8(&frame.slot_58, gen_arrs32_004f2ed8);
    if (aux_ptr != (&frame.slot_58))
    {
      FUN_70d5_00257ad8(aux_ptr, frame.slot_58);
    }
    FUN_1eba_002579ec(&frame.slot_58);
    result = value->u32_204;
  }
  else
  {
    aux_ptr = (void *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(LocalView_g2x_extra_NestedView_00008584_1, frame.slot_38[0])->voidptr_14)) + 4);
    FUN_00381eb8(&frame.slot_54, value4, &frame.slot_5e);
    FUN_002692d4(&frame.slot_50, &frame.slot_54);
    if (aux_ptr != (&frame.slot_50))
    {
      FUN_70d5_00257ad8(aux_ptr, frame.slot_50);
    }
    FUN_1eba_002579ec(&frame.slot_50);
    if ((GT_LOAD_P(u8, frame.slot_54) + (-0xc)) == gen_arru8_00570fd0)
    {
      result = value->u32_204;
    }
    else
    {
      state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_54) + (-4), 0xffffffff);
      if (state < 1)
      {
        FUN_0038142c(GT_LOAD_P(u8, frame.slot_54) + (-0xc), &frame.slot_60);
        result = value->u32_204;
      }
      else
      {
        result = value->u32_204;
      }
    }
  }

  FUN_0019897c(frame.slot_5c, status, result, &frame.slot_3c, frame.slot_38);
  FUN_001a5324(gt_ptr_from_u32((u32) status), gt_u32_from_ptr(frame.slot_5c));
  FUN_1eba_002579ec(frame.slot_5c);
  FUN_1eba_002579ec(frame.slot_38);
  return FUN_002579ec(&frame.slot_3c);
}
