/* GT PSP EBOOT 0x003ec8a8 - r8_empty_container_003ec8a8 */
#include "r8_empty_container.h"

R8EcContainer *r8_empty_container_003ec8a8(void)
{
    if (r8_ec_flag_00572b30 == 0u && r8_ec_acquire_0036041c(&r8_ec_flag_00572b30) != 0) {
        GT_STORE_P(r8_ec_obj_00572b3c.next , (u8 *)&r8_ec_obj_00572b3c + 4u);
        r8_ec_obj_00572b3c.extra = 0u;
        r8_ec_obj_00572b3c.header = 0u;
        r8_ec_obj_00572b3c.count = 0u;
        GT_STORE_P(r8_ec_obj_00572b3c.link , (u8 *)&r8_ec_obj_00572b3c + 4u);
        r8_ec_release_00360494(&r8_ec_flag_00572b30);
        (void)r8_ec_atexit_00373b1c(r8_ec_dtor_0018bf78);
    }
    return &r8_ec_obj_00572b3c;
}
