/* GT PSP EBOOT 0x0040acfc - r8_empty_container_0040acfc */
#include "r8_empty_container.h"

R8EcContainer *r8_empty_container_0040acfc(void)
{
    if (r8_ec_flag_00572f80 == 0u && r8_ec_acquire_0036041c(&r8_ec_flag_00572f80) != 0) {
        GT_STORE_P(r8_ec_obj_00572f8c.next , (u8 *)&r8_ec_obj_00572f8c + 4u);
        r8_ec_obj_00572f8c.extra = 0u;
        r8_ec_obj_00572f8c.header = 0u;
        r8_ec_obj_00572f8c.count = 0u;
        GT_STORE_P(r8_ec_obj_00572f8c.link , (u8 *)&r8_ec_obj_00572f8c + 4u);
        r8_ec_release_00360494(&r8_ec_flag_00572f80);
        (void)r8_ec_atexit_00373b1c(r8_ec_dtor_001f93e4);
    }
    return &r8_ec_obj_00572f8c;
}
