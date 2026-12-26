/* GT PSP EBOOT 0x003ba6f0 - release the string buffers in a range of 0x10-byte objects */
#include "gen_bulk2_38_d.h"

void gen_38_d_003ba6f0(GenObj_38_d_arg0_9eba0d *first, s32 *end_raw)
{
  u8 cleanup_context[16] __attribute__((aligned(16)));
  GenObj_38_d_arg0_9eba0d *entry = first;
  void *end = (void *)end_raw;
  void *allocation;
  s32 release_status;

  if ((void *)entry != end)
  {
    do
    {
      allocation = (u8 *)GT_LOAD_P(void, entry->f_0) - 0xc;
      if ((allocation != gen_arru32_00571298) &&
          ((release_status = (s32)gen_callee_0035c804((u8 *)GT_LOAD_P(void, entry->f_0) - 4, 0xffffffff), release_status < 1)))
      {
        gen_callee_0038f554(allocation, cleanup_context);
      }
      entry = entry + 1;
    }
    while ((void *)entry != end);
  }
  return;
}
