/* GT PSP EBOOT 0x0012f89c - leaf helper */
#include "b04_course_04.h"
u64 gen_b04_course_04_0012f89c(void)
{
  return *((u64 *) (((u8 *) GT_LOAD_P(void, gen_ptr_004ee968)) + 0xc0));
}
