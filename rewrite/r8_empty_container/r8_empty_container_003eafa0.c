/* GT PSP EBOOT 0x003eafa0 - r8_empty_container_003eafa0 */
#include "r8_empty_container.h"

R8EcContainer *r8_empty_container_003eafa0(void)
{
    if (r8_ec_flag_00572ab8 == 0u && r8_ec_acquire_0036041c(&r8_ec_flag_00572ab8) != 0) {
        GT_STORE_P(r8_ec_obj_00572ac4.next , (u8 *)&r8_ec_obj_00572ac4 + 4u);
        r8_ec_obj_00572ac4.extra = 0u;
        r8_ec_obj_00572ac4.header = 0u;
        r8_ec_obj_00572ac4.count = 0u;
        GT_STORE_P(r8_ec_obj_00572ac4.link , (u8 *)&r8_ec_obj_00572ac4 + 4u);
        r8_ec_release_00360494(&r8_ec_flag_00572ab8);
        (void)r8_ec_atexit_00373b1c(r8_ec_dtor_0017bc38);
    }
    return &r8_ec_obj_00572ac4;
}
