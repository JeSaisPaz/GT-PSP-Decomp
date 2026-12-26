/* GT PSP EBOOT 0x003a8284 - leaf helper */
#include "r7u_light.h"

void r7u_light_003a8284(R7uObj_003a8284_object *object, R7uObj_003a8284_object2 *object2, R7uObj_003a8284_object3 *object3)
{
  float fval;
  float fval2;
  float fval3;
  float fval4;
  float fval5;
  float fval6;
  float fval7;
  float fval8;
  float fval9;
  fval3 = object2->f_8;
  fval9 = object2->f_4;
  fval8 = object2->f_0;
  fval = object2->f_c;
  fval4 = object3->f_0;
  fval7 = object3->f_4;
  fval2 = object3->f_8;
  fval6 = ((fval4 * ((0.5f - (fval9 * fval9)) - (fval3 * fval3))) + (fval7 * ((fval8 * fval9) - (fval3 * fval)))) + (fval2 * ((fval8 * fval3) + (fval9 * fval)));
  fval5 = ((fval4 * ((fval8 * fval3) - (fval9 * fval))) + (fval7 * ((fval8 * fval) + (fval9 * fval3)))) + (fval2 * ((0.5f - (fval8 * fval8)) - (fval9 * fval9)));
  fval = ((fval4 * ((fval8 * fval9) + (fval3 * fval))) + (fval7 * ((0.5f - (fval3 * fval3)) - (fval8 * fval8)))) + (fval2 * ((fval9 * fval3) - (fval8 * fval)));
  object->f_0 = fval6 + fval6;
  object->f_8 = fval5 + fval5;
  object->f_4 = fval + fval;
  return;
}
