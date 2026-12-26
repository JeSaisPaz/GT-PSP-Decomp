/* GT PSP EBOOT 0x0039288c - destroy an array of string objects and release their storage */
#include "gen_bulk2_38_a.h"

void gen_38_a_0039288c(GenObj_38_a_arg0_9eba0d *first, s32 *last)
{
  u8 cleanup_context[16];
  GenObj_38_a_arg0_9eba0d *string_item = first;
  GenObj_38_a_arg0_9eba0d *end = (void *)last;
  s32 release_status;

  while (string_item != end)
  {
    u8 *payload = (u8 *)GT_LOAD_P(void, string_item->f_0);
    u8 *allocation = payload - 0xc;
    if ((allocation != gen_arru8_00571298) &&
        ((release_status = gen_callee3_0035c804((s32 *)(void *)(payload - 4), 0xffffffff), release_status < 1)))
    {
      gen_callee_0038f554(allocation, cleanup_context);
    }
    string_item = string_item + 1;
  }
  return;
}
