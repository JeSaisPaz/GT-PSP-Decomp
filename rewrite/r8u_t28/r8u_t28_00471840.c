/* GT PSP EBOOT 0x00471840 - leaf helper */
#include "r8u_t28.h"

void r8u_t28_00471840(GenObj_t28_arg0_9eba0d *object, u32 value2)
{
  GenFrame_00471840 frame;
  s32 state;
  u8 *cursor;
  u32 offset;
  u32 *handle;
  void *handle2;
  cursor = GT_LOAD_P(void, object->f_0);
  if ((*((u32 *) (void *) (cursor + (-8)))) == value2)
  {
    if ((*((s32 *) (void *) (cursor + (-4)))) < 1)
    {
      return;
    }
    offset = *((u32 *) (void *) (cursor + (-0xc)));
  }
  else
  {
    offset = *((u32 *) (void *) (cursor + (-0xc)));
  }
  if (value2 < offset)
  {
    value2 = offset;
  }
  handle2 = gen_callee_00470458(cursor + (-0xc), frame.f_20, value2 - offset);
  handle = GT_LOAD_P(void, object->f_0) + (-0xc);
  if (handle == gen_arru32_00573498)
  {
    GT_STORE_P(object->f_0 , handle2);
  }
  else
  {
    state = gen_callee2_0035c804(GT_LOAD_P(void, object->f_0) + (-4), 0xffffffff);
    if (state < 1)
    {
      gen_callee_00360654(handle, frame.f_20);
      GT_STORE_P(object->f_0 , handle2);
    }
    else
    {
      GT_STORE_P(object->f_0 , handle2);
    }
  }
  return;
}
