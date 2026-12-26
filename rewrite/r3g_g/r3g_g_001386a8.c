/* GT PSP EBOOT 0x001386a8 - leaf helper */
#include "r3g_g.h"

void r3g_g_001386a8(R4uObj_001386a8_object *object, void *value2, R4uObj_001386a8_object3 *object3, void *value4)
{
  float fval;
  float fval2;
  float fval3;
  float buf[4];
  fval = (float) r3g_callee_0013854c(value2);
  fval2 = (float) r3g_callee_0013854c(value4);
  if (3.1415927f <= (fval - fval2))
  {
    fval2 = fval2 + 6.2831855f;
  }
  else
  {
    if ((-3.1415927f) <= (fval - fval2))
    {
      fval3 = object->f_0;
      goto label_1;
    }
    fval = fval + 6.2831855f;
  }
  fval3 = object->f_0;
  label_1:
  buf[0] = (fval * fval3) + (fval2 * object3->f_0);

  r3g_callee_0013854c(buf);
  return;
}
