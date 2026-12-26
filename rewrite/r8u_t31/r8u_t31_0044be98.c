/* GT PSP EBOOT 0x0044be98 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void r8u_t31_0044be98(GenObj_t31_arg0_aee59d *object, u32 value2, u32 value3, void *value4)
{
  u8 result;
  s8 offset;
  u32 result2;
  s32 offset2;
  u32 word;
  u32 *handle;
  for (; 3 < value2; value2 = value2 - 4)
  {
    result2 = gen_callee_0031aef0(value3);
    offset2 = gen_callee_0033637c(value4);
    word = object->f_0;
    result2 = result2 ^ (offset2 + ((((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18)));
    object->f_0 = (((result2 << 0x18) | (((result2 >> 8) & 0xff) << 0x10)) | (((result2 >> 0x10) & 0xff) << 8)) | (result2 >> 0x18);
    object = R8U_P(R8U_A((void *) object) + 4);
  }

  if (value2 != 0)
  {
    handle = (u32 *) R8U_P(R8U_P(((s32) R8U_A(object)) + value2));
    do
    {
      result = gen_callee_0031aef0(value3);
      offset = gen_callee_0033637c(value4);
      object->f_0_u8 = (offset + ((u8) object->f_0)) ^ result;
      object = (GenObj_t31_arg0_aee59d *) R8U_P(R8U_P(((s32) R8U_A(object)) + 1));
    }
    while (R8U_A(handle) != R8U_A(object));
  }
  return;
}
