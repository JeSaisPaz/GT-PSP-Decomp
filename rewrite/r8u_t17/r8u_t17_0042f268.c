/* GT PSP EBOOT 0x0042f268 - leaf helper */
#include "r8u_t17.h"

void r8u_t17_0042f268(u32 value, u32 value2, GenObj_t17_arg2_c1aa13 *object3)
{
  GenFrame_0042f268 frame;
  s32 state;
  GenFp_0042f268_ptr word;
  u32 *handle;
  GenObj_t17_0042f268_ptr3 *entry;
  (void) value;
  GT_STORE_P(frame.f_24 , gen_arru8_00570fdc);
  gen_callee_0042eaac(value2, &frame.f_24);
  entry = GT_LOAD_P(GenObj_t17_0042f268_ptr3, object3->f_0);
  if (entry == 0)
  {
    gen_callee_002692d4(&frame.f_28, &frame.f_24);
    if (((void *) object3) != (&frame.f_28))
    {
      gen_callee2_00257ad8(object3, frame.f_28);
    }
    gen_callee_002579ec(&frame.f_28);
  }
  else
  {
    word = GT_LOAD_FN(GenFp_0042f268_ptr, GT_LOAD_P(GenVt_0042f268_ptr3, entry->f_0)->f_f4);
    gen_callee_002692d4(frame.f_2c, &frame.f_24);
    (*word)(entry, frame.f_2c);
    gen_callee_002579ec(frame.f_2c);
  }
  handle = GT_LOAD_P(void, frame.f_24) + (-0xc);
  if ((handle != gen_arru32_00570fd0) && ((state = gen_callee2_0035c804(GT_LOAD_P(void, frame.f_24) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_0038142c(handle, frame.f_30);
  }
  return;
}
