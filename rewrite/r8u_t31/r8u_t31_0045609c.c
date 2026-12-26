/* GT PSP EBOOT 0x0045609c - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void r8u_t31_0045609c(GenVtObj_t31_004d77f0 *object)
{
  void *handle;
  GenVtObj_t31_004d77f0 *entry;
  s32 state;
  GT_STORE_P(object->f_0 , gen_tbl_004d77f0);
  state = object->f_10;
  handle = gen_callee_00358274();
  if (state == R8U_A(handle))
  {
    entry = GT_LOAD_P(GenVtObj_t31_004d77f0, object->f_8);
  }
  else
    if (object->f_10 == 0)
  {
    entry = GT_LOAD_P(GenVtObj_t31_004d77f0, object->f_8);
  }
  else
  {
    gen_callee_0035dfc0(object->f_10);
    entry = GT_LOAD_P(GenVtObj_t31_004d77f0, object->f_8);
  }
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_0045609c_1, GT_LOAD_P(GenVt_0045609c_ptr, entry->f_0)->f_4)(entry);
  }
  gen_callee_0035dbc8(R8U_P(R8U_A((void *) object) + 0xc));
  gen_callee_00358280(object);
  return;
}
