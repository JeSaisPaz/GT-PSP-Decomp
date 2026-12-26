/* GT PSP EBOOT 0x00451d38 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void r8u_t31_00451d38(GenVtObj_t31_004d7174 *object)
{
  GenVtObj_t31_004d7174 *entry;
  entry = (GenVtObj_t31_004d7174 *) R8U_P(R8U_P(((s32) R8U_A(object)) + (*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenVtObj_t31_004d7174, object->f_0)) + (-0xc)))))));
  GT_STORE_P(entry->f_0 , gen_tbl_004d7174);
  GT_STORE_P(entry->f_8 , gen_tbl_004d7088);
  entry->f_4 = 0;
  gen_callee_0036143c(&entry->f_8);
  return;
}
