/* GT PSP EBOOT 0x00308880 - leaf helper */
#include "p2_b12_00.h"
s32 gen_p2_b12_00_00308880(Arg0Object_24d604 *value)
{
  LocalView_p2_b12_00_00308880_ptr *object_ptr;
  s32 state;
  object_ptr = FUN_0030843c(value);
  state = -1;   /* v1 = -1 in the beqz delay slot: the result when there is no object */
  if ((object_ptr != 0) && ((state = GT_LOAD_FN(Vcall_00308880_1, GT_LOAD_P(Vtable_00308880_ptr, object_ptr->ptr_0)->ptr_7c)(object_ptr, value), (-1) < state)))
  {
    value->u8_16 = 1;
  }
  return state;
}
