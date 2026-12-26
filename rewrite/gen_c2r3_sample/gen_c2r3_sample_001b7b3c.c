/* GT PSP EBOOT 0x001b7b3c - leaf helper */
#include "gen_c2r3_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u32 gen_c2r3_sample_001b7b3c(GenObj_c2r3_sample_arg0_2e59f1 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004b4f58);
  GT_STORE_P(object->f_38 , gen_tbl_004b50f4);
  gen_callee_00265d68(((void *) object) + 0x58);
  if (GT_LOAD_P(s32, object->f_40) != 0)
  {
    gen_callee_00257930(GT_LOAD_P(s32, object->f_40));
  }
  if (GT_LOAD_P(s32, object->f_3c) != 0)
  {
    gen_callee_00257930(GT_LOAD_P(s32, object->f_3c));
  }
  gen_callee_00179548(&object->f_38);
  return gen_callee_002794e4(object);
}
