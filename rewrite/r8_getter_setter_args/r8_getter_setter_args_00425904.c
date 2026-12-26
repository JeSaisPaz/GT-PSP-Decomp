/* GT PSP EBOOT 0x00425904 - r8_getter_setter_args_00425904 */
#include "r8_getter_setter_args.h"

void r8_getter_setter_args_00425904(R8GsaSelf *self, u32 first, const R8GsaBaseBox *base_holder, u32 third, u32 fourth, u32, u32 forwarded6, u32 forwarded7)
{
    R8GsaObject *base = GT_LOAD_P(R8GsaObject, base_holder->object);
    u32 getter_tagged = self->getter_adjust;
    u32 getter_field = self->getter_function;
    u32 setter_tagged = self->setter_adjust;
    u32 setter_field = self->setter_function;
    R8GsaObject *getter_object = r8_gsa_adjust(base, getter_tagged);
    R8GsaGetterFn getter = r8_gsa_getter(getter_object, getter_field, getter_tagged);
    R8GsaObject *result = getter(getter_object, getter_field, base, third, fourth,
                                 getter_tagged, forwarded6, forwarded7);
    R8GsaObject *setter_object = r8_gsa_adjust(result, setter_tagged);
    R8GsaSetterFn setter = r8_gsa_setter(setter_object, setter_field, setter_tagged);
    setter(setter_object, first, third, fourth);
}
