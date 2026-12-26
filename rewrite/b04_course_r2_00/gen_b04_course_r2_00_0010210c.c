/* GT PSP EBOOT 0x0010210c - leaf helper */
#include "b04_course_r2_00.h"
void gen_b04_course_r2_00_0010210c(Arg0Object_53dbde *value)
{
  if (value == 0)
  {
    return;
  }
  FUN_002f5010(value, 0);
  FUN_002f53dc(GT_LOAD_P(LocalView_b04_course_r2_00_NestedView_0010210c_1, value->ptr_68)->u32_0, GT_LOAD_P(LocalView_b04_course_r2_00_NestedView_0010210c_1, value->ptr_68), gen_tbl_00486554, 2);
  return;
}
