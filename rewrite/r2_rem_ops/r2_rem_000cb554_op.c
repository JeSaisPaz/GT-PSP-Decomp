/* GT PSP EBOOT 0x000cb554 - adapted Range 2 operation */
#include "r2_rem_ops.h"
float r2_rem_000cb554_op(R2B08ObjE *self)
{
    float amount;
    float amount_b;
    float amount_c;
    amount_b = self->float_7c;
    amount = r2_abs_f(self->float_148 - self->float_14c);
    if (amount < amount_b) {
        return (amount * self->float_80) / amount_b;
    }
    amount_c = self->float_84;
    if (!(amount < amount_c)) {
        if (!(amount < self->float_8c)) {
            return self->float_90;
        }
        return self->float_88 + (((self->float_90 - self->float_88) * (amount - amount_c)) / (self->float_8c - amount_c));
    }
    return self->float_80 + (((self->float_88 - self->float_80) * (amount - amount_b)) / (amount_c - amount_b));
}
