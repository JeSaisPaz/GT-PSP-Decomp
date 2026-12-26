/* GT PSP EBOOT 0x0032f080 - leaf helper */
#include "gen_bulk2_2c_s.h"

void gen_2c_s_0032f080(GenObj_2c_s_arg0_0691be *value)
{
  GenFrame_0032f080 frame;
  gen_callee_0032f2dc(&frame.f_20);
  gen_callee_00330d40(((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) value))))))))))))) + 4);
  value->f_10 = frame.f_1c;
  value->f_c = frame.f_20;
  gen_callee_00330d80(((void *) value) + 4);
  return;
}
