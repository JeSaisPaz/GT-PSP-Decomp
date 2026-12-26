/* GT PSP EBOOT 0x0036ea2c - look up a resource descriptor and return its result word or zero */
#include "gen_bulk2_33_h.h"

typedef struct __attribute__((aligned(16))) {
    u32 descriptor_pair[2];
    u32 result_word;
} LookupFrame_0036ea2c;

u32 gen_33_h_0036ea2c(s32 resource_id)
{
  LookupFrame_0036ea2c frame;
  s32 lookup_status;
  lookup_status = gen_callee_0037321c((u32)(resource_id - 1), frame.descriptor_pair);
  if (lookup_status == 0)
  {
    frame.result_word = 0;
  }
  return frame.result_word;
}
