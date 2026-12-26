/* GT PSP EBOOT 0x00289574 - leaf helper */
#include "p2r9g_b10_00.h"
void fn_str_mdeclvalue_00289574(Arg0Object_452609 *value, Arg1Object_31e67e *object2, u32 value3)
{
  Frame_00289574 frame;
  LocalView_p2r9g_b10_00_00289574_ptr *object_ptr;
  s32 result;
  LocalView_p2r9g_b10_00_00289574_tmp2 *item_ptr;
  u32 state;
  void *cursor;
  u32 offset;
  Vtable_00289574_tmp4 *node_ptr;
  frame.slot_40 = value3;
  FUN_00257ab8(&frame.slot_54, gen_arrs32_004f2ed8);
  FUN_002719e0(&frame.slot_58, object2, 0);
  cursor = GT_LOAD_P(void, gen_ptr_004f2f04);
  FUN_00265d68(&frame.slot_58);
  if (((u32) frame.slot_58) == ((u32) ((__UINTPTR_TYPE__) cursor)))
  {
    if (((void *) (&frame.slot_54)) != ((void *) (&value->u32_24)))
    {
      FUN_00257ad8(&frame.slot_54, value->u32_24);
    }
  }
  else
  {
    FUN_002719e0(&frame.slot_5c, object2, 0);
    cursor = GT_LOAD_P(void, gen_ptr_004f2f18);
    FUN_00265d68(&frame.slot_5c);
    if (((u32) frame.slot_5c) == ((u32) ((__UINTPTR_TYPE__) cursor)))
    {
      if (((void *) (&frame.slot_54)) != ((void *) (&value->u32_20)))
      {
        FUN_00257ad8(&frame.slot_54, value->u32_20);
      }
    }
    else
    {
      thunk_FUN_00257a78(frame.slot_4c, &value->u32_20);
      if (frame.slot_4c[0] != 0)
      {
        do
        {
          cursor = (void *) ((__INTPTR_TYPE__) frame.slot_4c[0]);
          FUN_002719e0(frame.slot_60, object2, 0);
          item_ptr = (void *) FUN_00427010(cursor + 0x24, frame.slot_60);
          FUN_1eba_00265d68(frame.slot_60);
          cursor = (void *) ((__INTPTR_TYPE__) frame.slot_4c[0]);
          if (frame.slot_4c[0] == 0)
          {
            FUN_00257b7c(gen_str_004add54);
          }
          result = frame.slot_4c[0];
          if (item_ptr != (cursor + 0x28))
          {
            if (((void *) (&frame.slot_54)) != ((void *) (&item_ptr->u32_14)))
            {
              FUN_00257ad8(&frame.slot_54, item_ptr->u32_14);
            }
            if (GT_LOAD_P(LocalView_p2r9g_b10_00_00289574_ptr, frame.slot_54) == 0)
            {
              FUN_00257b7c(gen_str_004add60);
              cursor = 0;
            }
            else
            {
              cursor = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b10_00_00289574_ptr, frame.slot_54))[5]);
            }
            if (cursor == ((void *) ((__INTPTR_TYPE__) 8)))
            {
              FUN_002719e0(frame.slot_68, object2, 0);
              fn_str_mdeclvalue_00289308(&frame.slot_64, value, frame.slot_4c, frame.slot_68, frame.slot_40);
              FUN_00257ad8(&frame.slot_54, frame.slot_64);
              FUN_002579ec(&frame.slot_64);
              FUN_1eba_00265d68(frame.slot_68);
            }
            break;
          }
          if (((u32) ((object2->s32_4 - object2->s32_0) >> 2)) < 2)
            break;
          if (frame.slot_4c[0] == 0)
          {
            FUN_70d5_00257b7c(gen_str_004add54, 0);
          }
          FUN_002aa358(&frame.slot_6c, result);
          FUN_56a5_00257ad8(frame.slot_4c, frame.slot_6c);
          FUN_002579ec(&frame.slot_6c);
        }
        while (frame.slot_4c[0] != 0);
      }
      FUN_4202_002579ec(frame.slot_4c);
    }
  }
  thunk_FUN_00257ab8(&frame.slot_50, gen_arrs32_004f2ed8);
  offset = 1;
  if (GT_LOAD_P(LocalView_p2r9g_b10_00_00289574_ptr, frame.slot_54) == 0)
  {
    if ((&frame.slot_50) != ((void *) (&value->u32_20)))
    {
      FUN_56a5_00257ad8(&frame.slot_50, value->u32_20);
    }
    offset = 0;
    while (1)
    {
      state = FUN_002719bc(object2);
      if (state <= offset)
        break;
      FUN_002719e0(frame.slot_8c, object2, offset);
      fn_str_mdeclvalue_00289308(&frame.slot_88, value, &frame.slot_50, frame.slot_8c, frame.slot_40);
      FUN_00257ad8(&frame.slot_54, frame.slot_88);
      FUN_002579ec(&frame.slot_88);
      FUN_1eba_00265d68(frame.slot_8c);
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b10_00_00289574_ptr, frame.slot_54);
      if (GT_LOAD_P(LocalView_p2r9g_b10_00_00289574_ptr, frame.slot_54) == 0)
      {
        FUN_00257b7c(gen_str_004add60);
      }
      GT_LOAD_FN(Vcall_00289574_1, GT_LOAD_P(Vtable_00289574_ptr, object_ptr->ptr_0)->ptr_18)(&frame.slot_90, object_ptr);
      FUN_56a5_00257ad8(&frame.slot_50, frame.slot_90);
      FUN_002579ec(&frame.slot_90);
      offset = offset + 1;
    }

  }
  else
  {
    while (1)
    {
      state = FUN_002719bc(object2);
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b10_00_00289574_ptr, frame.slot_54);
      if (state <= offset)
        break;
      if (GT_LOAD_P(LocalView_p2r9g_b10_00_00289574_ptr, frame.slot_54) == 0)
      {
        FUN_00257b7c(gen_str_004add60);
        cursor = 0;
      }
      else
      {
        node_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b10_00_00289574_ptr, frame.slot_54)->voidptr_0);
      }
      GT_LOAD_FN(Vcall_00289574_1, node_ptr->ptr_18)(frame.slot_4c, object_ptr);
      cursor = (void *) ((__INTPTR_TYPE__) frame.slot_4c[0]);
      if (frame.slot_4c[0] != 0)
      {
        FUN_002719e0(frame.slot_70, object2, offset);
        item_ptr = (void *) FUN_00427010(cursor + 0x24, frame.slot_70);
        FUN_1eba_00265d68(frame.slot_70);
        cursor = (void *) ((__INTPTR_TYPE__) frame.slot_4c[0]);
        if (frame.slot_4c[0] == 0)
        {
          FUN_00257b7c(gen_str_004add54);
        }
        if (item_ptr == (cursor + 0x28))
        {
          FUN_002719e0(frame.slot_78, object2, offset);
          fn_str_mdeclvalue_00289308(&frame.slot_74, value, frame.slot_4c, frame.slot_78, frame.slot_40);
          FUN_00257ad8(&frame.slot_54, frame.slot_74);
          FUN_002579ec(&frame.slot_74);
          FUN_1eba_00265d68(frame.slot_78);
        }
        else
        {
          if (((void *) (&frame.slot_54)) != ((void *) (&item_ptr->u32_14)))
          {
            FUN_00257ad8(&frame.slot_54, item_ptr->u32_14);
          }
          if (GT_LOAD_P(LocalView_p2r9g_b10_00_00289574_ptr, frame.slot_54) == 0)
          {
            FUN_00257b7c(gen_str_004add60);
            cursor = 0;
          }
          else
          {
            cursor = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b10_00_00289574_ptr, frame.slot_54))[5]);
          }
          if (cursor == ((void *) ((__INTPTR_TYPE__) 8)))
          {
            FUN_002719e0(frame.slot_80, object2, offset);
            fn_str_mdeclvalue_00289308(&frame.slot_7c, value, frame.slot_4c, frame.slot_80, frame.slot_40);
            FUN_00257ad8(&frame.slot_54, frame.slot_7c);
            FUN_002579ec(&frame.slot_7c);
            FUN_1eba_00265d68(frame.slot_80);
          }
        }
      }
      FUN_4202_002579ec(frame.slot_4c);
      offset = offset + 1;
    }

    if (GT_LOAD_P(LocalView_p2r9g_b10_00_00289574_ptr, frame.slot_54) == 0)
    {
      FUN_00257b7c(gen_str_004add60);
      cursor = 0;
    }
    else
    {
      node_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b10_00_00289574_ptr, frame.slot_54)->voidptr_0);
    }
    GT_LOAD_FN(Vcall_00289574_1, node_ptr->ptr_18)(&frame.slot_84, GT_LOAD_P(LocalView_p2r9g_b10_00_00289574_ptr, frame.slot_54));
    FUN_56a5_00257ad8(&frame.slot_50, frame.slot_84);
    FUN_002579ec(&frame.slot_84);
  }
  if ((frame.slot_50 != 0) && (((void *) (((u8 *) value) + 0x20)) != (&frame.slot_50)))
  {
    FUN_af41_00257ad8(((u8 *) value) + 0x20, (void *) ((__INTPTR_TYPE__) frame.slot_50));
  }
  FUN_4202_002579ec(&frame.slot_50);
  FUN_002579ec(&frame.slot_54);
  return;
}
