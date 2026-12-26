/* GT PSP EBOOT 0x000c0a40 - adapted operation */
#include "r2_tail_ops.h"
#pragma GCC optimize ("O1")

float r2_tail_000c0a40_op(GenObj_t03_arg0_89142d *arg)
{
  void *cursor;
  cursor = r2_fn_000c09f0();
  return GenMulF((float) (*(((u8 *)( (((((u32)( GT_LOAD_P(GenObj_t03_GenObjNest_000c0a40_1, arg->f_18)->f_96))) * 4) + cursor))))), 0.01f);
}
