/* GT PSP EBOOT 0x002df094 - leaf helper */
#include "gen_bulk2_2c_d.h"

u32 gen_2c_d_002df094(GenObj_2c_d_arg0_612ddd *value)
{
  u8 word;
  word = GT_LOAD_P(GenObj_2c_d_GenObjNest_002df094_1, value->f_48)->f_0;
  /* byte cursor: addiu v1,v1,1 */
  GT_STORE_P(value->f_48 , (void *) (((u8 *) GT_LOAD_P(GenObj_2c_d_GenObjNest_002df094_1, value->f_48)) + 1));
  return (u8) (word);
}
