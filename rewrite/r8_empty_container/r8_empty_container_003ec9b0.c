/* GT PSP EBOOT 0x003ec9b0 - r8_empty_container_003ec9b0 */
#include "r8_empty_container.h"

R8EcContainer *r8_empty_container_003ec9b0(void)
{
    if (r8_ec_flag_00572b58 == 0u && r8_ec_acquire_0036041c(&r8_ec_flag_00572b58) != 0) {
        GT_STORE_P(r8_ec_obj_00572b64.next , (u8 *)&r8_ec_obj_00572b64 + 4u);
        r8_ec_obj_00572b64.extra = 0u;
        r8_ec_obj_00572b64.header = 0u;
        r8_ec_obj_00572b64.count = 0u;
        GT_STORE_P(r8_ec_obj_00572b64.link , (u8 *)&r8_ec_obj_00572b64 + 4u);
        r8_ec_release_00360494(&r8_ec_flag_00572b58);
        (void)r8_ec_atexit_00373b1c(r8_ec_dtor_001901e0);
    }
    return &r8_ec_obj_00572b64;
}
