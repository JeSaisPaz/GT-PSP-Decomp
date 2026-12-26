/* GT PSP EBOOT 0x0040519c - r8_empty_container_0040519c */
#include "r8_empty_container.h"

R8EcContainer *r8_empty_container_0040519c(void)
{
    if (r8_ec_flag_00572e70 == 0u && r8_ec_acquire_0036041c(&r8_ec_flag_00572e70) != 0) {
        GT_STORE_P(r8_ec_obj_00572e7c.next , (u8 *)&r8_ec_obj_00572e7c + 4u);
        r8_ec_obj_00572e7c.extra = 0u;
        r8_ec_obj_00572e7c.header = 0u;
        r8_ec_obj_00572e7c.count = 0u;
        GT_STORE_P(r8_ec_obj_00572e7c.link , (u8 *)&r8_ec_obj_00572e7c + 4u);
        r8_ec_release_00360494(&r8_ec_flag_00572e70);
        (void)r8_ec_atexit_00373b1c(r8_ec_dtor_001deed4);
    }
    return &r8_ec_obj_00572e7c;
}
