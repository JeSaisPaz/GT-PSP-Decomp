/* GT PSP EBOOT 0x002a4e00 - leaf helper */
#include "r5_up55.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"

void fn_str_bytedata_002a4e00(s32 source, s32 input)
{
  if ((source == 1) && (input == 0xffff))
  {
    GT_STORE_P(gen_ptr_004fb7d8 , GT_LOAD_P(void, gen_ptr_004db804));
    GT_STORE_P(gen_ptr_004fb7dc , GT_LOAD_P(void, gen_ptr_004db7fc));
    GT_STORE_P(gen_ptr_004fb7e0 , GT_LOAD_P(void, gen_ptr_004db7f8));
    GT_STORE_P(gen_ptr_004fb7e4 , GT_LOAD_P(void, gen_ptr_004db7f4));
    GT_STORE_P(gen_ptr_004fb7e8 , GT_LOAD_P(void, gen_ptr_004db7f0));
    GT_STORE_P(gen_ptr_004fb7ec , GT_LOAD_P(void, gen_ptr_004db7dc));
    GT_STORE_P(gen_ptr_004fb7f0 , GT_LOAD_P(void, gen_ptr_004db7d4));
    GT_STORE_P(gen_ptr_004fb7f4 , GT_LOAD_P(void, gen_ptr_004db7d0));
    GT_STORE_P(gen_ptr_004fb7f8 , GT_LOAD_P(void, gen_ptr_004db7cc));
    GT_STORE_P(gen_ptr_004fb7fc , GT_LOAD_P(void, gen_ptr_004db7c8));
    GT_STORE_P(gen_ptr_004fb800 , GT_LOAD_P(void, gen_ptr_004db7c4));
    GT_STORE_P(gen_ptr_004fb804 , GT_LOAD_P(void, gen_ptr_004db800));
    GT_STORE_P(gen_ptr_004fb808 , GT_LOAD_P(void, gen_ptr_004db7ec));
    GT_STORE_P(gen_ptr_004fb80c , GT_LOAD_P(void, gen_ptr_004db7e8));
    GT_STORE_P(gen_ptr_004fb810 , GT_LOAD_P(void, gen_ptr_004db7e4));
    GT_STORE_P(gen_ptr_004fb814 , GT_LOAD_P(void, gen_ptr_004db7e0));
    GT_STORE_P(gen_ptr_004fb818 , GT_LOAD_P(void, gen_ptr_004db7d8));
  }
  return;
}
