/* GT PSP EBOOT 0x003bf1a0 - leaf helper */
#include "gen_bulk2_38_e.h"

void *gen_38_e_003bf1a0(GenObj_38_e_arg0_51f084 *value)
{
  GenObj_38_e_003bf1a0_ptr *entry;
  u32 word;
  u32 word2;
  u32 word3;
  u32 word4;
  entry = gen_callee_0035e344(0x18);
  GT_STORE_P(entry->f_0 , gen_tbl_004c0970);
  word = value->f_4;
  word2 = value->f_8;
  word3 = value->f_c;
  word4 = value->f_10;
  entry->f_14 = value->f_14;
  entry->f_4 = word;
  entry->f_8 = word2;
  entry->f_c = word3;
  entry->f_10 = word4;
  return entry;
}
