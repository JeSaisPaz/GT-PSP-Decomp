/* GT PSP EBOOT 0x0024c198 - leaf helper */
#include "r4u_props.h"

u32 r4u_props_0024c198(u32 value, R4uObj_0024c198_object2 *object2)
{
  u32 word;
  (void) value;
  word = 0x80460006;
  if (object2 != 0)
  {
    r4u_callee_00308778(object2);
    GT_LOAD_FN(R4uVfn_0024c198_1, GT_LOAD_P(R4uVt_0024c198_object2, object2->f_0)->f_4)(object2);
    word = 0;
  }
  return word;
}
