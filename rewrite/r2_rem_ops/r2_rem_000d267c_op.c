/* GT PSP EBOOT 0x000d267c - allocate state object and initialise global dispatch */
#include "r2_rem_ops.h"

void r2_rem_000d267c_op(GenSelf_000d267c *self)
{
  GenObj_000d267c *object = gen_callee_0035e344(0x118);

  gen_callee_000eb524(&object->f_82);
  GT_STORE_P(self->f_0 , object);
  if (r2_data_00571fd8 == 0 && r2_ext_0036041c(&r2_data_00571fd8) != 0)
  {
    GT_STORE_P(r2_data_00571fe0 , r2_data_004bf6f8);
    r2_ext_00360494(&r2_data_00571fd8);
  }
  GT_STORE_P(self->f_4 , &r2_data_00571fe0);
  r2_ext_000d1afc(self);
  return;
}
