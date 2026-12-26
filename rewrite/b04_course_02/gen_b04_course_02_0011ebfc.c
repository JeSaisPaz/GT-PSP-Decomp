/* GT PSP EBOOT 0x0011ebfc - leaf helper */
#include "b04_course_02.h"
void gen_b04_course_02_0011ebfc(Arg0Object_94f72c *object, u32 value2, u32 value3)
{
  u8 *object_bytes = (u8 *) object;
  (void) value2;
  FUN_00121fe4(object, value2);
  GT_STORE_P(object->ptr_0 , gen_tbl_004c1ec0);
  FUN_00122398(((void *) object) + 0x1c);
  FUN_00122398(((void *) object) + 0x48);
  FUN_00122398(((void *) object) + 0x74);
  FUN_00122398(((void *) object) + 0xa0);
  FUN_00122398(((void *) object) + 0xcc);
  object->u32_8 = value3;
  FUN_00122488(((void *) object) + 0x1c, gen_arrs32_004d9d08, 1, 0, 0, 0, 0.0f, 0.0f, 0.0f);
  FUN_00122488((Arg0Object_94f72c *) (object_bytes + 72), gen_arrs32_004d9cd8, 1, 0, 0, 0, 0.0f, 0.0f, 0.0f);
  FUN_00122488((Arg0Object_94f72c *) (object_bytes + 116), gen_arrs32_004d9cf0, 1, 0, 0, 0, 0.0f, 0.0f, 0.0f);
  FUN_00122488((Arg0Object_94f72c *) (object_bytes + 160), gen_arrs32_004d9cf0, 1, 0, 0, 0, 0.0f, 0.0f, 0.0f);
  FUN_00122488((Arg0Object_94f72c *) (object_bytes + 204), gen_arrs32_004d9cf0, 1, 0, 0, 0, 0.0f, 0.0f, 0.0f);
  return;
}
