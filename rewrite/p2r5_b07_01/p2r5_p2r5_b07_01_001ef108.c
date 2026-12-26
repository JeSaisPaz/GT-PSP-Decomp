/* GT PSP EBOOT 0x001ef108 - leaf helper */
#include "p2r5_b07_01.h"
void p2r5_p2r5_b07_01_001ef108(Arg0Object_c4ab9c *value, u32 value2_word)
{
  u8 value2 = (u8) value2_word;
  u8 *value_bytes = (u8 *) value;
  Frame_001ef108 frame;
  u32 result;
  u8 *cursor;
  u32 *aux_ptr;
  FUN_001ddc90(value, value2);
  if (value2 == '\0')
  {
    if (value->s32_24c == 0)
    {
      cursor = GT_LOAD_P(void, value->voidptr_22c);
      goto label_1;
    }
    cursor = GT_LOAD_P(void, value->voidptr_250);
    label_2:
    if (cursor == 0)
    {
      cursor = GT_LOAD_P(void, value->voidptr_230);
      goto label_3;
    }

    cursor = GT_LOAD_P(void, value->voidptr_254);
    label_4:
    if (cursor == 0)
    {
      cursor = GT_LOAD_P(void, value->voidptr_234);
      goto label_5;
    }

    cursor = GT_LOAD_P(void, value->voidptr_258);
    label_6:
    if (cursor == 0)
    {
      cursor = GT_LOAD_P(void, value->voidptr_238);
      goto label_7;
    }

    cursor = GT_LOAD_P(void, value->voidptr_25c);
    label_8:
    if (cursor == 0)
    {
      cursor = GT_LOAD_P(void, value->voidptr_23c);
      goto label_9;
    }

    cursor = GT_LOAD_P(void, value->voidptr_260);
    label_10:
    if (cursor == 0)
    {
      cursor = GT_LOAD_P(void, value->voidptr_240);
      goto label_11;
    }

    cursor = GT_LOAD_P(void, value->voidptr_264);
    label_12:
    if (cursor == 0)
    {
      cursor = GT_LOAD_P(void, value->voidptr_244);
      goto label_13;
    }

    cursor = GT_LOAD_P(void, value->voidptr_268);
  }
  else
  {
    cursor = GT_LOAD_P(void, value->voidptr_22c);
    label_1:
    if ((*((s32 *) (cursor + (-0xc)))) == 0)
    {
      aux_ptr = &frame.slot_28;
      thunk_FUN_00257ab8(aux_ptr, gen_arrs32_004f2ed8);
      if (((void *) (&value->s32_24c)) != aux_ptr)
      {
        FUN_00257ad8(&value->s32_24c, frame.slot_28);
      }
    }
    else
    {
      result = FUN_192f_001b94dc(value);
      aux_ptr = &frame.slot_24;
      fn_str_colorbuffer_001a10a0(aux_ptr, result, &value->s32_22c, 0, 0, 1);
      if (((void *) (&value->s32_24c)) != aux_ptr)
      {
        FUN_00257ad8(&value->s32_24c, frame.slot_24);
      }
    }

    FUN_002579ec(aux_ptr);
    if (value2 == '\0')
    {
      cursor = GT_LOAD_P(void, value->voidptr_250);
      goto label_2;
    }
    cursor = GT_LOAD_P(void, value->voidptr_230);
    label_3:
    if ((*((s32 *) (cursor + (-0xc)))) == 0)
    {
      aux_ptr = &frame.slot_30;
      thunk_FUN_00257ab8(aux_ptr, gen_arrs32_004f2ed8);
      if (((void *) (&value->s32_250)) != aux_ptr)
      {
        FUN_00257ad8((Arg0Object_c4ab9c *) (value_bytes + 0x250), frame.slot_30);
      }
    }
    else
    {
      result = FUN_192f_001b94dc(value);
      aux_ptr = &frame.slot_2c;
      fn_str_colorbuffer_9aa3_001a10a0(aux_ptr, result, (Arg0Object_c4ab9c *) (value_bytes + 0x230), 0, 0, 1);
      if (((void *) (value_bytes + 0x250)) != aux_ptr)
      {
        FUN_00257ad8((Arg0Object_c4ab9c *) (value_bytes + 0x250), frame.slot_2c);
      }
    }

    FUN_002579ec(aux_ptr);
    if (value2 == '\0')
    {
      cursor = GT_LOAD_P(void, value->voidptr_254);
      goto label_4;
    }
    cursor = GT_LOAD_P(void, value->voidptr_234);
    label_5:
    if ((*((s32 *) (cursor + (-0xc)))) == 0)
    {
      aux_ptr = &frame.slot_38;
      thunk_FUN_00257ab8(aux_ptr, gen_arrs32_004f2ed8);
      if (((void *) (value_bytes + 0x254)) != aux_ptr)
      {
        FUN_00257ad8((Arg0Object_c4ab9c *) (value_bytes + 0x254), frame.slot_38);
      }
    }
    else
    {
      result = FUN_192f_001b94dc(value);
      aux_ptr = &frame.slot_34;
      fn_str_colorbuffer_9aa3_001a10a0(aux_ptr, result, (Arg0Object_c4ab9c *) (value_bytes + 0x234), 0, 0, 1);
      if (((void *) (value_bytes + 0x254)) != aux_ptr)
      {
        FUN_00257ad8((Arg0Object_c4ab9c *) (value_bytes + 0x254), frame.slot_34);
      }
    }

    FUN_002579ec(aux_ptr);
    if (value2 == '\0')
    {
      cursor = GT_LOAD_P(void, value->voidptr_258);
      goto label_6;
    }
    cursor = GT_LOAD_P(void, value->voidptr_238);
    label_7:
    if ((*((s32 *) (cursor + (-0xc)))) == 0)
    {
      aux_ptr = &frame.slot_40;
      thunk_FUN_00257ab8(aux_ptr, gen_arrs32_004f2ed8);
      if (((void *) (value_bytes + 600)) != aux_ptr)
      {
        FUN_00257ad8((Arg0Object_c4ab9c *) (value_bytes + 600), frame.slot_40);
      }
    }
    else
    {
      result = FUN_192f_001b94dc(value);
      aux_ptr = &frame.slot_3c;
      fn_str_colorbuffer_9aa3_001a10a0(aux_ptr, result, (Arg0Object_c4ab9c *) (value_bytes + 0x238), 0, 0, 1);
      if (((void *) (((Arg0Object_c4ab9c *) ((void *) value + 0x258)))) != aux_ptr)
      {
        FUN_00257ad8(((Arg0Object_c4ab9c *) ((void *) value + 0x258)), frame.slot_3c);
      }
    }

    FUN_002579ec(aux_ptr);
    if (value2 == '\0')
    {
      cursor = GT_LOAD_P(void, value->voidptr_25c);
      goto label_8;
    }
    cursor = GT_LOAD_P(void, value->voidptr_23c);
    label_9:
    if ((*((s32 *) (cursor + (-0xc)))) == 0)
    {
      aux_ptr = &frame.slot_48;
      thunk_FUN_00257ab8(aux_ptr, gen_arrs32_004f2ed8);
      if (((void *) (((Arg0Object_c4ab9c *) ((void *) value + 0x25c)))) != aux_ptr)
      {
        FUN_00257ad8(((Arg0Object_c4ab9c *) ((void *) value + 0x25c)), frame.slot_48);
      }
    }
    else
    {
      result = FUN_192f_001b94dc(value);
      aux_ptr = &frame.slot_44;
      fn_str_colorbuffer_9aa3_001a10a0(aux_ptr, result, ((Arg0Object_c4ab9c *) ((void *) value + 0x23c)), 0, 0, 1);
      if (((void *) (((Arg0Object_c4ab9c *) ((void *) value + 0x25c)))) != aux_ptr)
      {
        FUN_00257ad8(((Arg0Object_c4ab9c *) ((void *) value + 0x25c)), frame.slot_44);
      }
    }

    FUN_002579ec(aux_ptr);
    if (value2 == '\0')
    {
      cursor = GT_LOAD_P(void, value->voidptr_260);
      goto label_10;
    }
    cursor = GT_LOAD_P(void, value->voidptr_240);
    label_11:
    if ((*((s32 *) (cursor + (-0xc)))) == 0)
    {
      aux_ptr = &frame.slot_50;
      thunk_FUN_00257ab8(aux_ptr, gen_arrs32_004f2ed8);
      if (((void *) (((Arg0Object_c4ab9c *) ((void *) value + 0x260)))) != aux_ptr)
      {
        FUN_00257ad8(((Arg0Object_c4ab9c *) ((void *) value + 0x260)), frame.slot_50);
      }
    }
    else
    {
      result = FUN_192f_001b94dc(value);
      aux_ptr = &frame.slot_4c;
      fn_str_colorbuffer_9aa3_001a10a0(aux_ptr, result, ((Arg0Object_c4ab9c *) ((void *) value + 0x240)), 0, 0, 1);
      if (((void *) (((Arg0Object_c4ab9c *) ((void *) value + 0x260)))) != aux_ptr)
      {
        FUN_00257ad8(((Arg0Object_c4ab9c *) ((void *) value + 0x260)), frame.slot_4c);
      }
    }

    FUN_002579ec(aux_ptr);
    if (value2 == '\0')
    {
      cursor = GT_LOAD_P(void, value->voidptr_264);
      goto label_12;
    }
    cursor = GT_LOAD_P(void, value->voidptr_244);
    label_13:
    if ((*((s32 *) (cursor + (-0xc)))) == 0)
    {
      aux_ptr = &frame.slot_58;
      thunk_FUN_00257ab8(aux_ptr, gen_arrs32_004f2ed8);
      if (((void *) (((Arg0Object_c4ab9c *) ((void *) value + 0x264)))) != aux_ptr)
      {
        FUN_00257ad8(((Arg0Object_c4ab9c *) ((void *) value + 0x264)), frame.slot_58);
      }
    }
    else
    {
      result = FUN_192f_001b94dc(value);
      aux_ptr = &frame.slot_54;
      fn_str_colorbuffer_9aa3_001a10a0(aux_ptr, result, ((Arg0Object_c4ab9c *) ((void *) value + 0x244)), 0, 0, 1);
      if (((void *) (((Arg0Object_c4ab9c *) ((void *) value + 0x264)))) != aux_ptr)
      {
        FUN_00257ad8(((Arg0Object_c4ab9c *) ((void *) value + 0x264)), frame.slot_54);
      }
    }

    FUN_002579ec(aux_ptr);
    if (value2 != '\0')
    {
      cursor = GT_LOAD_P(void, value->voidptr_248);
      goto label_14;
    }
    cursor = GT_LOAD_P(void, value->voidptr_268);
  }
  if (cursor != 0)
  {
    return;
  }
  cursor = GT_LOAD_P(void, value->voidptr_248);
  label_14:
  if ((*((s32 *) (cursor + (-0xc)))) == 0)
  {
    thunk_FUN_00257ab8(&frame.slot_60, gen_arrs32_004f2ed8);
    if (((void *) (((Arg0Object_c4ab9c *) ((void *) value + 0x268)))) != (&frame.slot_60))
    {
      FUN_00257ad8(((Arg0Object_c4ab9c *) ((void *) value + 0x268)), frame.slot_60);
    }
    FUN_002579ec(&frame.slot_60);
  }
  else
  {
    result = FUN_192f_001b94dc(value);
    fn_str_colorbuffer_9aa3_001a10a0(&frame.slot_5c, result, ((Arg0Object_c4ab9c *) ((void *) value + 0x248)), 0, 0, 1);
    if (((void *) (((Arg0Object_c4ab9c *) ((void *) value + 0x268)))) != (&frame.slot_5c))
    {
      FUN_00257ad8(((Arg0Object_c4ab9c *) ((void *) value + 0x268)), frame.slot_5c);
    }
    FUN_002579ec(&frame.slot_5c);
  }

  return;
}
