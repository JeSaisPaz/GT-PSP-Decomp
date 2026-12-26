/* GT PSP EBOOT 0x00114068 - leaf helper */
#include "p2r5_b04_00.h"
u32 p2r5_p2r5_b04_00_00114068(void *value, s32 value2)
{
  LocalView_p2r5_b04_00_00114068_tmp *aux_ptr;
  u32 result;
  LocalView_p2r5_b04_00_00114068_tmp *state;
  result = *((u32 *) (((value2 * 4) + value) + 8));
  state = (LocalView_p2r5_b04_00_00114068_tmp *) FUN_001237bc(result);
  if ((state == 0) && ((state = (LocalView_p2r5_b04_00_00114068_tmp *) FUN_00114040(value, 0), state->s32_9c == 0)))
  {
    return 1;
  }
  state = (LocalView_p2r5_b04_00_00114068_tmp *) FUN_001237bc(result);
  if ((state == 0) && ((state = (LocalView_p2r5_b04_00_00114068_tmp *) FUN_0011bf94(result), state != 0)))
  {
    return 1;
  }
  return 0;
}
