/* GT PSP EBOOT 0x002ca5cc - leaf helper */
#include "r5_up111.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

void r5_up111_002ca5cc(u32 source, GenObj_up111_arg1_4bdd85 *input)
{
  GenFrame_002ca5cc frame;
  u8 status;
  u8 lock_status;
  s32 match_status;
  void *data_ptr;
  float fvalue;
  (void) source;
  data_ptr = ((void *) input) + 0x80;
  while (1)
  {
    callee_a875ed_003304e0(data_ptr);
    status = input->f_ed;
    lock_status = input->f_ec;
    callee_bdf83c_0033057c(data_ptr);
    if (status == '\0')
    {
      return;
    }
    if (lock_status != '\0')
    {
      callee_00324c44(((void *) input) + 0x28);
    }
    match_status = callee_0032050c(input->f_a8);
    if (match_status == (-1))
      break;
    callee_0032032c(input->f_a8, frame.f_2030, 1);
    callee_002eca74(input->f_d8, input->f_d8, 0);
    callee_002ecb78(0, frame.f_2030, frame.f_30, 1);
    callee_a875ed_003304e0(data_ptr);
    fvalue = GenSubF(input->f_d8, input->f_dc);
    input->f_e0 = frame.f_2c;
    input->f_d8 = fvalue;
    if (fvalue < 0.0f)
    {
      input->f_dc = GenBitsF32((u32) 0);
    }
    callee_bdf83c_0033057c(data_ptr);
  }

  return;
}
