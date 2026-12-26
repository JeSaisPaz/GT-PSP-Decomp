/* GT PSP EBOOT 0x000a508c - leaf helper */
#include "r2_rem_ops.h"

float r2_rem_000a508c_op(GenObj_rem_arg0_c61586 *value, s32 value2)
{
  float fvalue;
  if (GT_LOAD_P(void, value->f_c) == 0)
  {
    return 0.0f;
  }
  fvalue = gen_callee_00151a3c(value->f_34, GT_LOAD_P(void, value->f_c), (s32) (*((s8 *) (((void *) (((void *) value) + value2)) + 0x14))));
  return fvalue;
}
