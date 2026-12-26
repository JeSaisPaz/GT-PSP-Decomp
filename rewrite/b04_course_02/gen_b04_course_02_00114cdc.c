/* GT PSP EBOOT 0x00114cdc - leaf helper */
#include "b04_course_02.h"
/* argmask 0x10d: the float arrives in $f12 (forwarded to 0x103a44), object2.. in a0.. */
Arg1Object_b293d0 *gen_b04_course_02_00114cdc(float value_float, Arg1Object_b293d0 *object2, u32 value3, s32 *object4, s32 value5)
{
  u32 value = gt_fpu_bits(value_float);
  s32 state;
  float *aux_ptr;
  s32 offset;
  float value_f;
  (void) value3;
  object2->u32_0 = 0;
  object2->u32_4 = 0;
  object2->u32_8 = 0;
  object2->u32_c = 0;
  if (0 < value5)
  {
    offset = 0;
    aux_ptr = (void *) object2;
    do
    {
      state = *object4;
      offset = offset + 1;
      object4 = (s32 *) (((u8 *) object4) + 4);
      if (state != 0)
      {
        value_f = FUN_00103a44(gt_fpu_from_bits(value), state, gen_u8_004ee12c);
        *aux_ptr = value_f;
      }
      aux_ptr = (void *) (((u8 *) aux_ptr) + 4);
    }
    while (value5 != offset);
  }
  return object2;
}
