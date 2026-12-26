/* GT PSP EBOOT 0x0035e934 - leaf helper */
#include "p2_b13_00.h"
u32 gen_p2_b13_00_0035e934(Arg0Object_c7572b *value, s32 value2, s32 value3, Arg3Object_9266ff *value4, s32 value5, Arg3Object_9266ff *value6, s32 value7, Arg7Object_570bc0 *object8, float fvalue9)
{
  u32 result;
  s32 word;
  if (value->s32_4 == value4->s32_4)
  {
    word = 6;
    if (value7 != (value5 + value2))
    {
      word = 1;
    }
    object8->s32_4 = value3;
    object8->s32_0 = value5;
    if ((-1) < value2)
    {
      object8->s32_c = word;
      return 0;
    }
    result = 0;
    if (value2 == (-2))
    {
      object8->s32_c = 1;
      return 0;
    }
  }
  else
  {
    if ((value5 == value7) && (value->s32_4 == value6->s32_4))
    {
      object8->s32_8 = value3;
      return 0;
    }
    result = GT_LOAD_FN(Vcall_0035e934_1, GT_LOAD_P(Vtable_0035e934_obj1, ((LocalView_p2_b13_00_0035e934_obj1 *) GT_LOAD_P(void, value->voidptr_8))->ptr_0)->ptr_1c)(((LocalView_p2_b13_00_0035e934_obj1 *) GT_LOAD_P(void, value->voidptr_8)), gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), value4, gt_ptr_from_u32(value5), value6, fvalue9);
  }
  return result;
}
