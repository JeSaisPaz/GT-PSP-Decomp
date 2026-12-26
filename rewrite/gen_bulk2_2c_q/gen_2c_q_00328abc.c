/* GT PSP EBOOT 0x00328abc - swap the current limit field under lock and return the previous value */
#include "gen_bulk2_2c_q.h"

u32 gen_2c_q_00328abc(GenObj_2c_q_arg0_055bcb *value, u32 new_limit)
{
  u32 previous_limit;
  u8 *lock_state = (u8 *)value + 0x58;
  gen_callee_00330d40(lock_state);
  previous_limit = value->f_54;
  value->f_54 = new_limit;
  gen_callee_00330d80(lock_state);
  return previous_limit;
}
