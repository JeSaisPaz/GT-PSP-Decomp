/* GT PSP EBOOT 0x00324628 - allocate a buffer whose size depends on the selected audio mode */
#include "gen_bulk2_2c_p.h"

u32 gen_2c_p_00324628(GenObj_2c_p_arg0_841a74 *object)
{
  s32 requested_size;
  s32 allocation;
  u32 sample_limit;

  sample_limit = (u32)object->f_6c;
  if (object->f_57 == 0)
  {
    sample_limit = (u32)object->f_60;
    if (0xfffdU < (sample_limit - 1U))
    {
      sample_limit = 0xffffU;
    }
  }
  requested_size = gen_callee_003245c8(object, sample_limit);
  allocation = (s32)gen_callee_00331da0((u32)(requested_size + 0x2d1c));
  object->f_a4 = allocation;
  if (allocation != 0)
  {
    gen_callee_00323f4c(object, allocation);
    gen_callee_00324090(object, object->f_a4 + 0x2d1c, sample_limit);
  }
  return (u8) (allocation != 0);
}
