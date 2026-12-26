/* GT PSP EBOOT 0x002514bc - leaf helper */
#include "p2_b09_00.h"
void gen_p2_b09_00_002514bc(Arg0Object_d2a449 *value, Arg1Object_f449d4 *value2, Arg2Object_55ef05 *object3)
{
  u32 state;
  void *aux_ptr;
  s32 word;
  LocalView_p2_b09_00_002514bc_ptr *object_ptr;
  s32 offset;
  void *temp_ptr;
  temp_ptr = GT_LOAD_P(void, value2->voidptr_1c);
  if (value2->s32_1c == 0)
  {
    if (GT_LOAD_P(LocalView_p2_b09_00_NestedView_002514bc_1, value2->ptr_18) == 0)
    {
      FUN_00257b7c(gen_str_004ab634);
      temp_ptr = 0;
    }
    else
    {
      temp_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2_b09_00_NestedView_002514bc_1, value2->ptr_18)->voidptr_c);
    }
  }
  if (value->s32_38 != 0)
  {
    offset = value->s32_38 + (-1);
    if (((void *) GT_LOAD_P(LocalView_p2_b09_00_002514bc_ptr, object3->ptr_0)) != 0)
    {
      state = GT_LOAD_FN(Vcall_002514bc_1, GT_LOAD_P(Vtable_002514bc_obj1, ((LocalView_p2_b09_00_002514bc_obj1 *) GT_LOAD_P(LocalView_p2_b09_00_002514bc_ptr, object3->ptr_0))->ptr_0)->ptr_d8)(((LocalView_p2_b09_00_002514bc_obj1 *) GT_LOAD_P(LocalView_p2_b09_00_002514bc_ptr, object3->ptr_0)));
      object_ptr = GT_LOAD_P(LocalView_p2_b09_00_002514bc_ptr, object3->ptr_0);
      if (state < value->u32_38)
      {
        if (object_ptr == 0)
        {
          FUN_00257b7c(gen_str_004ab60c);
          offset = 0;
        }
        else
        {
          (void) offset;
        }
        offset = GT_LOAD_FN(Vcall_002514bc_2, GT_LOAD_P(Vtable_002514bc_ptr, object_ptr->ptr_0)->ptr_d8)(object_ptr);
        object_ptr = GT_LOAD_P(LocalView_p2_b09_00_002514bc_ptr, object3->ptr_0);
      }
      if (object_ptr == 0)
      {
        FUN_00257b7c(gen_str_004ab60c);
        word = 0;
      }
      else
      {
        (void) word;
      }
      aux_ptr = (void *) GT_LOAD_FN(Vcall_002514bc_3, GT_LOAD_P(Vtable_002514bc_ptr, object_ptr->ptr_0)->ptr_dc)(object_ptr, 0);
      FUN_32b2_00375a88(temp_ptr, aux_ptr, offset);
      FUN_f1a2_00332018((void *) (((u8 *) temp_ptr) + offset), 0, value->s32_38 - offset);
      return;
    }
  }
  return;
}
