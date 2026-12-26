/* GT PSP EBOOT 0x003584b0 - leaf helper */
#include "p2r8_b13_00.h"
Arg1Object_5f35f4 *fn_str_lc_ctype_003584b0(Arg1Object_5f35f4 *object, Arg1Object_5f35f4 *object2)
{
  u8 *cursor;
  u8 word;
  s32 offset;
  u32 result;
  LocalView_p2r8_b13_00_003584b0_tmp3 *object_ptr;
  LocalView_p2r8_b13_00_003584b0_ptr2 *item_ptr;
  void *aux_ptr;
  u32 delta;
  s32 distance;
  void *temp_ptr;
  object_ptr = GT_LOAD_P(LocalView_p2r8_b13_00_003584b0_tmp3, object2->ptr_0);
  GT_STORE_P(object->ptr_0 , (void *) gen_arru8_005734a4);
  item_ptr = GT_LOAD_P(LocalView_p2r8_b13_00_003584b0_ptr2, object_ptr->ptr_10);
  object_ptr = GT_LOAD_P(LocalView_p2r8_b13_00_003584b0_tmp3, item_ptr->ptr_0);
  if (object_ptr == 0)
  {
    fn_str_basic_string_m_replace_aux_00470fac(object, 0, gen_data_00573498, 1, 0x2a);
  }
  else
  {
    if (item_ptr->s32_4 != 0)
    {
      distance = 0;
      do
      {
        distance = distance + 1;
        offset = FUN_f2f9_00331fd8(GT_LOAD_P(LocalView_p2r8_b13_00_003584b0_tmp3, item_ptr->ptr_0), GT_LOAD_P(void, item_ptr->voidptr_4));
        if (offset != 0)
        {
          FUN_00471840(object, 0x80);
          temp_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_00491ed8)));
          result = FUN_9c7e_00331f60(temp_ptr);
          fn_str_basic_string_append_00471af8(object, temp_ptr, result);
          object_ptr = GT_LOAD_P(LocalView_p2r8_b13_00_003584b0_tmp3, object->ptr_0);
          delta = (*((s32 *) (((void *) object_ptr) + (-12)))) + 1;
          if (((*((u32 *) (((void *) object_ptr) + (-8)))) < delta) || (0 < (*((s32 *) (((void *) object_ptr) + (-4))))))
          {
            FUN_00471840(object, delta);
            object_ptr = GT_LOAD_P(LocalView_p2r8_b13_00_003584b0_tmp3, object->ptr_0);
            distance = *((s32 *) (((void *) object_ptr) + (-12)));
          }
          else
          {
            distance = *((s32 *) (((void *) object_ptr) + (-12)));
          }
          *((u8 *) (((void *) object_ptr) + distance)) = 0x3d;
          word = gen_u8_004d7e28;
          object_ptr = GT_LOAD_P(LocalView_p2r8_b13_00_003584b0_tmp3, object->ptr_0);
          *((u32 *) (((u8 *) object_ptr) + (-0xc))) = delta;
          *((u32 *) (((u8 *) object_ptr) + (-4))) = 0;
          *(((u8 *) object_ptr) + delta) = word;
          temp_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r8_b13_00_003584b0_ptr2, GT_LOAD_P(LocalView_p2r8_b13_00_003584b0_tmp3, object2->ptr_0)->ptr_10)->voidptr_0);
          result = FUN_9c7e_00331f60(temp_ptr);
          fn_str_basic_string_append_00471af8(object, temp_ptr, result);
          distance = 4;
          object_ptr = GT_LOAD_P(LocalView_p2r8_b13_00_003584b0_tmp3, object->ptr_0);
          while (1)
          {
            delta = (*((s32 *) (((u8 *) object_ptr) + (-0xc)))) + 1;
            if (((*((u32 *) (((u8 *) object_ptr) + (-8)))) < delta) || (0 < (*((s32 *) (((u8 *) object_ptr) + (-4))))))
            {
              FUN_00471840(object, delta);
              object_ptr = GT_LOAD_P(LocalView_p2r8_b13_00_003584b0_tmp3, object->ptr_0);
              offset = *((s32 *) (((u8 *) object_ptr) + (-0xc)));
            }
            else
            {
              offset = *((s32 *) (((u8 *) object_ptr) + (-0xc)));
            }
            cursor = GT_LOAD_P(void, gen_ptr_00491ed8);
            *(((u8 *) object_ptr) + offset) = 0x3b;
            object_ptr = GT_LOAD_P(LocalView_p2r8_b13_00_003584b0_tmp3, object->ptr_0);
            *((u32 *) (((u8 *) object_ptr) + (-0xc))) = delta;
            *((u32 *) (((u8 *) object_ptr) + (-4))) = 0;
            *(((u8 *) object_ptr) + delta) = word;
            temp_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (cursor + distance)));
            result = FUN_9c7e_00331f60(temp_ptr);
            fn_str_basic_string_append_00471af8(object, temp_ptr, result);
            object_ptr = GT_LOAD_P(LocalView_p2r8_b13_00_003584b0_tmp3, object->ptr_0);
            delta = (*((s32 *) (((void *) object_ptr) + (-0xc)))) + 1;
            if (((*((u32 *) (((void *) object_ptr) + (-8)))) < delta) || (0 < (*((s32 *) (((void *) object_ptr) + (-4))))))
            {
              FUN_00471840(object, delta);
              object_ptr = GT_LOAD_P(LocalView_p2r8_b13_00_003584b0_tmp3, object->ptr_0);
              offset = *((s32 *) (((void *) object_ptr) + (-0xc)));
            }
            else
            {
              offset = *((s32 *) (((void *) object_ptr) + (-0xc)));
            }
            *((u8 *) (((void *) object_ptr) + offset)) = 0x3d;
            object_ptr = GT_LOAD_P(LocalView_p2r8_b13_00_003584b0_tmp3, object->ptr_0);
            *((u32 *) (((void *) object_ptr) + (-0xc))) = delta;
            *((u32 *) (((void *) object_ptr) + (-4))) = 0;
            *((u8 *) (((void *) object_ptr) + delta)) = word;
            temp_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (GT_LOAD_P(u8, GT_LOAD_P(LocalView_p2r8_b13_00_003584b0_tmp3, object2->ptr_0)->ptr_10) + distance)));
            result = FUN_9c7e_00331f60(temp_ptr);
            fn_str_basic_string_append_00471af8(object, temp_ptr, result);
            distance = distance + 4;
            if (distance == 0x18)
              break;
            object_ptr = GT_LOAD_P(LocalView_p2r8_b13_00_003584b0_tmp3, object->ptr_0);
          }

          return object;
        }
        item_ptr = ((void *) item_ptr) + 4;
      }
      while (distance != 5);
    }
    result = FUN_00331f60(object_ptr);
    fn_str_basic_string_assign_00470dd8(object, object_ptr, result);
  }
  return object;
}
