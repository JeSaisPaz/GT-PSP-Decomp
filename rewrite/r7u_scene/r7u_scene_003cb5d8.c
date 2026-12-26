/* GT PSP EBOOT 0x003cb5d8 - leaf helper */
#include "r7u_scene.h"

u8 *r7u_scene_003cb5d8(R7uObj_003cb5d8_object *object, u32 value2)
{
  u8 *tmp;
  u8 buf[16];
  r7u_callee_003b9250(buf, value2);
  tmp = r7u_callee_003ca37c(GT_LOAD_P(void, object->f_0), buf);
  r7u_callee_00314a98(buf);
  return tmp;
}
