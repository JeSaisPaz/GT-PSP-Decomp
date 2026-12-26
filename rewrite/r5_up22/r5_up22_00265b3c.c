/* GT PSP EBOOT 0x00265b3c - leaf helper */
#include "r5_up22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

void r5_up22_00265b3c(GenObj_up22_arg0_5d3dec *object, s8 *object2)
{
  GenFrame_00265b3c frame;
  void *handle;
  object->f_0 = 0;
  if (object2 == 0)
  {
    label_1:
    object->f_0 = gen_data_004fb0e0;

  }
  else
  {
    if ((*object2) == '\0')
      goto label_1;
    gen_callee_fedb89_00381eb8(frame.f_1c, object2, frame.f_1f);
    handle = gen_callee_bc50e7_002a8af8(gen_arru8_004fb060, frame.f_1c);
    GT_STORE_P(object->f_0_ptr2 , (void *) handle);
    if (((GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((gt_xadd_0035c804(GT_LOAD_P(u8, frame.f_1c[0]) + (-4), 0xffffffff) < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc), &frame.f_20);
      handle = (void *) GT_LOAD_P(void, object->f_0_ptr1);
      goto label_2;
    }
  }
  handle = (void *) GT_LOAD_P(void, object->f_0_ptr1);
  label_2:
  if (handle != 0)
  {
    gen_callee_1130ff_00265638(handle);
  }

  return;
}
