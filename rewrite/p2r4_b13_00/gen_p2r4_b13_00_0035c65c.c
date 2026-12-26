/* GT PSP EBOOT 0x0035c65c - leaf helper */
#include "p2r4_b13_00.h"
s32 gen_p2r4_b13_00_0035c65c(Arg0Object_1450aa *object, Arg1Object_305eb5 *object2)
{
  u8 *aux_ptr;
  u8 *temp_ptr;
  u32 offset;
  u32 state;
  s32 delta;
  if (((void *) GT_LOAD_P(LocalView_p2r4_b13_00_NestedView_0035c65c_1, object->ptr_8)) < GT_LOAD_P(void, object->voidptr_c))
  {
    offset = (u32) GT_LOAD_P(LocalView_p2r4_b13_00_NestedView_0035c65c_1, object->ptr_8)->u8_0;
  }
  else
  {
    offset = GT_LOAD_FN(Vcall_0035c65c_1, GT_LOAD_P(Vtable_0035c65c_object, object->ptr_0)->ptr_24)(object, 0);
  }
  delta = 0;
  while (1)
  {
    if (offset == 0xffffffff)
    {
      return delta;
    }
    aux_ptr = (void *) GT_LOAD_P(void, object->voidptr_c);
    while (1)
    {
      state = aux_ptr - ((u8 *) GT_LOAD_P(LocalView_p2r4_b13_00_NestedView_0035c65c_1, object->ptr_8));
      if (state < 2)
        break;
      offset = GT_LOAD_FN(Vcall_0035c65c_2, GT_LOAD_P(Vtable_0035c65c_object2, object2->ptr_0)->ptr_30)(object2, GT_LOAD_P(LocalView_p2r4_b13_00_NestedView_0035c65c_1, object->ptr_8), state);
      delta = delta + offset;
      GT_STORE_P(object->ptr_8 , (LocalView_p2r4_b13_00_NestedView_0035c65c_1 *) (((u8 *) GT_LOAD_P(LocalView_p2r4_b13_00_NestedView_0035c65c_1, object->ptr_8)) + (s32) offset));
      if ((offset < state) || ((offset = GT_LOAD_FN(Vcall_0035c65c_1, GT_LOAD_P(Vtable_0035c65c_object, object->ptr_0)->ptr_24)(object, 0), offset == 0xffffffff)))
      {
        return delta;
      }
      aux_ptr = (void *) GT_LOAD_P(void, object->voidptr_c);
    }

    if (((void *) GT_LOAD_P(LocalView_p2r4_b13_00_NestedView_0035c65c_1, object2->ptr_14)) < GT_LOAD_P(void, object2->voidptr_18))
    {
      GT_LOAD_P(LocalView_p2r4_b13_00_NestedView_0035c65c_1, object2->ptr_14)->u8_0 = (s8) offset;
      offset = offset & 0xff;
      GT_STORE_P(object2->ptr_14 , (LocalView_p2r4_b13_00_NestedView_0035c65c_1 *) (((u8 *) GT_LOAD_P(LocalView_p2r4_b13_00_NestedView_0035c65c_1, object2->ptr_14)) + 1));
    }
    else
    {
      offset = GT_LOAD_FN(Vcall_0035c65c_3, GT_LOAD_P(Vtable_0035c65c_object2, object2->ptr_0)->ptr_34)(object2, offset & 0xff);
    }
    if (offset == 0xffffffff)
      break;
    temp_ptr = (void *) GT_LOAD_P(LocalView_p2r4_b13_00_NestedView_0035c65c_1, object->ptr_8);
    delta = delta + 1;
    if (((void *) temp_ptr) < GT_LOAD_P(void, object->voidptr_c))
    {
      state = (u32) (*temp_ptr);
      GT_STORE_P(object->ptr_8 , (LocalView_p2r4_b13_00_NestedView_0035c65c_1 *) (temp_ptr + 1));
    }
    else
    {
      state = GT_LOAD_FN(Vcall_0035c65c_1, GT_LOAD_P(Vtable_0035c65c_object, object->ptr_0)->ptr_28)(object, 0);
    }
    offset = 0xffffffff;
    if (state != 0xffffffff)
    {
      if (((void *) GT_LOAD_P(LocalView_p2r4_b13_00_NestedView_0035c65c_1, object->ptr_8)) < GT_LOAD_P(void, object->voidptr_c))
      {
        offset = (u32) GT_LOAD_P(LocalView_p2r4_b13_00_NestedView_0035c65c_1, object->ptr_8)->u8_0;
      }
      else
      {
        offset = GT_LOAD_FN(Vcall_0035c65c_1, GT_LOAD_P(Vtable_0035c65c_object, object->ptr_0)->ptr_24)(object, object2);
      }
    }
  }

  return delta;
}
