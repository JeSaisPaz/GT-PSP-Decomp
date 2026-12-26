/* GT PSP EBOOT 0x00313104 - leaf helper */
#include "gen_bulk2_2c_k.h"

u32 gen_2c_k_00313104(u8 *value)
{
  GenObj_2c_k_00313104_ptr *entry;
  entry = (void *) (value + 0x2c);
  gen_callee_0037734c(entry, 1);
  GT_STORE_P(entry->f_0 , gen_tbl_004d51a0);
  gen_callee_00324be0(((void *) entry) + 0x19b0);
  gen_callee_00324be0(((void *) entry) + 0x1984);
  gen_callee_00324be0(((void *) entry) + 0x1958);
  gen_callee_00324be0(((void *) entry) + 0x192c);
  gen_callee_00324be0(((void *) entry) + 0x1900);
  gen_callee_00324be0(((void *) entry) + 0x18d4);
  return gen_callee_00313fd8(entry);
}
