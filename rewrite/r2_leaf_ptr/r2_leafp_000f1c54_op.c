/* GT PSP EBOOT 0x000f1c54 - adapted operation */
#include "r2_leaf_ptr.h"

void r2_leafp_000f1c54_op(u32 arg, GT_PTR32(void) *ctx_b, GenObj_mech_lp_arg2_6921dc *arg_c)
{
  (void) arg;
  if (GT_LOAD_P(GenObj_mech_lp_GenObjNest_000f1c54_1, arg_c->f_104) == 0)
  {
    GT_STORE_P(*ctx_b, GT_LOAD_P(GenObj_mech_lp_GenObjNest_000f1c54_2, arg_c->f_108));
  }
  else
  {
    GT_STORE_P(GT_LOAD_P(GenObj_mech_lp_GenObjNest_000f1c54_1, arg_c->f_104)->f_108 , GT_LOAD_P(GenObj_mech_lp_GenObjNest_000f1c54_2, arg_c->f_108));
  }
  if (GT_LOAD_P(GenObj_mech_lp_GenObjNest_000f1c54_2, arg_c->f_108) == 0)
  {
    GT_STORE_P(arg_c->f_104 , 0);
  }
  else
  {
    GT_STORE_P(GT_LOAD_P(GenObj_mech_lp_GenObjNest_000f1c54_2, arg_c->f_108)->f_104 , GT_LOAD_P(GenObj_mech_lp_GenObjNest_000f1c54_1, arg_c->f_104));
    GT_STORE_P(arg_c->f_104 , 0);
  }
  GT_STORE_P(arg_c->f_108 , 0);
  return;
}
