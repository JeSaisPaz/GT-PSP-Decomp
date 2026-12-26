/* GT PSP EBOOT 0x001b284c - leaf helper */
#include "p2_b06_00.h"
u32 fn_str_onpopupopen_001b284c(Arg0Object_04dd0c *object, u32 value2)
{
  Frame_001b284c frame;
  void *aux_ptr;
  u32 word;
  FUN_001fe218(object, gt_ptr_from_u32(value2));
  if (object->s32_120 == 0)
  {
    FUN_00272aa0(&frame.slot_38);
    FUN_00265b3c(frame.slot_3c, gen_str_004a1978);
    FUN_00277fd0(object, &frame.slot_38, frame.slot_3c);
    FUN_00265d68(frame.slot_3c);
    if (frame.slot_38 != 0)
    {
      FUN_6c6e_00165244(frame.slot_34, &frame.slot_38);
      object->s32_120 = frame.slot_34[0];
      frame.slot_34[1] = 0;
      FUN_49e1_001669c4(frame.slot_34[0], 0, (s32 *) (((u8 *) frame.slot_34) + 4), 0, 0);
      FUN_00162818(object->s32_120, 0);
      FUN_4202_002579ec(frame.slot_34);
    }
    FUN_4202_002579ec(&frame.slot_38);
    if (object->s32_120 == 0)
    {
      word = object->s32_60;
      goto label_1;
    }
    aux_ptr = GT_LOAD_P(void, object->voidptr_124);
  }
  else
  {
    aux_ptr = GT_LOAD_P(void, object->voidptr_124);
  }
  if (aux_ptr == 0)
  {
    FUN_00272aa0(frame.slot_34);
    aux_ptr = GT_LOAD_P(void, object->voidptr_120);
    FUN_fd98_00265b3c(frame.slot_40, gen_arrs8_004a1980);
    FUN_1c74_00277fd0(aux_ptr, frame.slot_34, frame.slot_40);
    FUN_00265d68(frame.slot_40);
    if (frame.slot_34[0] != 0)
    {
      FUN_00172f68(&frame.slot_38, frame.slot_34);
      object->s32_124 = frame.slot_38;
      frame.slot_34[1] = 0;
      FUN_49e1_001669c4(frame.slot_38, 0, (s32 *) (((u8 *) frame.slot_34) + 4), 0, 0);
      FUN_00166824(object->s32_124, 1);
      FUN_4202_002579ec(&frame.slot_38);
    }
    FUN_4202_002579ec(frame.slot_34);
    if (object->s32_120 == 0)
    {
      word = object->s32_60;
      goto label_1;
    }
    aux_ptr = GT_LOAD_P(void, object->voidptr_128);
  }
  else
  {
    aux_ptr = GT_LOAD_P(void, object->voidptr_128);
  }
  if (aux_ptr == 0)
  {
    FUN_00272aa0(&frame.slot_38);
    aux_ptr = GT_LOAD_P(void, object->voidptr_120);
    FUN_00265b3c(frame.slot_44, gen_str_004a1988);
    FUN_1c74_00277fd0(aux_ptr, &frame.slot_38, frame.slot_44);
    FUN_00265d68(frame.slot_44);
    if (frame.slot_38 != 0)
    {
      FUN_6c6e_00165244(frame.slot_34, &frame.slot_38);
      object->s32_128 = frame.slot_34[0];
      frame.slot_34[1] = 0;
      FUN_49e1_001669c4(frame.slot_34[0], 0, (s32 *) (((u8 *) frame.slot_34) + 4), 0, 0);
      FUN_4202_002579ec(frame.slot_34);
    }
    FUN_4202_002579ec(&frame.slot_38);
    word = object->s32_60;
  }
  else
  {
    word = object->s32_60;
  }
  label_1:
  if ((word & 4) == 0)
  {
    aux_ptr = (void *) GT_LOAD_P(Vtable_001b284c_object, object->ptr_0);
  }
  else
  {
    FUN_00265b3c(frame.slot_48, gen_str_004a1990);
    FUN_00277fd0(object, ((void *) object) + 0x12c, frame.slot_48);
    FUN_00265d68(frame.slot_48);
    FUN_00265b3c(frame.slot_4c, gen_str_004a199c);
    FUN_00277fd0(object, ((void *) object) + 0x130, frame.slot_4c);
    FUN_00265d68(frame.slot_4c);
    FUN_00265b3c(frame.slot_50, gen_str_004a19ac);
    FUN_00277fd0(object, ((void *) object) + 0x134, frame.slot_50);
    FUN_00265d68(frame.slot_50);
    aux_ptr = (void *) GT_LOAD_P(Vtable_001b284c_object, object->ptr_0);
  }

  return GT_LOAD_FN(Vcall_001b284c_1, GT_LOAD_P(Vtable_001b284c_object, object->ptr_0)->ptr_250)(object, value2);
}
