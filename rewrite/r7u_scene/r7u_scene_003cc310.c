/* GT PSP EBOOT 0x003cc310 - leaf helper */
#include "r7u_scene.h"

R7uObj_003cc310_object *r7u_scene_003cc310(R7uObj_003cc310_object *object, R7uObj_003cc310_value2 *value2)
{
  u32 tmp;
  s32 tmp2;
  s32 tmp3;
  R7uObj_003cc310_tmp4 *tmp4;
  tmp4 = GT_LOAD_P(void, value2->f_24);
  GT_STORE_P(object->f_4 , tmp4);
  if (tmp4 != 0)
  {
    do
    {
      tmp2 = tmp4->f_4;
      if (tmp2 == 0)
      {
        tmp = value2->f_20;
        goto label_1;
      }
      tmp3 = tmp4->f_4;
      if (tmp2 == tmp3)
      {
        tmp4->f_4 = tmp2 + 1;
      }
    }
    while (tmp3 != tmp2);
  }
  tmp = value2->f_20;
  label_1:
  object->f_0 = tmp;

  return object;
}
