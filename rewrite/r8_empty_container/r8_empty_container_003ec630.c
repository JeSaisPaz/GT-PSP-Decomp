/* GT PSP EBOOT 0x003ec630 - r8_empty_container_003ec630 */
#include "r8_empty_container.h"

R8EcContainer *r8_empty_container_003ec630(void)
{
    if (r8_ec_flag_00572b08 == 0u && r8_ec_acquire_0036041c(&r8_ec_flag_00572b08) != 0) {
        GT_STORE_P(r8_ec_obj_00572b14.next , (u8 *)&r8_ec_obj_00572b14 + 4u);
        r8_ec_obj_00572b14.extra = 0u;
        r8_ec_obj_00572b14.header = 0u;
        r8_ec_obj_00572b14.count = 0u;
        GT_STORE_P(r8_ec_obj_00572b14.link , (u8 *)&r8_ec_obj_00572b14 + 4u);
        r8_ec_release_00360494(&r8_ec_flag_00572b08);
        (void)r8_ec_atexit_00373b1c(r8_ec_dtor_00186a7c);
    }
    return &r8_ec_obj_00572b14;
}
