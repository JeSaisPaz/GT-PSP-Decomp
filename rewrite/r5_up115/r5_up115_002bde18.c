/* GT PSP EBOOT 0x002bde18 - leaf helper */
#include "r5_up115.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

void r5_up115_002bde18(GenObj_up115_arg0_c3fb54 *source_object, GenObj_up115_arg1_1b508e *target_object)
{
  GT_STORE_P(source_object->f_0 , gen_tbl_004d2530);
  callee_d7addf_002be63c(((void *) source_object) + 4);
  source_object->f_3c = 0;
  GT_STORE_P(source_object->f_30_ptr3 , (void *) target_object);
  source_object->f_3c_u32 = source_object->f_3c_u32 & 0xfffeffff;
  source_object->f_38 = 0;
  source_object->f_40 = 0;
  if (target_object->f_0 == 0x45565346)
  {
    if (((s16) target_object->f_8) == (-2))
    {
      GT_STORE_P(source_object->f_34_ptr , ((u8 *) target_object) + target_object->f_c);
      return;
    }
    source_object->f_34 = 0;
  }
  else
  {
    source_object->f_34 = 0;
  }
  source_object->f_30_u32 = 0;
  return;
}
