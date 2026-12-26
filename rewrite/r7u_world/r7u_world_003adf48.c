/* GT PSP EBOOT 0x003adf48 - leaf helper */
#include "r7u_world.h"

u32 *r7u_world_003adf48(void)
{
  u8 *tmp;
  if ((r7u_data_00571f90 == '\0') && ((tmp = r7u_callee2_0036041c(&r7u_data_00571f90), tmp != 0)))
  {
    r7u_data_00571fd4 = 0x20;
    r7u_data_00571fac = 0x24;
    r7u_data_00571fa0 = 0;
    r7u_data_00571fa4 = 0;
    r7u_data_00571fa8 = 0;
    r7u_data_00571fb0 = 0x20;
    r7u_data_00571fb4 = 0;
    r7u_data_00571fb8 = 0;
    r7u_data_00571fbc = 0;
    r7u_data_00571fc0 = 0;
    r7u_data_00571fc4 = 0;
    r7u_data_00571fc8 = 0;
    r7u_data_00571fcc = 0;
    r7u_data_00571fd0 = 0;
    r7u_data_00571f9c = 0;
    r7u_callee_00360494(&r7u_data_00571f90);
    r7u_callee_00373b1c(r7u_fn_000b42dc);
  }
  return &r7u_data_00571f9c;
}
