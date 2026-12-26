/* GT PSP EBOOT 0x00017f5c - parse a car argument (code/colour or parameter object). */
#include "gtgarage.h"

s32 car_collection_parse_car_arg(GtCarCollectionData *c, s32 argc, GT_PTR32(GtHObject) *argv, u64 *out_code,
                                 u32 *out_colour)
{
    GtHObject *arg;
    GtCarParameterHandle *handle;
    GtHValue holder;
    char label[0x100];
    u32 spec[0x190];
    s32 kind;
    s32 index;

    kind = 0;
    arg = GT_LOAD_P(GtHObject, argv[0]);
    if (arg == 0)
        gt_hvalue_throw("HObject");
    if (gt_hobject_is_instance(arg, adhoc_class_25970c()) != 0 ||
        gt_hobject_is_instance(arg, adhoc_class_27ea5c()) != 0) {
        *out_code = GT_LOAD_FN(GtFn_GtHObjectVtbl_to_long, GT_LOAD_P(const GtHObjectVtbl, arg->vtbl)->to_long)(arg);
        kind = 1;
        goto colour;
    }
    if (gt_hobject_is_instance(arg, adhoc_class_281448()) != 0 ||
        gt_hobject_is_instance(arg, adhoc_class_25b374()) != 0) {
        index = GT_LOAD_FN(GtFn_GtHObjectVtbl_to_int, GT_LOAD_P(const GtHObjectVtbl, arg->vtbl)->to_int)(arg);
        if (index < 0 || index >= c->record_count) {
            *out_code = 0xFFFFFFFFFFFFFFFFULL;
            *out_colour = 0xFFFFFFFFu;
            kind = 2;
            goto verify;
        }
        specdb_car_name_from_id(index, label, 0x100);
        *out_code = specdb_car_code_from_id(label);
        kind = 1;
        goto colour;
    }
    if (gt_hobject_is_instance(arg, mcar_parameter_class_type()) != 0) {
        mcar_parameter_self_from(&holder, argv);
        if (GT_LOAD_P(GtHObject, holder.object) == 0)
            gt_hvalue_throw("MCarParameter");
        handle = mcar_parameter_engine_of(GT_LOAD_P(GtHObject, holder.object));
        gt_hvalue_release(&holder);
        *out_code = car_parameter_code(handle);
        *out_colour = (u32)car_parameter_colour(handle);
        kind = 1;
        goto verify;
    }
    kind = 0;
    goto verify;
colour:
    if (argc < 2) {
        *out_colour = 0xFFFFFFFFu;
        kind = kind ? (s32)kind : 1;
    } else {
        arg = GT_LOAD_P(GtHObject, argv[1]);
        if (arg == 0)
            gt_hvalue_throw("HObject");
        *out_colour = (u32)GT_LOAD_FN(GtFn_GtHObjectVtbl_to_int, GT_LOAD_P(const GtHObjectVtbl, arg->vtbl)->to_int)(arg);
        kind = 2;
    }
verify:
    spec_object_init(spec);
    if (spec_object_valid(spec, 0, (u32) (*out_code), (u32) ((*out_code) >> 32)) == 0) {
        *out_code = 0xFFFFFFFFFFFFFFFFULL;
        *out_colour = 0;
    }
    spec_object_free(spec);
    return kind;
}
