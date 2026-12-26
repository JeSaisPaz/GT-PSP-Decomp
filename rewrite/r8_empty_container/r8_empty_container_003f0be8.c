/* GT PSP EBOOT 0x003f0be8 - r8_empty_container_003f0be8 */
#include "r8_empty_container.h"

R8EcContainer *r8_empty_container_003f0be8(void)
{
    if (r8_ec_flag_00572c50 == 0u && r8_ec_acquire_0036041c(&r8_ec_flag_00572c50) != 0) {
        GT_STORE_P(r8_ec_obj_00572c78.next , (u8 *)&r8_ec_obj_00572c78 + 4u);
        r8_ec_obj_00572c78.extra = 0u;
        r8_ec_obj_00572c78.header = 0u;
        r8_ec_obj_00572c78.count = 0u;
        GT_STORE_P(r8_ec_obj_00572c78.link , (u8 *)&r8_ec_obj_00572c78 + 4u);
        r8_ec_release_00360494(&r8_ec_flag_00572c50);
        (void)r8_ec_atexit_00373b1c(r8_ec_dtor_0019d564);
    }
    return &r8_ec_obj_00572c78;
}
