/* GT PSP EBOOT 0x003fd2fc - leaf helper */
#include "gen_bulk2_3d_m.h"

void gen_3d_m_003fd2fc(u32 value, GenObj_3d_m_arg1_1940b0 *value2)
{
  GenFrame_003fd2fc frame;
  s32 state;
  u32 *handle;
  void *handle2;
  while (value2 != 0)
  {
    gen_3d_m_003fd2fc(value, GT_LOAD_P(void, value2->f_c));
    handle2 = GT_LOAD_P(void, value2->f_8);
    gen_callee_002579ec(((void *) value2) + 0x18);
    handle = ((void *) GT_LOAD_P(void, value2->f_10)) + (-0xc);
    if ((handle != gen_arru32_00570fd0) && ((state = gen_callee_0035c804(((void *) GT_LOAD_P(void, value2->f_10)) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_0038142c(handle, frame.f_30);
    }
    gen_callee_00257c54(value2, 0x1c, 4);
    value2 = handle2;
  }

  return;
}
