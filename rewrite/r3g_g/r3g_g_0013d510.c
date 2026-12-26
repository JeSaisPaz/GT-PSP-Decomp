/* GT PSP EBOOT 0x0013d510 - leaf helper */
#include "r3g_g.h"

void r3g_g_0013d510(R4uObj_0013d510_value *value, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, float fvalue8, float fvalue9)
{
  R4uObj_0013d510_tmp *tmp;
  R4uObj_0013d510_tmp2 *tmp2;
  tmp = GT_LOAD_P(void, value->f_8);
  tmp2 = GT_LOAD_P(void, value->f_c);
  tmp->f_c = 0;
  tmp->f_578 = 0;
  tmp->f_69d = 0;
  tmp->f_69e = 0;
  r3g_callee_0013d06c(fvalue6, fvalue7, fvalue8, fvalue9, value, value2, value3, value4, ((value5 == 0) || (value5 == 8)) ? 2 : 0);
  r3g_callee_0013cbf8(value);
  r3g_callee_0013cba8(value);
  r3g_callee_00153b18(value);
  r3g_callee_00145984(value, 0);
  if (0.0f < tmp2->f_1470)
  {
    tmp->f_5bc = tmp2->f_1474;
  }
  else
  {
    tmp->f_5bc = 0;
  }
  tmp->f_5c0 = 0;
  tmp->f_5b8 = 0;
  r3g_callee_00153148(value);
  r3g_callee_001441b8(value);
  r3g_callee_0015145c(value);
  tmp->f_d = 0;
  tmp->f_f = 0;
  r3g_callee_00141654(tmp);
  r3g_callee_0013aec4(value);
  if (tmp2->f_52 == '\b')
  {
    r3g_callee_00150aec(value);
  }
  r3g_callee_0015461c(value);
  r3g_callee_00145dc4(value);
  return;
}
