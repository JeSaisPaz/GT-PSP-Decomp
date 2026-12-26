/* GT PSP EBOOT 0x003fbce4 - r8_empty_container_003fbce4 */
#include "r8_empty_container.h"

R8EcContainer *r8_empty_container_003fbce4(void)
{
    if (r8_ec_flag_00572d58 == 0u && r8_ec_acquire_0036041c(&r8_ec_flag_00572d58) != 0) {
        GT_STORE_P(r8_ec_obj_00572d64.next , (u8 *)&r8_ec_obj_00572d64 + 4u);
        r8_ec_obj_00572d64.extra = 0u;
        r8_ec_obj_00572d64.header = 0u;
        r8_ec_obj_00572d64.count = 0u;
        GT_STORE_P(r8_ec_obj_00572d64.link , (u8 *)&r8_ec_obj_00572d64 + 4u);
        r8_ec_release_00360494(&r8_ec_flag_00572d58);
        (void)r8_ec_atexit_00373b1c(r8_ec_dtor_001bc62c);
    }
    return &r8_ec_obj_00572d64;
}
