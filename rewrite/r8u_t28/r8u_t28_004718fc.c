/* GT PSP EBOOT 0x004718fc - leaf helper */
#include "r8u_t28.h"

void r8u_t28_004718fc(GenObj_t28_arg0_9eba0d *object, u8 value2)
{
  s32 offset;
  u8 *cursor;
  u32 offset2;
  cursor = (u8 *) GT_LOAD_P(void, object->f_0);
  offset2 = (*((s32 *) (void *) (cursor + (-0xc)))) + 1;
  if (((*((u32 *) (void *) (cursor + (-8)))) < offset2) || (0 < (*((s32 *) (void *) (cursor + (-4))))))
  {
    gen_callee_00471840(object, offset2);
    cursor = (u8 *) GT_LOAD_P(void, object->f_0);
    offset = *((s32 *) (void *) (cursor + (-0xc)));
  }
  else
  {
    offset = *((s32 *) (void *) (cursor + (-0xc)));
  }
  *((u8 *) (cursor + offset)) = value2;
  cursor = (u8 *) GT_LOAD_P(void, object->f_0);
  *((u32 *) (void *) (cursor + (-4))) = 0;
  *((u32 *) (void *) (cursor + (-0xc))) = offset2;
  *((u8 *) (cursor + offset2)) = gen_u8_004d7e28;
  return;
}
