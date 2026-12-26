/* GT PSP EBOOT 0x002152d4 - leaf helper */
#include "p2r8_b08_00.h"
void fn_str_hmodulevalue_002152d4(Arg0Object_352c4b *value, u32 value2)
{
  Frame_002152d4 frame;
  void *aux_ptr;
  u32 result;
  LocalView_p2r8_b08_00_002152d4_ptr *object_ptr;
  LocalView_p2r8_b08_00_002152d4_tmp3 *item_ptr;
  LocalView_p2r8_b08_00_002152d4_ptr2 *node_ptr;
  u32 *temp_ptr;
  Vtable_002152d4_ptr2 *record_ptr;
  item_ptr = GT_LOAD_P(void, value->voidptr_14);
  if (item_ptr == 0)
  {
    FUN_00257b7c(gen_str_004a5c88);
  }
  FUN_0027b8e8(&frame.slot_84, item_ptr, 0, gen_arru8_004a5ccc);
  FUN_00272724(frame.slot_5c, &frame.slot_84);
  FUN_00289b8c(value2, frame.slot_5c);
  FUN_00271a88(frame.slot_5c);
  item_ptr = GT_LOAD_P(void, value->voidptr_14);
  frame.slot_3c = 0;
  frame.slot_4c = 0;
  frame.slot_48 = 0;
  GT_STORE_P(frame.slot_44 , (void *) (&frame.slot_4c));
  GT_STORE_P(frame.slot_40 , &frame.slot_4c);
  if (item_ptr == 0)
  {
    FUN_00257b7c(gen_str_004a5c88);
  }
  FUN_002791f8(item_ptr, frame.slot_50);
  if (((void *) GT_LOAD_P(LocalView_p2r8_b08_00_002152d4_ptr, frame.slot_44)) != (&frame.slot_4c))
  {
    object_ptr = GT_LOAD_P(LocalView_p2r8_b08_00_002152d4_ptr, frame.slot_44);
    do
    {
      if (GT_LOAD_P(LocalView_p2r8_b08_00_002152d4_tmp3, object_ptr->ptr_14) == 0)
      {
        FUN_00257b7c(gen_str_004a5cd0);
        item_ptr = 0;
      }
      else
      {
        item_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r8_b08_00_002152d4_tmp3, object_ptr->ptr_14)->voidptr_10);
      }
      if ((item_ptr == 0) || (item_ptr->s32_4 == 0))
      {
        item_ptr = 0;
        aux_ptr = GT_LOAD_P(void, value->voidptr_14);
      }
      else
      {
        aux_ptr = GT_LOAD_P(void, value->voidptr_14);
      }
      node_ptr = (void *) GT_LOAD_P(LocalView_p2r8_b08_00_002152d4_tmp3, object_ptr->ptr_14);
      if (item_ptr == aux_ptr)
      {
        if (node_ptr == 0)
        {
          FUN_00257b7c(gen_str_004a5cd0);
        }
        /* lw v1,(node): the call reads the object's own vtable */
        record_ptr = GT_LOAD_P(Vtable_002152d4_ptr2, node_ptr->ptr_0);
        GT_LOAD_FN(Vcall_002152d4_1, record_ptr->ptr_28)(node_ptr, value2);
      }
      else
      {
        if (node_ptr == 0)
        {
          FUN_00257b7c(gen_str_004a5cd0);
          item_ptr = 0;
        }
        else
        {
          item_ptr = GT_LOAD_P(void, node_ptr->voidptr_10);
        }
        if (((item_ptr != 0) && (item_ptr->s32_4 != 0)) && (node_ptr->s32_10 != 0))
        {
          if (GT_LOAD_P(LocalView_p2r8_b08_00_002152d4_tmp3, object_ptr->ptr_14) == 0)
          {
            FUN_00257b7c(gen_str_004a5cd0);
            GT_STORE_P(frame.slot_88 , 0);
          }
          else
          {
            GT_STORE_P(frame.slot_88 , GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r8_b08_00_002152d4_tmp3, object_ptr->ptr_14)->voidptr_10));
          }
          if ((GT_LOAD_P(LocalView_p2r8_b08_00_002152d4_ptr2, frame.slot_88) == 0) || (GT_LOAD_P(LocalView_p2r8_b08_00_002152d4_ptr2, frame.slot_88)->s32_4 == 0))
          {
            GT_STORE_P(frame.slot_88 , 0);
          }
          thunk_FUN_32e0_00257ab8(&frame.slot_80, &frame.slot_88);
          item_ptr = GT_LOAD_P(LocalView_p2r8_b08_00_002152d4_tmp3, frame.slot_80);
          if (GT_LOAD_P(LocalView_p2r8_b08_00_002152d4_tmp3, frame.slot_80) == 0)
          {
            FUN_00257b7c(gen_str_004a5cd8);
          }
          FUN_0027b8e8(&frame.slot_7c, item_ptr, 0, gen_arru8_004a5ccc);
          FUN_00272724(frame.slot_68, &frame.slot_7c);
          fn_str_mdeclvalue_00288e2c(&frame.slot_78, value2, frame.slot_68);
          FUN_00271a88(frame.slot_68);
          item_ptr = GT_LOAD_P(LocalView_p2r8_b08_00_002152d4_tmp3, frame.slot_80);
          if (frame.slot_78 == 0)
          {
            if (GT_LOAD_P(LocalView_p2r8_b08_00_002152d4_tmp3, frame.slot_80) == 0)
            {
              FUN_00257b7c(gen_str_004a5cd8);
            }
            result = FUN_00277cc0(item_ptr);
            FUN_56fb_00277544(&frame.slot_8c, result, &frame.slot_80);
            node_ptr = GT_LOAD_P(LocalView_p2r8_b08_00_002152d4_ptr2, frame.slot_8c);
            if (GT_LOAD_P(LocalView_p2r8_b08_00_002152d4_ptr2, frame.slot_8c) == 0)
            {
              FUN_00257b7c(gen_str_004a5ce0);
              item_ptr = 0;
            }
            record_ptr = (void *) GT_LOAD_P(Vtable_002152d4_ptr2, GT_LOAD_P(LocalView_p2r8_b08_00_002152d4_ptr2, frame.slot_8c)->ptr_0);
            GT_LOAD_FN(Vcall_002152d4_1, record_ptr->ptr_28)(node_ptr, value2);
            FUN_002579ec(&frame.slot_8c);
          }
          FUN_00272724(frame.slot_74, &frame.slot_7c);
          item_ptr = GT_LOAD_P(LocalView_p2r8_b08_00_002152d4_tmp3, object_ptr->ptr_14);
          if (item_ptr == 0)
          {
            FUN_00257b7c(gen_str_004a5cd0);
          }
          result = FUN_00259444(item_ptr);
          FUN_0028c32c(value2, frame.slot_74, result, ((void *) object_ptr) + 0x10);
          FUN_00271a88(frame.slot_74);
          FUN_4202_002579ec(&frame.slot_78);
          temp_ptr = (void *) (((LocalView_p2r8_b08_00_002152d4_tmp3 *) ((void *) GT_LOAD_P(LocalView_p2r8_b08_00_002152d4_tmp3, frame.slot_7c) + (-0xc))));
          if (GenNeedsDestroy(GT_LOAD_P(LocalView_p2r8_b08_00_002152d4_tmp3, frame.slot_7c), gen_arru32_00570fd0))
          {
            FUN_0038142c(temp_ptr, frame.slot_8f);
          }
          FUN_002579ec(&frame.slot_80);
        }
      }
      object_ptr = FUN_0035b100(object_ptr);
    }
    while (((void *) (&frame.slot_4c)) != object_ptr);
  }
  thunk_FUN_00288174(value2);
  FUN_003fc860(frame.slot_50, frame.slot_48);
  if (GenNeedsDestroy(GT_LOAD_P(LocalView_p2r8_b08_00_002152d4_tmp3, frame.slot_84), gen_arru8_00570fd0))
  {
    FUN_0038142c(((LocalView_p2r8_b08_00_002152d4_tmp3 *) ((void *) GT_LOAD_P(LocalView_p2r8_b08_00_002152d4_tmp3, frame.slot_84) + (-0xc))), &frame.slot_90);
  }
  return;
}
