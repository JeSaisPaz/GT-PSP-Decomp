/* GT PSP EBOOT 0x0042e210 - leaf helper */
#include "r8u_t32.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u32 r8u_t32_0042e210(u32 value, u32 value2, GenObj_t32_arg2_b56a33 *object3)
{
  GenFrame_0042e210 frame;
  GenFp_0042e210_ptr word;
  GenObj_t32_0042e210_ptr2 *entry;
  (void) value;
  gen_callee_0042d850(value2, frame.f_18);
  entry = GT_LOAD_P(GenObj_t32_0042e210_ptr2, object3->f_0);
  if (entry == 0)
  {
    gen_calleefix1_003885ac(&frame.f_1c, GenBitsF32(frame.f_18[0]));
    if (R8U_A(object3) != R8U_A(&frame.f_1c))
    {
      gen_callee_00257ad8(object3, frame.f_1c);
    }
    return gen_callee_002579ec(&frame.f_1c);
  }
  else
  {
    word = GT_LOAD_FN(GenFp_0042e210_ptr, GT_LOAD_P(GenVt_0042e210_ptr2, entry->f_0)->f_f4);
    gen_calleefix1_003885ac(frame.f_20, GenBitsF32(frame.f_18[0]));
    (*word)(entry, frame.f_20);
    return gen_callee_002579ec(frame.f_20);
  }
}
