/* GT PSP EBOOT 0x002b8d64 - leaf helper */
#include "r5_up70.h"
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

void r5_up70_002b8d64(GenObj_up70_arg0_3fdcf0 *object)
{
  GT_STORE_P(object->f_0_ptr3 , (void *) gen_tbl_004d2248);
  GT_STORE_P(object->f_8_ptr3 , (void *) object);
  GT_STORE_P(object->f_4_ptr2 , (void *) GT_LOAD_P(void, gen_ptr_00573190));
  GT_STORE_P(gen_ptr_00573190 , &object->f_4);
  return;
}
