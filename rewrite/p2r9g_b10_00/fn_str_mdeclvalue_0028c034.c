/* GT PSP EBOOT 0x0028c034 - leaf helper */
#include "p2r9g_b10_00.h"
void fn_str_mdeclvalue_0028c034(Arg0Object_87d868 *value, s8 value2, void *value3, s32 *object4, s32 *object5)
{
  Frame_0028c034 frame;
  u8 word;
  LocalView_p2r9g_b10_00_0028c034_tmp *object_ptr;
  s32 *aux_ptr;
  u32 result;
  LocalView_p2r9g_b10_00_0028c034_tmp4 *item_ptr;
  LocalView_p2r9g_b10_00_0028c034_tmp4 *node_ptr;
  aux_ptr = object4;
  if ((*object5) != gen_data_004f2fdc)
  {
    aux_ptr = object5;
  }
  FUN_422e_0026572c(frame.slot_40, aux_ptr);
  fn_str_mdeclvalue_e89b_00288e2c(&frame.slot_3c, value, value3);
  if (GT_LOAD_P(LocalView_p2r9g_b10_00_0028c034_obj1, frame.slot_3c) == 0)
  {
    if (((GT_LOAD_P(LocalView_p2r9g_b10_00_NestedView_0028c034_1, value->ptr_70)->s8_8 == '\0') && ((*object4) != gen_data_004f2fa0)) && (value2 == '\0'))
    {
      fn_str_mdeclvalue_52b3_0028ba4c(value, frame.slot_40, 8);
    }
  }
  else
  {
    GT_LOAD_FN(Vcall_0028c034_1, GT_LOAD_P(Vtable_0028c034_obj1, GT_LOAD_P(LocalView_p2r9g_b10_00_0028c034_obj1, frame.slot_3c)->ptr_0)->ptr_18)(frame.slot_38, GT_LOAD_P(LocalView_p2r9g_b10_00_0028c034_obj1, frame.slot_3c));
    if (GT_LOAD_P(LocalView_p2r9g_b10_00_0028c034_tmp, frame.slot_38[0]) != 0)
    {
      if ((*object4) == gen_data_004f2fa0)
      {
        for (object_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b10_00_0028c034_tmp, frame.slot_38[0])->voidptr_30); ((void *) object_ptr) != ((LocalView_p2r9g_b10_00_NestedView_0028c034_2 *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028c034_tmp, frame.slot_38[0])) + 0x28)); object_ptr = (void *) FUN_0035b100(object_ptr))
        {
          item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028c034_tmp4, value->ptr_20);
          if (item_ptr == 0)
          {
            FUN_00257b7c(gen_str_004add54);
          }
          FUN_002aa678(item_ptr, ((void *) object_ptr) + 0x10, &object_ptr->ptr_14);
          if (value2 == '\0')
          {
            node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028c034_tmp4, object_ptr->ptr_14);
            item_ptr = node_ptr;
            if (node_ptr == 0)
            {
              FUN_00257b7c(gen_str_004add60);
              item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028c034_tmp4, object_ptr->ptr_14);
            }
            word = node_ptr->u8_20;
            if (item_ptr == 0)
            {
              FUN_00257b7c(gen_str_004add60);
            }
            item_ptr->u8_20 = 0;
            if (GT_LOAD_P(LocalView_p2r9g_b10_00_0028c034_tmp4, object_ptr->ptr_14) == 0)
            {
              FUN_00257b7c(gen_str_004add60);
              result = 0;
            }
            else
            {
              result = GT_LOAD_P(LocalView_p2r9g_b10_00_0028c034_tmp4, object_ptr->ptr_14)->u32_14;
            }
            fn_str_mdeclvalue_52b3_0028ba4c(value, ((void *) object_ptr) + 0x10, result);
            if (GT_LOAD_P(LocalView_p2r9g_b10_00_0028c034_tmp4, object_ptr->ptr_14) == 0)
            {
              FUN_00257b7c(gen_str_004add60);
              item_ptr->u8_20 = word;
            }
            else
            {
              GT_LOAD_P(LocalView_p2r9g_b10_00_0028c034_tmp4, object_ptr->ptr_14)->u8_20 = word;
            }
          }
        }

      }
      else
      {
        object_ptr = (void *) FUN_00427010((LocalView_p2r9g_b10_00_NestedView_0028c034_2 *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028c034_tmp, frame.slot_38[0])) + 0x24), object4);
        if (GT_LOAD_P(LocalView_p2r9g_b10_00_0028c034_tmp, frame.slot_38[0]) == 0)
        {
          FUN_00257b7c(gen_str_004add54);
        }
        if (((void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028c034_tmp, frame.slot_38[0])) + 0x28)) == object_ptr)
        {
          if ((GT_LOAD_P(LocalView_p2r9g_b10_00_NestedView_0028c034_1, value->ptr_70)->s8_8 == '\0') && (value2 == '\0'))
          {
            fn_str_mdeclvalue_52b3_0028ba4c(value, frame.slot_40, 8);
          }
        }
        else
        {
          item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028c034_tmp4, value->ptr_20);
          if (item_ptr == 0)
          {
            FUN_00257b7c(gen_str_004add54);
          }
          FUN_002aa678(item_ptr, frame.slot_40, &object_ptr->ptr_14);
          if (value2 == '\0')
          {
            node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028c034_tmp4, object_ptr->ptr_14);
            item_ptr = node_ptr;
            if (node_ptr == 0)
            {
              FUN_00257b7c(gen_str_004add60);
              item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b10_00_0028c034_tmp4, object_ptr->ptr_14);
            }
            word = node_ptr->u8_20;
            if (item_ptr == 0)
            {
              FUN_00257b7c(gen_str_004add60);
            }
            item_ptr->u8_20 = 0;
            if (GT_LOAD_P(LocalView_p2r9g_b10_00_0028c034_tmp4, object_ptr->ptr_14) == 0)
            {
              FUN_00257b7c(gen_str_004add60);
              result = 0;
            }
            else
            {
              result = GT_LOAD_P(LocalView_p2r9g_b10_00_0028c034_tmp4, object_ptr->ptr_14)->u32_14;
            }
            fn_str_mdeclvalue_52b3_0028ba4c(value, frame.slot_40, result);
            if (GT_LOAD_P(LocalView_p2r9g_b10_00_0028c034_tmp4, object_ptr->ptr_14) == 0)
            {
              FUN_00257b7c(gen_str_004add60);
              item_ptr->u8_20 = word;
            }
            else
            {
              GT_LOAD_P(LocalView_p2r9g_b10_00_0028c034_tmp4, object_ptr->ptr_14)->u8_20 = word;
            }
          }
        }
      }
    }
    FUN_002579ec(frame.slot_38);
  }
  FUN_002579ec(&frame.slot_3c);
  FUN_1eba_00265d68(frame.slot_40);
  return;
}
