/* GT PSP EBOOT 0x00384374 - leaf helper */
#include "gen_bulk2_33_n.h"

u32 gen_33_n_00384374(GenVtObj_33_n_004b7ce8 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004b6f98);
  gen_callee_002579ec(((void *) object) + 0x34);
  gen_callee_002579ec(((void *) object) + 0x30);
  gen_callee_002579ec(((void *) object) + 0x2c);
  gen_callee_002579ec(((void *) object) + 0x28);
  gen_callee_002579ec(((void *) object) + 0x24);
  gen_callee_002579ec(((void *) object) + 0x20);
  gen_callee2_002579ec(((void *) object) + 20);
  return gen_callee_002740b0(object);
}
