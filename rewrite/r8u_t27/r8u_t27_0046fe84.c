/* GT PSP EBOOT 0x0046fe84 - leaf helper */
#include "r8u_t27.h"

s32 r8u_t27_0046fe84(GenObj_t27_arg0_9eba0d *object, void *value2)
{
  GenFrame_0046fe84 frame;
  u32 offset;
  u32 *handle;
  u32 offset2;
  u8 *cursor;
  s32 result;
  cursor = (u8 *) GT_LOAD_P(void, object->f_0);
  offset2 = *((u32 *) (void *) (cursor + (-0xc)));
  frame.f_30 = offset2;
  offset = (u32) gen_callee_00331f60((u32 *) value2);
  frame.f_2c[0] = offset;
  handle = frame.f_2c;
  if (offset2 <= offset)
  {
    handle = &frame.f_30;
  }
  result = gen_callee_00332170(cursor, (u8 *) value2, (s32) *handle);
  if (result == 0)
  {
    result = (s32) (offset2 - offset);
  }
  return result;
}
