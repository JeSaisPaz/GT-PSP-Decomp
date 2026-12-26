/* GT PSP EBOOT 0x001677ac - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_001677ac(Arg0Object_aca96b *value, float *object2, float *object3)
{
  Frame_001677ac frame;
  LocalView_b05_ui_r2_00_001677ac_tmp *object_ptr;
  u32 word;
  float value_f;
  void *aux_ptr;
  aux_ptr = FUN_91c7_00162174(value);
  if (aux_ptr == 0)
  {
    FUN_b940_0016635c(value, 0, 0, object2, object3);
    return;
  }
  if ((((u32) ((u32 *) GT_LOAD_P(LocalView_b05_ui_r2_00_001677ac_tmp, value->ptr_80))[0xc]) & 4) == 0)
  {
    FUN_91ba_0016635c(value, 0, 0, frame.slot_20, 0);
    *object2 = frame.slot_20[0];
    object_ptr = GT_LOAD_P(LocalView_b05_ui_r2_00_001677ac_tmp, value->ptr_80);
  }
  else
  {
    *object2 = GT_LOAD_P(LocalView_b05_ui_r2_00_001677ac_tmp, value->ptr_80)->f32_0;
    aux_ptr = FUN_00162434(value);
    if (aux_ptr == 0)
    {
      object_ptr = GT_LOAD_P(LocalView_b05_ui_r2_00_001677ac_tmp, value->ptr_80);
    }
    else
    {
      aux_ptr = FUN_91c7_00161be0(value);
      if ((aux_ptr == 0) || ((aux_ptr = FUN_7faa_00161ce8(aux_ptr, 0, 0), aux_ptr == 0)))
      {
        FUN_91ba_0016635c(value, 0, 0, frame.slot_20, 0);
        *object2 = frame.slot_20[0];
      }
      else
      {
        *object2 = 0.0f;
      }
      object_ptr = GT_LOAD_P(LocalView_b05_ui_r2_00_001677ac_tmp, value->ptr_80);
    }
    value_f = object_ptr->f32_8;
    if ((*object2) < value_f)
    {
      *object2 = value_f;
    }
    else
    {
      if ((object_ptr->u32_30 & 0x400) == 0)
      {
        word = object_ptr->u32_30;
        goto label_1;
      }
      *object2 = value_f;
    }
    object_ptr = GT_LOAD_P(LocalView_b05_ui_r2_00_001677ac_tmp, value->ptr_80);
  }
  word = object_ptr->u32_30;
  label_1:
  if ((word & 8) == 0)
  {
    FUN_a67a_0016635c(value, 0, 0, 0, frame.slot_20);
    *object3 = frame.slot_20[0];
  }
  else
  {
    *object3 = object_ptr->f32_4;
    aux_ptr = FUN_00162370(value);
    if (aux_ptr == 0)
    {
      object_ptr = GT_LOAD_P(LocalView_b05_ui_r2_00_001677ac_tmp, value->ptr_80);
    }
    else
    {
      aux_ptr = FUN_91c7_00161be0(value);
      if ((aux_ptr == 0) || ((aux_ptr = FUN_7faa_00161ce8(aux_ptr, 0, 0), aux_ptr == 0)))
      {
        FUN_a67a_0016635c(value, 0, 0, 0, frame.slot_20);
        *object3 = frame.slot_20[0];
      }
      else
      {
        *object3 = 0.0f;
      }
      object_ptr = GT_LOAD_P(LocalView_b05_ui_r2_00_001677ac_tmp, value->ptr_80);
    }
    value_f = object_ptr->f32_c;
    if (value_f <= (*object3))
    {
      if ((object_ptr->u32_30 & 0x800) != 0)
      {
        *object3 = value_f;
      }
    }
    else
    {
      *object3 = value_f;
    }
  }

  return;
}
