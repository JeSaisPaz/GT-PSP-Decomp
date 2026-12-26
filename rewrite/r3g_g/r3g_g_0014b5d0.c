/* GT PSP EBOOT 0x0014b5d0 - leaf helper */
#include "r3g_g.h"

void r3g_g_0014b5d0(R4uObj_0014b5d0_value *value)
{
  void *tmp;
  R4uObj_0014b5d0_tmp2 *tmp2;
  tmp2 = GT_LOAD_P(void, value->f_8);
  tmp = GT_LOAD_P(void, value->f_c) + 0x1430;
  r3g_callee_00141664(value, tmp);
  r3g_callee_0015bfbc(value, tmp, tmp2->f_53c < 0.1f);
  return;
}
