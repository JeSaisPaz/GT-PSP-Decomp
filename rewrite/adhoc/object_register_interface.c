/* GT PSP EBOOT 0x00276614 - register the Object class interface and natives. */
#include "adhoc.h"

u32 adhoc_object_register_interface(GtAdhocClassInfo *cls)
{
    gt_class_set_name_00277cc8(cls, &gt_symbol_004f2fd4);
    if (GT_LOAD_P(GtAdhocObject, cls->instance) != 0)
        gt_obj_release_weak(GT_LOAD_P(GtAdhocObject, cls->instance));
    GT_STORE_P(cls->instance , 0);
    gt_class_register_fn_0038450c(cls, gt_data_004f2f14, gt_fn_00274964);
    gt_class_register_getter_0038951c(cls, s_rc_size_004acf40, gt_fn_002749d8, 0);
    gt_class_register_getter_0038951c(cls, s_rc_class_004acf48, gt_fn_00274a4c, 0);
    gt_class_register_getter_0038951c(cls, s_rc_count_004acf54, gt_fn_00274b20, 0);
    gt_class_register_getter_0038951c(cls, s_weak_count_004acf60, gt_fn_00274b84, 0);
    gt_class_register_getter_0038951c(cls, s_class_id_004acf6c, gt_fn_00274be8, 0);
    native_register_method_direct(cls, s_isInstanceOf_004acf78, gt_fn_00274c6c);
    native_register_method_direct(cls, s_getDeepCopy_004acf88, gt_fn_00274d20);
    native_register_method_direct(cls, s_dump_004acf94, gt_fn_00272b48);
    native_register_method_direct(cls, s_getObjectAttribute_004acf9c, gt_fn_0027358c);
    native_register_method_direct(cls, s_setObjectAttribute_004acfb0, gt_fn_0027388c);
    gt_desc_00423114(cls, s_hasPrimitiveInterface_004acfc4, &gt_desc_0048b15c);
    native_register_method_direct(cls, s_toBool_004acfdc, gt_fn_00274d84);
    native_register_method_direct(cls, s_toByte_004acfe4, gt_fn_00274df8);
    native_register_method_direct(cls, s_toShort_004acfec, gt_fn_00274e6c);
    native_register_method_direct(cls, s_toInt_004acff4, gt_fn_00274ee0);
    native_register_method_direct(cls, s_toLong_004acffc, gt_fn_00274f54);
    native_register_method_direct(cls, s_toUByte_004ad004, gt_fn_00274fcc);
    native_register_method_direct(cls, s_toUShort_004ad00c, gt_fn_00275040);
    native_register_method_direct(cls, s_toUInt_004ad018, gt_fn_002750b4);
    native_register_method_direct(cls, s_toULong_004ad020, gt_fn_00275128);
    native_register_method_direct(cls, s_toFloat_004ad028, gt_fn_002751a0);
    native_register_method_direct(cls, s_toDouble_004ad030, gt_fn_00275214);
    native_register_method_direct(cls, s_toString_004ad03c, gt_fn_0027528c);
    native_register_method_direct(cls, s_toSymbol_004ad048, gt_fn_00275354);
    gt_desc_00423114(cls, s_hasArrayInterface_004ad054, &gt_desc_0048b154);
    gt_desc_00423920(cls, s_getArrayCount_004ad068, &gt_desc_0048b14c);
    gt_desc_004225fc(cls, s_setArrayCount_004ad078, &gt_desc_0048b144);
    gt_desc_00423c58(cls, s_getArrayElement_004ad088, &gt_desc_0048b13c);
    gt_desc_00423abc(cls, s_setArrayElement_004ad098, &gt_desc_0048b134);
    gt_desc_00423114(cls, s_hasMapInterface_004ad0a8, &gt_desc_0048b12c);
    gt_desc_00423920(cls, s_getMapCount_004ad0b8, &gt_desc_0048b124);
    gt_desc_00423784(cls, s_hasMapElement_004ad0c4, &gt_desc_0048b11c);
    gt_desc_004235e8(cls, s_getMapElement_004ad0d4, &gt_desc_0048b114);
    gt_desc_0042344c(cls, s_setMapElement_004ad0e4, &gt_desc_0048b10c);
    gt_desc_004232b0(cls, s_getMapIterator_004ad0f4, &gt_desc_0048b104);
    gt_desc_00423114(cls, s_hasGeneratorInterface_004ad104, &gt_desc_0048b0fc);
    native_register_method_direct(cls, s_generator_004ad11c, gt_fn_00275420);
    gt_desc_00423114(cls, s_hasIteratorInterface_004ad128, &gt_desc_0048b0f4);
    gt_class_register_getter_0038951c(cls, s_iterator_004ad140, gt_fn_002754ac, 0);
    gt_desc_00423114(cls, s_hasVariableInterface_004ad14c, &gt_desc_0048b0ec);
    gt_desc_00423114(cls, s_hasFunctionInterface_004ad164, &gt_desc_0048b0e4);
    native_register_method_direct(cls, s_call_004ad17c, gt_fn_0027551c);
    gt_desc_00423114(cls, s_hasByteDataInterface_004ad184, &gt_desc_0048b0dc);
    native_register_method_direct(cls, s_getByteDataCount_004ad19c, gt_fn_0027572c);
    native_register_method_direct(cls, s_getByteData_004ad1b0, gt_fn_002757a0);
    native_register_method_direct(cls, s_setByteData_004ad1bc, gt_fn_00273940);
    gt_desc_00423114(cls, s_hasObjectSelectorInterface_004ad1c8, &gt_desc_0048b0d4);
    gt_class_register_callback_003eabb4(cls, s_self_004ad1e4, 0, gt_fn_00273be4);
    gt_desc_00422f78(cls, s_getArchiveTree_004ad1ec, &gt_desc_0048b0cc);
    gt_desc_00422ddc(cls, s_setArchiveTree_004ad1fc, &gt_desc_0048b0c4);
    gt_desc_00422f78(cls, s_serialize_004ad20c, &gt_desc_0048b0bc);
    gt_desc_00422ddc(cls, s_deserialize_004ad218, &gt_desc_0048b0b4);
    native_register_method_direct(cls, s_defined_004ad224, gt_fn_00275980);
    gt_method_004221d8(cls, &gt_global_symbol_004f2fc0, gt_fn_00275a0c);
    gt_method_004221d8(cls, &gt_global_symbol_004f2f9c, gt_fn_00275a5c);
    return gt_method_004221d8(cls, &gt_global_symbol_004f2fc4, gt_fn_00275aac);
}
