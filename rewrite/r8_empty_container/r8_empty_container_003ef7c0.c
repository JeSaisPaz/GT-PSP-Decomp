/* GT PSP EBOOT 0x003ef7c0 - r8_empty_container_003ef7c0 */
#include "r8_empty_container.h"

R8EcContainer *r8_empty_container_003ef7c0(void)
{
    if (r8_ec_flag_00572bf8 == 0u && r8_ec_acquire_0036041c(&r8_ec_flag_00572bf8) != 0) {
        GT_STORE_P(r8_ec_obj_00572c04.next , (u8 *)&r8_ec_obj_00572c04 + 4u);
        r8_ec_obj_00572c04.extra = 0u;
        r8_ec_obj_00572c04.header = 0u;
        r8_ec_obj_00572c04.count = 0u;
        GT_STORE_P(r8_ec_obj_00572c04.link , (u8 *)&r8_ec_obj_00572c04 + 4u);
        r8_ec_release_00360494(&r8_ec_flag_00572bf8);
        (void)r8_ec_atexit_00373b1c(r8_ec_dtor_00197170);
    }
    return &r8_ec_obj_00572c04;
}
