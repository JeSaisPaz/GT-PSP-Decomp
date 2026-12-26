/* GT PSP EBOOT 0x000c0ae0 - adapted operation */
#include "r2_tail_ops.h"

float r2_tail_000c0ae0_op(GenObj_t04_arg0_be5bdb *arg)
{
  void *cursor;
  cursor = r2_fn_000c09f0();
  return GenMulF((float) (*(((u8 *)( ((((((u32)( GT_LOAD_P(GenObj_t04_GenObjNest_000c0ae0_1, arg->f_18)->f_96))) * 4) + cursor) + 2))))), 0.01f);
}
