/* GT PSP EBOOT 0x003bb3a8 - destroy a range of 0x14-byte records and release each record's payload and buffer */
#include "gen_bulk2_38_e.h"

typedef struct __attribute__((aligned(16))) {
    u8 marker;
    u8 message[15];
} CleanupFrame_003bb3a8;

void gen_38_e_003bb3a8(GenObj_38_e_arg0_18df8d *object, s32 *end_raw)
{
  CleanupFrame_003bb3a8 frame;
  s32 release_status;
  void *allocation;
  GenObj_38_e_arg0_18df8d *record = object;
  void *end = (void *)end_raw;

  if ((void *)record != end)
  {
    release_status = record->f_4;
    while (1)
    {
      gen_callee2_003babe4(release_status, GT_LOAD_P(void, record->f_8), frame.message);
      if (record->f_4 != 0)
      {
        gen_callee3_00331254(record->f_4);
      }
      allocation = (u8 *)GT_LOAD_P(void, record->f_0) - 0xc;
      if ((allocation != gen_arru32_00571298) &&
          ((release_status = (s32)gen_callee2_0035c804((u8 *)GT_LOAD_P(void, record->f_0) - 4, 0xffffffff), release_status < 1)))
      {
        gen_callee_0038f554(allocation, &frame.marker);
      }
      if (((u8 *)record + 0x14) == (u8 *)end)
      {
        break;
      }
      release_status = record->f_18;
      record = (void *)((u8 *)record + 0x14);
    }
  }
  return;
}
