/* GT PSP EBOOT 0x0028daec - leaf helper */
#include "p2r8_b10_00.h"
void fn_str_hmodulevalue_0028daec(Arg0Object_352c4b *value, u32 value2)
{
  Frame_0028daec frame;
  u32 result;
  void *aux_ptr;
  LocalView_p2r8_b10_00_0028daec_ptr *object_ptr;
  LocalView_p2r8_b10_00_0028daec_tmp3 *item_ptr;
  LocalView_p2r8_b10_00_0028daec_ptr2 *node_ptr;
  u32 *temp_ptr;
  Vtable_0028daec_ptr2 *record_ptr;
  result = FUN_00259444(value);
  FUN_00289b4c(value2, result);
  item_ptr = GT_LOAD_P(void, value->voidptr_14);
  frame.slot_3c = 0;
  frame.slot_4c = 0;
  frame.slot_48 = 0;
  GT_STORE_P(frame.slot_44 , (void *) (&frame.slot_4c));
  GT_STORE_P(frame.slot_40 , &frame.slot_4c);
  if (item_ptr == 0)
  {
    FUN_00257b7c(gen_str_004adea8);
  }
  FUN_002791f8(item_ptr, frame.slot_50);
  for (object_ptr = GT_LOAD_P(LocalView_p2r8_b10_00_0028daec_ptr, frame.slot_44); ((void *) object_ptr) != (&frame.slot_4c); object_ptr = FUN_0035b100(object_ptr))
  {
    if (GT_LOAD_P(LocalView_p2r8_b10_00_0028daec_tmp3, object_ptr->ptr_14) == 0)
    {
      FUN_00257b7c(gen_str_004aded0);
      item_ptr = 0;
    }
    else
    {
      item_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r8_b10_00_0028daec_tmp3, object_ptr->ptr_14)->voidptr_10);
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
    node_ptr = (void *) GT_LOAD_P(LocalView_p2r8_b10_00_0028daec_tmp3, object_ptr->ptr_14);
    if (item_ptr == aux_ptr)
    {
      if (node_ptr == 0)
      {
        FUN_00257b7c(gen_str_004aded0);
      }
      /* lw v1,(node): the call reads the object's own vtable */
      record_ptr = GT_LOAD_P(Vtable_0028daec_ptr2, node_ptr->ptr_0);
      GT_LOAD_FN(Vcall_0028daec_1, record_ptr->ptr_28)(node_ptr, value2);
    }
    else
    {
      if (node_ptr == 0)
      {
        FUN_00257b7c(gen_str_004aded0);
        item_ptr = 0;
      }
      else
      {
        item_ptr = GT_LOAD_P(void, node_ptr->voidptr_10);
      }
      if (((item_ptr != 0) && (item_ptr->s32_4 != 0)) && (node_ptr->s32_10 != 0))
      {
        if (GT_LOAD_P(LocalView_p2r8_b10_00_0028daec_tmp3, object_ptr->ptr_14) == 0)
        {
          FUN_00257b7c(gen_str_004aded0);
          GT_STORE_P(frame.slot_7c , 0);
        }
        else
        {
          GT_STORE_P(frame.slot_7c , GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r8_b10_00_0028daec_tmp3, object_ptr->ptr_14)->voidptr_10));
        }
        if ((GT_LOAD_P(LocalView_p2r8_b10_00_0028daec_ptr2, frame.slot_7c) == 0) || (GT_LOAD_P(LocalView_p2r8_b10_00_0028daec_ptr2, frame.slot_7c)->s32_4 == 0))
        {
          GT_STORE_P(frame.slot_7c , 0);
        }
        thunk_FUN_32e0_00257ab8(&frame.slot_78, &frame.slot_7c);
        item_ptr = GT_LOAD_P(LocalView_p2r8_b10_00_0028daec_tmp3, frame.slot_78);
        if (GT_LOAD_P(LocalView_p2r8_b10_00_0028daec_tmp3, frame.slot_78) == 0)
        {
          FUN_00257b7c(gen_str_004aded8);
        }
        FUN_0027b8e8(&frame.slot_74, item_ptr, 0, gen_arru8_004adee0);
        FUN_00272724(frame.slot_5c, &frame.slot_74);
        fn_str_mdeclvalue_ca48_00288e2c(&frame.slot_70, value2, frame.slot_5c);
        FUN_00271a88(frame.slot_5c);
        item_ptr = GT_LOAD_P(LocalView_p2r8_b10_00_0028daec_tmp3, frame.slot_78);
        if (frame.slot_70 == 0)
        {
          if (GT_LOAD_P(LocalView_p2r8_b10_00_0028daec_tmp3, frame.slot_78) == 0)
          {
            FUN_00257b7c(gen_str_004aded8);
          }
          result = FUN_00277cc0(item_ptr);
          FUN_56fb_00277544(&frame.slot_6c, result, &frame.slot_78);
          node_ptr = GT_LOAD_P(LocalView_p2r8_b10_00_0028daec_ptr2, frame.slot_6c);
          if (GT_LOAD_P(LocalView_p2r8_b10_00_0028daec_ptr2, frame.slot_6c) == 0)
          {
            FUN_00257b7c(gen_str_004adee4);
            item_ptr = 0;
          }
          else
          {
            record_ptr = (void *) GT_LOAD_P(Vtable_0028daec_ptr2, GT_LOAD_P(LocalView_p2r8_b10_00_0028daec_ptr2, frame.slot_6c)->ptr_0);
          }
          GT_LOAD_FN(Vcall_0028daec_1, record_ptr->ptr_28)(node_ptr, value2);
          FUN_002579ec(&frame.slot_6c);
        }
        FUN_00272724(frame.slot_68, &frame.slot_74);
        item_ptr = GT_LOAD_P(LocalView_p2r8_b10_00_0028daec_tmp3, object_ptr->ptr_14);
        if (item_ptr == 0)
        {
          FUN_00257b7c(gen_str_004aded0);
        }
        result = FUN_00259444(item_ptr);
        FUN_0028c32c(value2, frame.slot_68, result, ((void *) object_ptr) + 0x10);
        FUN_00271a88(frame.slot_68);
        FUN_4202_002579ec(&frame.slot_70);
        temp_ptr = (void *) (((LocalView_p2r8_b10_00_0028daec_tmp3 *) ((void *) GT_LOAD_P(LocalView_p2r8_b10_00_0028daec_tmp3, frame.slot_74) + (-0xc))));
        if (GenNeedsDestroy(GT_LOAD_P(LocalView_p2r8_b10_00_0028daec_tmp3, frame.slot_74), gen_arru32_00570fd0))
        {
          FUN_0038142c(temp_ptr, frame.slot_80);
        }
        FUN_002579ec(&frame.slot_78);
      }
    }
  }

  thunk_FUN_00288174(value2);
  FUN_003fc860(frame.slot_50, frame.slot_48);
  return;
}
