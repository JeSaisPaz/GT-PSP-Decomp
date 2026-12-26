/* GT PSP EBOOT 0x0028fd24 - leaf helper */
#include "r5_up75.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up75_0028fd24(GenObj_up75_arg0_eced2d *object, void *value2)
{
  gen_callee_22ae3c_0026d9f0(object);
  GT_STORE_P(object->f_0 , gen_tbl_004cfb28);
  gen_callee_d4a319_00272aa0(((void *) object) + 0x1c);
  gen_callee_2409fa_00290ce8(((void *) object) + 0x20);
  object->f_24 = 0;
  gen_callee_e2eaaf_0028fcc8(object, value2);
  return;
}
