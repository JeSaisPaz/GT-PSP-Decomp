/* GT PSP EBOOT 0x0018ddec - translated from EBOOT decompilation */
#include "c2r3_rest.h"

void r8u_fn_0018ddec(R8uV0018ddec_0 * self)
{
    R8uV0018ddec_2 * ptr = 0;

    for (ptr = (void *)GT_LOAD_P(void, self->f_84);
    ptr != 0;
    ptr = (void *)GT_LOAD_P(void, ptr->f_54)) {
        r8u_vcfn_0018ddec_1(GT_LOAD_P(void, GT_LOAD_P(R8uV0018ddec_3, ptr->f_0)->f_198), ptr);
    }
    r8u_vcfn_0018ddec_2(GT_LOAD_P(void, GT_LOAD_P(R8uV0018ddec_1, self->f_0)->f_19c), self);
    return;
}