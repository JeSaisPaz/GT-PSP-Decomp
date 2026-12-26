/* GT PSP EBOOT 0x002bda8c - leaf helper */
#include "r5_up71.h"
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
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

u32 r5_up71_002bda8c(GenObj_up71_arg0_4a0c31 *source, s32 input)
{
  return (u8) ((*((s32 *) ((void *) (((u8 *) ((void *) (((u8 *) GT_LOAD_P(void, source->f_38_ptr)) + (input * 0x2c)))) + 8)))) == 0);
}
