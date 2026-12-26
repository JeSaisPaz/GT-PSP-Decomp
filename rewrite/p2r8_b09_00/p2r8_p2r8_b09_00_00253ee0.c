/* GT PSP EBOOT 0x00253ee0 - leaf helper */
#include "p2r8_b09_00.h"
void p2r8_p2r8_b09_00_00253ee0(Arg0Object_e6276a *object)
{
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004ce100);
  if ((((GenCode ) GT_LOAD_FN(Vcall_00253ee0_1, object->ptr_14)) != 0) && (object->u32_c != 0))
  {
    GT_LOAD_FN(Vcall_00253ee0_1, object->ptr_14)(object->u32_c);
  }
  FUN_00257b5c(object);
  return;
}
