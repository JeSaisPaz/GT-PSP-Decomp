/* GT PSP EBOOT 0x0044bf60 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void r8u_t31_0044bf60(GenObj_t31_arg0_aee59d *object, u32 value2, u32 value3, void *value4)
{
  u8 word;
  u8 result;
  s8 offset;
  u32 result2;
  s32 offset2;
  u32 word2;
  u32 *handle;
  for (; 3 < value2; value2 = value2 - 4)
  {
    result2 = gen_callee_0031aef0(value3);
    word2 = object->f_0;
    offset2 = gen_callee_0033637c(value4);
    result2 = (result2 ^ ((((word2 << 0x18) | (((word2 >> 8) & 0xff) << 0x10)) | (((word2 >> 0x10) & 0xff) << 8)) | (word2 >> 0x18))) - offset2;
    object->f_0 = (((result2 * 0x1000000) | (((result2 >> 8) & 0xff) << 0x10)) | (((result2 >> 0x10) & 0xff) << 8)) | (result2 >> 0x18);
    object = R8U_P(R8U_A((void *) object) + 4);
  }

  if (value2 != 0)
  {
    handle = (u32 *) R8U_P(R8U_P(((s32) R8U_A(object)) + value2));
    word = (u8) object->f_0;
    while (1)
    {
      result = gen_callee_0031aef0(value3);
      offset = gen_callee_0033637c(value4);
      object->f_0_u8 = (word ^ result) - offset;
      object = (GenObj_t31_arg0_aee59d *) R8U_P(R8U_P(((s32) R8U_A(object)) + 1));
      if (R8U_A(handle) == R8U_A(object))
        break;
      word = object->f_0_u8;
    }

  }
  return;
}
