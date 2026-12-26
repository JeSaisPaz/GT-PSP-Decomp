/* GT PSP EBOOT 0x002caa8c - leaf helper */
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

extern void sceKernelDelayThread(u32 delay);

void r5_up111_002caa8c(u32 source, GenObj_up111_arg1_dd5718 *input)
{
  s32 tries;
  GenFrame_002caa8c frame;
  void *data_ptr;
  u32 outcome;
  u32 computed;
  void *frame_ptr;
  (void) source;
  data_ptr = callee_00331840(0x40, 0x2000);
  GT_STORE_P(input->f_e4_ptr2 , data_ptr);
  callee_00332018(data_ptr, 0, 0x2000);
  /* PC: stream 0 still carries the menu music while its 1 s fade-out runs on another job. The PSP's disc made the
     film load slower than that; here the open would fail and the film would run silent, at twice the speed, and
     never end. */
  for (tries = 0; (callee_002ec508(0, 2, input->f_e4, 0x2000) < 0) && (tries < 300); tries++)
    sceKernelDelayThread(10000);
  callee_002eca74(input->f_d8, input->f_d8, 0);
  input->f_ed = 1;
  frame.f_1c = 0x2800;
  GT_STORE_P(frame.f_18 , gen_code_002ca6d4);
  frame.f_20 = 0;
  GT_STORE_P(frame.f_14 , input);
  outcome = callee_0032a314(3, 0xffffffff);
  computed = callee_0032a134(outcome);
  frame_ptr = callee_764cc7_0031792c(&frame.f_18, &frame.f_20, computed, 0);
  GT_STORE_P(input->f_e8_ptr1 , frame_ptr);
  return;
}
