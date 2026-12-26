/* GT PSP EBOOT 0x0009d444 - leaf helper */
#include "g2m_b02.h"
#include "../include/gt_fpu.h"
void gen_g2m_b02_0009d444(float value_f, s32 value2, s32 value3, Arg3Object_8db6ac *value4)
{
  s32 result;
  result = 0;
  if (value3 != (-1))
  {
    result = value4->s32_8 + ((*((s16 *) (((u8 *) GT_LOAD_P(void, value4->voidptr_10)) + (value3 * 2)))) * 0x430);
  }
  if (GT_LOAD_FN(Vcall_0009d444_1, value4->ptr_24) != 0)
  {
    GT_LOAD_FN(Vcall_0009d444_1, value4->ptr_24)(value_f, value2, value3, value4->s32_8 + ((*((s16 *) (((u8 *) GT_LOAD_P(void, value4->voidptr_10)) + (value2 * 2)))) * 0x430), result, value4->u32_28);
  }
  if (GT_LOAD_FN(Vcall_0009d444_2, value4->ptr_2c) == 0)
  {
    return;
  }
  GT_LOAD_FN(Vcall_0009d444_2, value4->ptr_2c)(value_f, value2, value3, value4->u32_30);
  return;
}
