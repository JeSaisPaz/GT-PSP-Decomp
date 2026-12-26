/* GT PSP EBOOT 0x001138ac - leaf helper */
#include "b04_course_02.h"
void gen_b04_course_02_001138ac(void)
{
  *((u32 *) (((u8 *) GT_LOAD_P(void, gen_ptr_004fbaac)) + 0x18)) = 1;
  return;
}
