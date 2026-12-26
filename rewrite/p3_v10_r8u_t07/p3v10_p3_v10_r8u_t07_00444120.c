/* GT PSP EBOOT 0x00444120 - leaf helper */
#include "p3_v10_r8u_t07.h"
Arg0Object_39fa80 *p3v10_p3_v10_r8u_t07_00444120(Arg0Object_39fa80 *value, Arg1Object_3d485c *object2, Arg2Object_771824 *value3)
{
  s16 state;
  u32 word;
  void *data_ptr;
  LocalView_p3_v10_r8u_t07_00444120_tmp3 *object_ptr;
  object_ptr = GT_LOAD_P(LocalView_p3_v10_r8u_t07_00444120_tmp3, value3->ptr_c);
  state = GT_LOAD_P(LocalView_p3_v10_r8u_t07_00444120_tmp3, value3->ptr_8)->s16_e8;
  object2->s32_4 = object2->s32_4 + (-1);
  if (object_ptr == 0)
  {
    object2->s16_0 = state;
    if (state == (-1))
    {
      object2->s16_2 = -1;
    }
  }
  else
  {
    object_ptr->s16_e8 = state;
    if (state == (-1))
    {
      object2->s16_2 = ((s16) (((u32) (((s32) (((u8 *) object_ptr) - ((u8 *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p3_v10_r8u_t07_NestedView_00444120_2, object2->ptr_8)->ptr_0)))) >> 4)))) * (-0x1111);
    }
  }
  data_ptr = 0;
  if ((-1) < state)
  {
    data_ptr = ((u8 *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p3_v10_r8u_t07_NestedView_00444120_2, object2->ptr_8)->ptr_0)) + (state * 0xf0);
  }
  word = value3->u32_4;
  GT_STORE_P(value->ptr_c , object_ptr);
  value->u32_4 = word;
  GT_STORE_P(value->ptr_8 , data_ptr);
  return value;
}
