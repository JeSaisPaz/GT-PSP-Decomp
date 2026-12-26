/* GT PSP EBOOT 0x00137cdc - leaf helper */
#include "r3g_g.h"

void r3g_g_00137cdc(R4uObj_00137cdc_value *value, R4uObj_00137cdc_object2 *object2, R4uObj_00137cdc_object3 *object3)
{
  float fval;
  float fval2;
  float fval3;
  fval2 = (value->f_54 * 0.00040816327f) - 0.25f;
  if (fval2 < 0.2f)
  {
    fval2 = 0.2f;
  }
  else
    if (1.0f < fval2)
  {
    fval2 = 1.0f;
  }
  fval3 = value->f_34;
  if (fval3 < 0.0f)
  {
    fval3 = -fval3;
  }
  fval = (fval3 - 1.388889f) * 0.144f;
  if (fval < 0.0f)
  {
    fval = 0.0f;
  }
  else
    if (1.0f < fval)
  {
    fval = 1.0f;
  }
  object2->f_0 = (fval2 * fval) * r3g_data_004eea14;
  if (fval3 <= r3g_data_004eea18)
  {
    fval2 = r3g_data_004eea1c;
  }
  else
    if (r3g_data_004eea20 <= fval3)
  {
    fval2 = r3g_data_004eea24;
  }
  else
  {
    fval2 = r3g_data_004eea1c + (((fval3 - r3g_data_004eea18) * (r3g_data_004eea24 - r3g_data_004eea1c)) / (r3g_data_004eea20 - r3g_data_004eea18));
  }
  object3->f_0 = fval2;
  return;
}
