/* GT PSP EBOOT 0x00418e44 - leaf helper */
#include "p2_b16_00.h"
void gen_p2_b16_00_00418e44(Arg0Object_0067bd *value, Arg1Object_d029b4 *value2)
{
  void *aux_ptr;
  LocalView_p2_b16_00_00418e44_tmp2 *object_ptr;
  void *temp_ptr;
  object_ptr = GT_LOAD_P(LocalView_p2_b16_00_00418e44_tmp2, value->ptr_8);
  if (object_ptr == 0)
  {
    object_ptr = GT_LOAD_P(LocalView_p2_b16_00_00418e44_tmp2, value2->ptr_8);
    if (object_ptr != 0)
    {
      GT_STORE_P(value->ptr_8 , object_ptr);
      GT_STORE_P(value->ptr_c , GT_LOAD_P(u8, value2->ptr_c));
      GT_STORE_P(value->ptr_10 , GT_LOAD_P(u8, value2->ptr_10));
      GT_STORE_P(object_ptr->ptr_4 , ((void *) value) + 4);
      GT_STORE_P(value2->ptr_10 , ((void *) value2) + 4);
      GT_STORE_P(value2->ptr_8 , 0);
      GT_STORE_P(value2->ptr_c , ((void *) value2) + 4);
    }
  }
  else
  {
    temp_ptr = ((void *) value) + 4;
    if (GT_LOAD_P(LocalView_p2_b16_00_00418e44_tmp2, value2->ptr_8) == 0)
    {
      GT_STORE_P(value2->ptr_8 , object_ptr);
      GT_STORE_P(value2->ptr_c , GT_LOAD_P(u8, value->ptr_c));
      GT_STORE_P(value2->ptr_10 , GT_LOAD_P(u8, value->ptr_10));
      GT_STORE_P(object_ptr->ptr_4 , ((void *) value2) + 4);
      GT_STORE_P(value->ptr_10 , temp_ptr);
      GT_STORE_P(value->ptr_8 , 0);
      GT_STORE_P(value->ptr_c , temp_ptr);
    }
    else
    {
      GT_STORE_P(value->ptr_8 , GT_LOAD_P(LocalView_p2_b16_00_00418e44_tmp2, value2->ptr_8));
      GT_STORE_P(value2->ptr_8 , object_ptr);
      aux_ptr = GT_LOAD_P(u8, value->ptr_c);
      GT_STORE_P(value->ptr_c , GT_LOAD_P(u8, value2->ptr_c));
      GT_STORE_P(value2->ptr_c , aux_ptr);
      aux_ptr = GT_LOAD_P(u8, value->ptr_10);
      GT_STORE_P(value->ptr_10 , GT_LOAD_P(u8, value2->ptr_10));
      GT_STORE_P(value2->ptr_10 , aux_ptr);
      GT_STORE_P(GT_LOAD_P(LocalView_p2_b16_00_00418e44_tmp2, value->ptr_8)->ptr_4 , temp_ptr);
      GT_STORE_P(GT_LOAD_P(LocalView_p2_b16_00_00418e44_tmp2, value2->ptr_8)->ptr_4 , ((void *) value2) + 4);
    }
  }
  aux_ptr = GT_LOAD_P(void, value->voidptr_14);
  GT_STORE_P(value->ptr_14 , GT_LOAD_P(void, value2->voidptr_14));
  GT_STORE_P(value2->ptr_14 , aux_ptr);
  return;
}
