/* GT PSP EBOOT 0x002c9404 - leaf helper */
#include "r5_up111.h"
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

void r5_up111_002c9404(u32 source, GenObj_up111_arg1_c4c991 *input)
{
  s32 status;
  (void) source;
  status = input->f_e4;
  input->f_e4_u32 = 0;
  if (status == 0)
  {
    return;
  }
  callee_a875ed_003304e0(((void *) input) + 0x84);
  input->f_e8 = 0;
  callee_bdf83c_0033057c(((void *) input) + 0x84);
  callee_00330888(input);
  if (GT_LOAD_P(GenObj_up111_GenObjNest_002c9404_1, input->f_ac)->f_18 == GT_LOAD_P(GenObj_up111_GenObjNest_002c9404_1, input->f_ac)->f_c)
  {
    callee_00330c1c(input);
  }
  callee_00330b24(input);
  callee_0031799c(status);
  return;
}
