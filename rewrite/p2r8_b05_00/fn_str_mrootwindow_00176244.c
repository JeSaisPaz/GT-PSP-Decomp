/* GT PSP EBOOT 0x00176244 - leaf helper */
#include "p2r8_b05_00.h"
void fn_str_mrootwindow_00176244(u32 *object, u32 value2, s32 value3, Arg3Object_8886bb *value4)
{
  Frame_00176244 frame;
  void *aux_ptr;
  void *temp_ptr;
  s32 state;
  LocalView_p2r8_b05_00_00176244_ptr *object_ptr;
  (void) value2;
  if (value3 == 2)
  {
    FUN_0019f54c(&frame.slot_30, value4);
    temp_ptr = GT_LOAD_P(u8, frame.slot_30);
    if (GT_LOAD_P(u8, frame.slot_30) == 0)
    {
      FUN_00257b7c(gen_str_0049f254);
    }
    aux_ptr = FUN_001b9608(temp_ptr);
    object_ptr = GT_LOAD_P(void, value4->voidptr_4);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_0049ef84);
    }
    GT_LOAD_FN(Vcall_00176244_1, GT_LOAD_P(Vtable_00176244_ptr, object_ptr->ptr_0)->ptr_c)(&frame.slot_34, object_ptr);
    temp_ptr = FUN_001b0754(aux_ptr, GT_LOAD_P(u8, frame.slot_30), &frame.slot_34);
    if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_34), gen_arru8_00570fd0))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_34) + (-0xc), &frame.slot_4c);
    }
    if (temp_ptr == 0)
    {
      if (object != (&value4->u32_4))
      {
        FUN_00257ad8(object, value4->u32_4);
      }
    }
    else
    {
      FUN_00381eb8(&frame.slot_3c, temp_ptr, frame.slot_4a);
      FUN_002692d4(&frame.slot_38, &frame.slot_3c);
      if (object != (&frame.slot_38))
      {
        FUN_00257ad8(object, frame.slot_38);
      }
      FUN_002579ec(&frame.slot_38);
      if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_3c), gen_arru8_00570fd0))
      {
        FUN_0038142c(GT_LOAD_P(u8, frame.slot_3c) + (-0xc), &frame.slot_4d);
      }
    }
    FUN_002579ec(&frame.slot_30);
  }
  else
    if (2 < value3)
  {
    FUN_00165244(&frame.slot_40, value4);
    if (frame.slot_40 == 0)
    {
      FUN_00257b7c(gen_str_0049f260);
    }
    temp_ptr = FUN_91c7_fix070658_001b9608(frame.slot_40);
    FUN_4202_002579ec(&frame.slot_40);
    object_ptr = GT_LOAD_P(void, value4->voidptr_4);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_0049ef84);
    }
    GT_LOAD_FN(Vcall_00176244_1, GT_LOAD_P(Vtable_00176244_ptr, object_ptr->ptr_0)->ptr_c)(&frame.slot_30, object_ptr);
    object_ptr = GT_LOAD_P(void, value4->voidptr_8);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_0049ef84);
      state = 0;
    }
    else
    {
      (void) state;
    }
    GT_LOAD_FN(Vcall_00176244_1, GT_LOAD_P(Vtable_00176244_ptr, object_ptr->ptr_0)->ptr_c)(frame.slot_2c, object_ptr);
    temp_ptr = FUN_003448bc((void *) (((u8 *) temp_ptr) + 0x120), GT_LOAD_P(u8, frame.slot_30), GT_LOAD_P(u8, frame.slot_2c[0]));
    if (temp_ptr == 0)
    {
      if ((&value4->u32_8) != object)
      {
        FUN_00257ad8(object, value4->u32_8);
      }
    }
    else
    {
      FUN_00381eb8(&frame.slot_48, temp_ptr, &frame.slot_4b);
      FUN_002692d4(&frame.slot_44, &frame.slot_48);
      if (object != (&frame.slot_44))
      {
        FUN_00257ad8(object, frame.slot_44);
      }
      FUN_002579ec(&frame.slot_44);
      if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_48), gen_arru8_00570fd0))
      {
        FUN_0038142c(GT_LOAD_P(u8, frame.slot_48) + (-0xc), &frame.slot_4e);
      }
    }
    if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_2c[0]), gen_arru8_00570fd0))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_2c[0]) + (-0xc), &frame.slot_4f);
    }
    if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_30), gen_arru8_00570fd0))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_30) + (-0xc), &frame.slot_50);
    }
  }
  return;
}
