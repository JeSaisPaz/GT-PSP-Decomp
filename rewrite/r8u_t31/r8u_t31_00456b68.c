/* GT PSP EBOOT 0x00456b68 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void r8u_t31_00456b68(GenObj_t31_arg0_c6837e *object)
{
  u32 state;
  state = gen_callee_003582b0(gen_arrs32_00573478);
  if ((GT_LOAD_P(GenObj_t31_GenObjNest_00456b68_1, object->f_0)->f_8 <= state) || ((*((s32 *) R8U_P(R8U_P((state * 4) + GT_LOAD_P(GenObj_t31_GenObjNest_00456b68_1, object->f_0)->f_4)))) == 0))
  {
    gen_callee_003569fc();
  }
  return;
}
