/* GT PSP EBOOT 0x0035c1d0 - leaf helper */
#include "g2x_extra.h"
void gen_g2x_extra_0035c1d0(s32 value, s32 value2)
{
  u8 word;
  u8 data_word;
  u8 field_value;
  u8 raw_word;
  u8 bits;
  u8 code_word;
  u8 token;
  u8 payload;
  u8 raw_value;
  u8 cell;
  u8 slot_value;
  u8 entry_value;
  if ((value == 1) && (value2 == 0xffff))
  {
    word = (gen_data_00573460 + 1) < gen_data_00573460;
    data_word = (gen_data_00573458 + 1) < gen_data_00573458;
    field_value = (gen_data_00573450 + 1) < gen_data_00573450;
    raw_word = (gen_data_00573440 + 1) < gen_data_00573440;
    bits = (gen_data_00573448 + 1) < gen_data_00573448;
    code_word = (gen_data_00573438 + 1) < gen_data_00573438;
    token = (gen_data_00573430 + 1) < gen_data_00573430;
    payload = (gen_data_00573420 + 1) < gen_data_00573420;
    raw_value = (gen_data_00573418 + 1) < gen_data_00573418;
    cell = (gen_data_00573428 + 1) < gen_data_00573428;
    slot_value = (gen_data_00573410 + 1) < gen_data_00573410;
    entry_value = (gen_data_00573408 + 1) < gen_data_00573408;
    gen_data_00573460 = gen_data_00573460 + 1;
    gen_data_00573464 = ((u32) word) + gen_data_00573464;
    gen_data_00573458 = gen_data_00573458 + 1;
    gen_data_0057345c = ((u32) data_word) + gen_data_0057345c;
    gen_data_00573450 = gen_data_00573450 + 1;
    gen_data_00573454 = ((u32) field_value) + gen_data_00573454;
    gen_data_00573448 = gen_data_00573448 + 1;
    gen_data_0057344c = ((u32) bits) + gen_data_0057344c;
    gen_data_00573440 = gen_data_00573440 + 1;
    gen_data_00573444 = ((u32) raw_word) + gen_data_00573444;
    gen_data_00573438 = gen_data_00573438 + 1;
    gen_data_0057343c = ((u32) code_word) + gen_data_0057343c;
    gen_data_00573430 = gen_data_00573430 + 1;
    gen_data_00573434 = ((u32) token) + gen_data_00573434;
    gen_data_00573428 = gen_data_00573428 + 1;
    gen_data_0057342c = ((u32) cell) + gen_data_0057342c;
    gen_data_00573420 = gen_data_00573420 + 1;
    gen_data_00573424 = ((u32) payload) + gen_data_00573424;
    gen_data_00573418 = gen_data_00573418 + 1;
    gen_data_0057341c = ((u32) raw_value) + gen_data_0057341c;
    gen_data_00573410 = gen_data_00573410 + 1;
    gen_data_00573414 = ((u32) slot_value) + gen_data_00573414;
    gen_data_00573408 = gen_data_00573408 + 1;
    gen_data_0057340c = ((u32) entry_value) + gen_data_0057340c;
    return;
  }
  return;
}
