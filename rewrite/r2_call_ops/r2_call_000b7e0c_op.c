/* GT PSP EBOOT 0x000b7e0c - read keyed object float field */
#include "r2_call_ops.h"

float r2_call_000b7e0c_op(u32 ignored, u32 key)
{
  GenObj_mech_co_000b7e0c_tmp *object;
  float result = 0.0f;

  (void) ignored;
  if (r2_fn_000b7c40(key) != 0)
  {
    object = r2_fn_000b7db8(key);
    result = GenBitsF32((u32) object->f_14);
  }
  return result;
}
