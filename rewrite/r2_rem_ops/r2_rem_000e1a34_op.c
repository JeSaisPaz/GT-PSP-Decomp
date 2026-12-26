/* GT PSP EBOOT 0x000e1a34 - leaf helper */
#include "r2_rem_ops.h"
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

void r2_rem_000e1a34_op(GenObj_rem_arg0_1ac6ae *object)
{
  GenObj_rem_000e1a34_ptr *entry;
  GenObj_rem_000e1a34_tmp *entry2;
  gen_callee_355210_000e19a0(object);
  gen_callee_34f713_000e17cc(object);
  if (GT_LOAD_P(GenObj_rem_arg0_1ac6ae, object->f_0)->f_a4 != 0)
  {
    gen_callee_1bd57e_0032a2b8(20000);
    entry2 = (void *) GT_LOAD_P(GenObj_rem_arg0_1ac6ae, object->f_0);
    entry = (void *) GT_LOAD_P(void, entry2->f_a4_ptr);
    if (entry != 0)
    {
      GT_LOAD_FN(GenVfn_000e1a34_1, GT_LOAD_P(GenVt_000e1a34_ptr, entry->f_0)->f_2c)(entry);
      GT_LOAD_P(GenObj_rem_arg0_1ac6ae, object->f_0)->f_a4 = 0;
      entry2 = (void *) GT_LOAD_P(GenObj_rem_arg0_1ac6ae, object->f_0);
    }
    entry2->f_a4 = 0;
  }
  entry = GT_LOAD_P(GenObj_rem_000e1a34_ptr, object->f_4);
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_000e1a34_1, GT_LOAD_P(GenVt_000e1a34_ptr, entry->f_0)->f_4)(entry);
  }
  object = GT_LOAD_P(GenObj_rem_arg0_1ac6ae, object->f_0);
  if (object == 0)
  {
    return;
  }
  GT_LOAD_FN(GenVfn_000e1a34_1, ((GenVt_000e1a34_object *) ((void *) GT_LOAD_P(GenObj_rem_arg0_1ac6ae, object->f_0)))->f_4)(object);
  return;
}
