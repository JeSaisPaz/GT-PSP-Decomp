/* GT PSP EBOOT 0x00471efc - leaf helper */
#include "r8u_t28.h"

GT_PTR32(u8) *r8u_t28_00471efc(GT_PTR32(u8) *object, GT_PTR32(u8) *object2)
{
  GenFrame_00471efc frame;
  s32 state;
  u8 *cursor;
  u8 *cursor2;
  u8 *handle;
  cursor = GT_LOAD_P(u8, *object);
  cursor2 = GT_LOAD_P(u8, *object2);
  handle = cursor2 + (-0xc);
  if ((void *) (cursor + (-0xc)) != (void *) handle)
  {
    if (*((s32 *) (void *) (cursor2 + (-4))) < 0)
    {
      cursor2 = (u8 *) gen_callee_00470458(handle, frame.f_30, 0);
      cursor = GT_LOAD_P(u8, *object);
    }
    else if ((void *) handle != (void *) gen_arru32_00573498)
    {
      gen_callee3_0035c804(cursor2 + (-4), 1);
      cursor = GT_LOAD_P(u8, *object);
    }
    if ((void *) (cursor + (-0xc)) == (void *) gen_arru32_00573498)
    {
      GT_STORE_P(*object, cursor2);
    }
    else
    {
      state = gen_callee3_0035c804(cursor + (-4), 0xffffffff);
      if (state < 1)
      {
        gen_callee_00360654((void *) (cursor + (-0xc)), frame.f_30);
        GT_STORE_P(*object, cursor2);
      }
      else
      {
        GT_STORE_P(*object, cursor2);
      }
    }
  }
  return object;
}
