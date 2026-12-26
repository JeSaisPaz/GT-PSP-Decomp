/* GT PSP EBOOT 0x00471524 - leaf helper */
#include "r8u_t28.h"

void r8u_t28_00471524(GenObj_t28_arg0_9eba0d *object)
{
  u8 *cursor;
  cursor = GT_LOAD_P(void, object->f_0);
  if (cursor != gen_arru8_005734a4)
  {
    if (0 < (*((s32 *) (void *) (cursor + (-4)))))
    {
      gen_callee2_00470b68(object, 0, 0, 0);
      cursor = GT_LOAD_P(void, object->f_0);
    }
    *((u32 *) (void *) (cursor + (-4))) = 0xffffffff;
  }
  return;
}
