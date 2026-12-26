/* GT PSP EBOOT 0x0040baf0 - r8_empty_container_0040baf0 */
#include "r8_empty_container.h"

R8EcContainer *r8_empty_container_0040baf0(void)
{
    if (r8_ec_flag_00572ff8 == 0u && r8_ec_acquire_0036041c(&r8_ec_flag_00572ff8) != 0) {
        GT_STORE_P(r8_ec_obj_00573004.next , (u8 *)&r8_ec_obj_00573004 + 4u);
        r8_ec_obj_00573004.extra = 0u;
        r8_ec_obj_00573004.header = 0u;
        r8_ec_obj_00573004.count = 0u;
        GT_STORE_P(r8_ec_obj_00573004.link , (u8 *)&r8_ec_obj_00573004 + 4u);
        r8_ec_release_00360494(&r8_ec_flag_00572ff8);
        (void)r8_ec_atexit_00373b1c(r8_ec_dtor_001fe7b8);
    }
    return &r8_ec_obj_00573004;
}
