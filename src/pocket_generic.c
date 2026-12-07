#include "pocket_internals.h"

PKAtom *pk_generic_el(Pocket lisp, PKAtom *atom, pk_u32 index) {
    switch (atom->header.type) {
        case PK_ATOMTY_CONS: {
            return pk_atom_list_el(lisp, atom, index);
        }
        case PK_ATOMTY_STRING: {
            return (PKAtom *)pk_atom_string_el(lisp, (PKAtomString *)atom, index);
        }
        case PK_ATOMTY_ARRAY: {
            return (PKAtom *)pk_atom_array_el(lisp, (PKAtomArray *)atom, index);
        }
        case PK_ATOMTY_BLOB: {
            return pk_atom_blob_el(lisp, (PKAtomBlob *)atom, index);
        }
        default: {
            pk_error_type4(lisp, atom, PK_TYPE_CONS, PK_TYPE_STRING, PK_TYPE_ARRAY, PK_TYPE_BLOB);
            return &PK_ATOM_NIL;
        }
    }
}

PKAtom *pk_generic_el_or(Pocket lisp, PKAtom *atom, pk_u32 index, PKAtom *or) {
    switch (atom->header.type) {
        case PK_ATOMTY_NIL: {
            return or;
        }
        case PK_ATOMTY_CONS: {
            return pk_atom_list_el_or(lisp, atom, index, or);
        }
        case PK_ATOMTY_STRING: {
            PKAtomString *string = (PKAtomString *)atom;
            if (index >= string->str.length) {
                return or;
            }
            return (PKAtom *)pk_atom_string_el(lisp, string, index);
        }
        case PK_ATOMTY_ARRAY: {
            PKAtomArray *array = (PKAtomArray *)atom;
            if (index >= array->atoms.count) {
                return or;
            }
            return (PKAtom *)pk_atom_array_el(lisp, array, index);
        }
        case PK_ATOMTY_BLOB: {
            PKAtomBlob *blob = (PKAtomBlob *)atom;
            if (index >= blob->bytes.length) {
                return or;
            }
            return pk_atom_blob_el(lisp, blob, index);
        }
        default: {
            pk_error_type4(lisp, atom, PK_TYPE_CONS, PK_TYPE_STRING, PK_TYPE_ARRAY, PK_TYPE_BLOB);
            return &PK_ATOM_NIL;
        }
    }
}

bool pk_generic_is_element(Pocket lisp, PKAtom *atom, PKAtom *element) {
    switch (atom->header.type) {
        case PK_ATOMTY_NIL: {
            return false;
        }
        case PK_ATOMTY_CONS: {
            return pk_atom_list_is_element(lisp, atom, element);
        }
        case PK_ATOMTY_ARRAY: {
            return pk_atom_array_is_element(lisp, (PKAtomArray *)atom, element);
        }
        default: {
            pk_error_type3(lisp, atom, PK_TYPE_NIL, PK_TYPE_CONS, PK_TYPE_ARRAY);
            return 0;
        }
    }
}

pk_u32 pk_generic_length(Pocket lisp, PKAtom *atom) {
    switch (atom->header.type) {
        case PK_ATOMTY_NIL: {
            return 0;
        }
        case PK_ATOMTY_CONS: {
            return pk_atom_list_length(lisp, atom);
        }
        case PK_ATOMTY_STRING: {
            return pk_atom_string_length(lisp, (PKAtomString *)atom);
        }
        case PK_ATOMTY_ARRAY: {
            return pk_atom_array_length(lisp, (PKAtomArray *)atom);
        }
        case PK_ATOMTY_BLOB: {
            return pk_atom_blob_length(lisp, (PKAtomBlob *)atom);
        }
        default: {
            pk_error_type4(lisp, atom, PK_TYPE_NIL, PK_TYPE_CONS, PK_TYPE_STRING, PK_TYPE_ARRAY);
            return 0;
        }
    }
}

PKAtom *pk_generic_to_list(Pocket lisp, PKAtom *atom) {
    switch (atom->header.type) {
        case PK_ATOMTY_NIL: {
            return &PK_ATOM_NIL;
        }
        case PK_ATOMTY_CONS: {
            return atom;
        }
        case PK_ATOMTY_ARRAY: {
            PKAtoms atoms = pk_array_slice(&atom->array.atoms);
            return pk_atom_list(lisp, atoms);
        }
        default: {
            pk_error_type3(lisp, atom, PK_TYPE_NIL, PK_TYPE_CONS, PK_TYPE_ARRAY);
            return &PK_ATOM_NIL;
        }
    }
}

PKAtom *pk_generic_cat(Pocket lisp, PKAtom *atom, PKAtoms atoms) {
    switch (atom->header.type) {
        case PK_ATOMTY_NIL: {
            return &PK_ATOM_NIL;
        }
        case PK_ATOMTY_CONS: {
            return pk_atom_list_cat(lisp, atoms);
        }
        case PK_ATOMTY_STRING: {
            return (PKAtom *)pk_atom_string_cat(lisp, atoms);
        }
        case PK_ATOMTY_BLOB: {
            return (PKAtom *)pk_atom_blob_cat(lisp, atoms);
        }
        case PK_ATOMTY_NUMBER: {
            return (PKAtom *)pk_atom_blob_cat(lisp, atoms);
        }
        default: {
            pk_error_type4(lisp, atom, PK_TYPE_NIL, PK_TYPE_CONS, PK_TYPE_STRING, PK_TYPE_BLOB);
            return &PK_ATOM_NIL;
        }
    }
}

PKAtom *pk_generic_slice(Pocket lisp, PKAtom *atom, pk_u32 from, pk_u32 to) {
    switch (atom->header.type) {
        case PK_ATOMTY_STRING: {
            return (PKAtom *)pk_atom_string_slice(lisp, (PKAtomString *)atom, from, to);
        }
        case PK_ATOMTY_BLOB: {
            return (PKAtom *)pk_atom_blob_slice(lisp, (PKAtomBlob *)atom, from, to);
        }
        case PK_ATOMTY_ARRAY: {
            return (PKAtom *)pk_atom_array_slice(lisp, (PKAtomArray *)atom, from, to);
        }
        default: {
            pk_error_type3(lisp, atom, PK_TYPE_STRING, PK_TYPE_BLOB, PK_TYPE_ARRAY);
            return &PK_ATOM_NIL;
        }
    }
}
    
PKAtom *pk_generic_split(Pocket lisp, PKAtom *atom, PKAtom *pattern, bool trim) {
    switch (atom->header.type) {
        case PK_ATOMTY_NIL:
        case PK_ATOMTY_CONS: {
            return pk_atom_list_split(lisp, atom, pattern, trim);
        }
        case PK_ATOMTY_STRING: {
            return pk_atom_string_split(lisp, pk_atom_assert_string(lisp, atom), pk_atom_assert_string(lisp, pattern), trim);
        }
        case PK_ATOMTY_BLOB: {
            return pk_atom_blob_split(lisp, (PKAtomBlob *)atom, pattern, trim);
        }
        default: {
            pk_error_type4(lisp, atom, PK_TYPE_NIL, PK_TYPE_CONS, PK_TYPE_STRING, PK_TYPE_BLOB);
            return &PK_ATOM_NIL;
        }
    }
}

PKAtom *pk_generic_reverse(Pocket lisp, PKAtom *atom) {
    switch (atom->header.type) {
        case PK_ATOMTY_NIL: {
            return &PK_ATOM_NIL;
        }
        case PK_ATOMTY_STRING: {
            return (PKAtom *)pk_atom_string_reverse(lisp, atom->string.str);
        }
        case PK_ATOMTY_CONS: {
            return pk_atom_list_reverse(lisp, atom);
        }
        case PK_ATOMTY_BLOB: {
            return (PKAtom *)pk_atom_blob_reverse(lisp, atom->blob.bytes);
        }
        case PK_ATOMTY_ARRAY: {
            return (PKAtom *)pk_atom_array_reverse(lisp, pk_array_slice(&atom->array.atoms));
        }
        default: {
            pk_error_type5(lisp, atom, PK_TYPE_NIL, PK_TYPE_CONS, PK_TYPE_STRING, PK_TYPE_BLOB, PK_TYPE_ARRAY);
            return &PK_ATOM_NIL;
        }
    }
}

PKAtomString *pk_generic_to_string(Pocket lisp, PKAtom *atom) {
    switch (atom->header.type) {
        case PK_ATOMTY_STRING: {
            return (PKAtomString *)atom;
        }
        case PK_ATOMTY_SYMBOL: {
            return atom->symbol.name;
        }
        case PK_ATOMTY_KEYWORD: {
            return pk_atom_keyword_to_string(lisp, (PKAtomKeyword *)atom);
        }
        case PK_ATOMTY_BLOB: {
            return pk_atom_blob_to_string(lisp, (PKAtomBlob *)atom);
        }
        default: {
            pk_error_type4(lisp, atom, PK_TYPE_STRING, PK_TYPE_SYMBOL, PK_TYPE_KEYWORD, PK_TYPE_BLOB);
            return &PK_ATOM_EMPTY_STRING;
        }
    }
}

PKAtomBlob *pk_generic_to_bytes_raw(Pocket lisp, PKAtom *atom) {
    switch (atom->header.type) {
        case PK_ATOMTY_STRING: {
            return pk_atom_string_to_bytes(lisp, (PKAtomString *)atom);
        }
        case PK_ATOMTY_NUMBER: {
            return pk_atom_blob(lisp, pk_atom_number_to_bytes((PKAtomNumber *)atom));
        }
        default: {
            pk_error_type2(lisp, atom, PK_TYPE_STRING, PK_TYPE_NUMBER);
            return (PKAtomBlob *)&PK_ATOM_EMPTY_BLOB;
        }
    }
}

PKAtomBlob *pk_generic_to_bytes(Pocket lisp, PKAtom *atom) {
    if (atom->header.type == PK_ATOMTY_NUMBER) {
        return pk_atom_number_to_bytes_trimmed(lisp, (PKAtomNumber *)atom);
    } else {
        return pk_generic_to_bytes_raw(lisp, atom);
    }
}

PKAtomNumber *pk_generic_to_int(Pocket lisp, PKAtom *atom) {
    return pk_atom_int(lisp, pk_atom_number_to_int(lisp, pk_atom_assert_number(lisp, atom), PK_NUMBER_CONV_FLOAT_CONV));
}

PKAtomNumber *pk_generic_to_float(Pocket lisp, PKAtom *atom) {
    return pk_atom_float(lisp, pk_atom_number_to_float(lisp, pk_atom_assert_number(lisp, atom), PK_NUMBER_CONV_FLOAT_CONV));
}

PKAtomSymbol *pk_generic_to_symbol(Pocket lisp, PKAtom *atom) {
    switch (atom->header.type) {
        case PK_ATOMTY_SYMBOL: {
            return (PKAtomSymbol *)atom;
        }
        case PK_ATOMTY_KEYWORD: {
            return pk_atom_keyword_to_symbol(lisp, (PKAtomKeyword *)atom);
        }
        case PK_ATOMTY_STRING: {
            return pk_atom_string_to_symbol(lisp, (PKAtomString *)atom);
        }
        default: {
            pk_error_type3(lisp, atom, PK_TYPE_STRING, PK_TYPE_SYMBOL, PK_TYPE_KEYWORD);
            return (PKAtomSymbol *)&PK_ATOM_NIL;
        }
    }
}

PKAtomKeyword *pk_generic_to_keyword(Pocket lisp, PKAtom *atom) {
    switch (atom->header.type) {
        case PK_ATOMTY_SYMBOL: {
            return pk_atom_symbol_to_keyword(lisp, (PKAtomSymbol *)atom);
        }
        case PK_ATOMTY_KEYWORD: {
            return (PKAtomKeyword *)atom;
        }
        case PK_ATOMTY_STRING: {
            return pk_atom_string_to_keyword(lisp, (PKAtomString *)atom);
        }
        default: {
            pk_error_type3(lisp, atom, PK_TYPE_STRING, PK_TYPE_SYMBOL, PK_TYPE_KEYWORD);
            return (PKAtomKeyword *)&PK_ATOM_NIL;
        }
    }
}

PKAtom *pk_generic_property_put(Pocket lisp, PKAtom *pobj, PKAtom *key, PKAtom *value) {
    switch (pobj->header.type) {
        case PK_ATOMTY_SYMBOL: {
            return pk_atom_symbol_put(lisp, (PKAtomSymbol *)pobj, key, value);
        }
        case PK_ATOMTY_CFUN: {
            return pk_atom_cfun_put(lisp, (PKAtomCFun *)pobj, key, value);
        }
        case PK_ATOMTY_CMACRO: {
            return pk_atom_cfun_put(lisp, (PKAtomCFun *)pobj, key, value);
        }
        case PK_ATOMTY_LFUN: {
            return pk_atom_lfun_put(lisp, (PKAtomLFun *)pobj, key, value);
        }
        case PK_ATOMTY_LMACRO: {
            return pk_atom_lfun_put(lisp, (PKAtomLFun *)pobj, key, value);
        }
        case PK_ATOMTY_OBJECT: {
            return pk_atom_object_put(lisp, (PKAtomObject *)pobj, key, value);
        }
        default: {
            pk_error_type4(lisp, pobj, PK_TYPE_SYMBOL, PK_TYPE_FUNCTION, PK_TYPE_MACRO, PK_TYPE_OBJECT);
            return &PK_ATOM_NIL;
        }
    }
}

PKAtom *pk_generic_property_get(Pocket lisp, PKAtom *pobj, PKAtom *key) {
    switch (pobj->header.type) {
        case PK_ATOMTY_SYMBOL: {
            return pk_atom_symbol_get(lisp, (PKAtomSymbol *)pobj, key);
        }
        case PK_ATOMTY_CFUN: {
            return pk_atom_cfun_get(lisp, (PKAtomCFun *)pobj, key);
        }
        case PK_ATOMTY_CMACRO: {
            return pk_atom_cfun_get(lisp, (PKAtomCFun *)pobj, key);
        }
        case PK_ATOMTY_LFUN: {
            return pk_atom_lfun_get(lisp, (PKAtomLFun *)pobj, key);
        }
        case PK_ATOMTY_LMACRO: {
            return pk_atom_lfun_get(lisp, (PKAtomLFun *)pobj, key);
        }
        case PK_ATOMTY_OBJECT: {
            return pk_atom_object_get(lisp, (PKAtomObject *)pobj, key);
        }
        default: {
            pk_error_type4(lisp, pobj, PK_TYPE_SYMBOL, PK_TYPE_FUNCTION, PK_TYPE_MACRO, PK_TYPE_OBJECT);
            return &PK_ATOM_NIL;
        }
    }
}

PKAtom *pk_generic_property_get_or(Pocket lisp, PKAtom *pobj, PKAtom *key, PKAtom *or) {
    switch (pobj->header.type) {
        case PK_ATOMTY_SYMBOL: {
            return pk_atom_symbol_get_or(lisp, (PKAtomSymbol *)pobj, key, or);
        }
        case PK_ATOMTY_CFUN: {
            return pk_atom_cfun_get_or(lisp, (PKAtomCFun *)pobj, key, or);
        }
        case PK_ATOMTY_CMACRO: {
            return pk_atom_cfun_get_or(lisp, (PKAtomCFun *)pobj, key, or);
        }
        case PK_ATOMTY_LFUN: {
            return pk_atom_lfun_get_or(lisp, (PKAtomLFun *)pobj, key, or);
        }
        case PK_ATOMTY_LMACRO: {
            return pk_atom_lfun_get_or(lisp, (PKAtomLFun *)pobj, key, or);
        }
        case PK_ATOMTY_OBJECT: {
            return pk_atom_object_get_or(lisp, (PKAtomObject *)pobj, key, or);
        }
        default: {
            pk_error_type4(lisp, pobj, PK_TYPE_SYMBOL, PK_TYPE_FUNCTION, PK_TYPE_MACRO, PK_TYPE_OBJECT);
            return &PK_ATOM_NIL;
        }
    }
}

PKAtom *pk_generic_property_remove(Pocket lisp, PKAtom *pobj, PKAtom *key) {
    switch (pobj->header.type) {
        case PK_ATOMTY_SYMBOL: {
            return pk_atom_symbol_remove(lisp, (PKAtomSymbol *)pobj, key);
        }
        case PK_ATOMTY_CFUN: {
            return pk_atom_cfun_remove(lisp, (PKAtomCFun *)pobj, key);
        }
        case PK_ATOMTY_CMACRO: {
            return pk_atom_cfun_remove(lisp, (PKAtomCFun *)pobj, key);
        }
        case PK_ATOMTY_LFUN: {
            return pk_atom_lfun_remove(lisp, (PKAtomLFun *)pobj, key);
        }
        case PK_ATOMTY_LMACRO: {
            return pk_atom_lfun_remove(lisp, (PKAtomLFun *)pobj, key);
        }
        case PK_ATOMTY_OBJECT: {
            return pk_atom_object_remove(lisp, (PKAtomObject *)pobj, key);
        }
        default: {
            pk_error_type4(lisp, pobj, PK_TYPE_SYMBOL, PK_TYPE_FUNCTION, PK_TYPE_MACRO, PK_TYPE_OBJECT);
            return &PK_ATOM_NIL;
        }
    }
}

bool pk_generic_property_is_property(Pocket lisp, PKAtom *pobj, PKAtom *key) {
    switch (pobj->header.type) {
        case PK_ATOMTY_SYMBOL: {
            return pk_atom_symbol_is_property(lisp, (PKAtomSymbol *)pobj, key);
        }
        case PK_ATOMTY_CFUN: {
            return pk_atom_cfun_is_property(lisp, (PKAtomCFun *)pobj, key);
        }
        case PK_ATOMTY_CMACRO: {
            return pk_atom_cfun_is_property(lisp, (PKAtomCFun *)pobj, key);
        }
        case PK_ATOMTY_LFUN: {
            return pk_atom_lfun_is_property(lisp, (PKAtomLFun *)pobj, key);
        }
        case PK_ATOMTY_LMACRO: {
            return pk_atom_lfun_is_property(lisp, (PKAtomLFun *)pobj, key);
        }
        case PK_ATOMTY_OBJECT: {
            return pk_atom_object_is_property(lisp, (PKAtomObject *)pobj, key);
        }
        default: {
            pk_error_type4(lisp, pobj, PK_TYPE_SYMBOL, PK_TYPE_FUNCTION, PK_TYPE_MACRO, PK_TYPE_OBJECT);
            return false;
        }
    }
}

PKAtom *pk_generic_properties(Pocket lisp, PKAtom *pobj) {
    switch (pobj->header.type) {
        case PK_ATOMTY_SYMBOL: {
            return pk_atom_symbol_to_plist(lisp, (PKAtomSymbol *)pobj);
        }
        case PK_ATOMTY_CFUN: {
            return pk_atom_cfun_to_plist(lisp, (PKAtomCFun *)pobj);
        }
        case PK_ATOMTY_CMACRO: {
            return pk_atom_cfun_to_plist(lisp, (PKAtomCFun *)pobj);
        }
        case PK_ATOMTY_LFUN: {
            return pk_atom_lfun_to_plist(lisp, (PKAtomLFun *)pobj);
        }
        case PK_ATOMTY_LMACRO: {
            return pk_atom_lfun_to_plist(lisp, (PKAtomLFun *)pobj);
        }
        case PK_ATOMTY_OBJECT: {
            return pk_atom_object_to_plist(lisp, (PKAtomObject *)pobj);
        }
        default: {
            pk_error_type4(lisp, pobj, PK_TYPE_SYMBOL, PK_TYPE_FUNCTION, PK_TYPE_MACRO, PK_TYPE_OBJECT);
            return &PK_ATOM_NIL;
        }
    }
}

PKAtom *pk_generic_property_put_plist(Pocket lisp, PKAtom *pobj, PKAtom *plist) {
    switch (pobj->header.type) {
        case PK_ATOMTY_SYMBOL: {
            return pk_atom_symbol_put_plist(lisp, (PKAtomSymbol *)pobj, plist);
        }
        case PK_ATOMTY_CFUN: {
            return pk_atom_cfun_put_plist(lisp, (PKAtomCFun *)pobj, plist);
        }
        case PK_ATOMTY_CMACRO: {
            return pk_atom_cfun_put_plist(lisp, (PKAtomCFun *)pobj, plist);
        }
        case PK_ATOMTY_LFUN: {
            return pk_atom_lfun_put_plist(lisp, (PKAtomLFun *)pobj, plist);
        }
        case PK_ATOMTY_LMACRO: {
            return pk_atom_lfun_put_plist(lisp, (PKAtomLFun *)pobj, plist);
        }
        case PK_ATOMTY_OBJECT: {
            return pk_atom_object_put_plist(lisp, (PKAtomObject *)pobj, plist);
        }
        default: {
            pk_error_type4(lisp, pobj, PK_TYPE_SYMBOL, PK_TYPE_FUNCTION, PK_TYPE_MACRO, PK_TYPE_OBJECT);
            return &PK_ATOM_NIL;
        }
    }
}

PKAtom *pk_generic_property_put_alist(Pocket lisp, PKAtom *pobj, PKAtom *alist) {
    switch (pobj->header.type) {
        case PK_ATOMTY_SYMBOL: {
            return pk_atom_symbol_put_alist(lisp, (PKAtomSymbol *)pobj, alist);
        }
        case PK_ATOMTY_CFUN: {
            return pk_atom_cfun_put_alist(lisp, (PKAtomCFun *)pobj, alist);
        }
        case PK_ATOMTY_CMACRO: {
            return pk_atom_cfun_put_alist(lisp, (PKAtomCFun *)pobj, alist);
        }
        case PK_ATOMTY_LFUN: {
            return pk_atom_lfun_put_alist(lisp, (PKAtomLFun *)pobj, alist);
        }
        case PK_ATOMTY_LMACRO: {
            return pk_atom_lfun_put_alist(lisp, (PKAtomLFun *)pobj, alist);
        }
        case PK_ATOMTY_OBJECT: {
            return pk_atom_object_put_alist(lisp, (PKAtomObject *)pobj, alist);
        }
        default: {
            pk_error_type4(lisp, pobj, PK_TYPE_SYMBOL, PK_TYPE_FUNCTION, PK_TYPE_MACRO, PK_TYPE_OBJECT);
            return &PK_ATOM_NIL;
        }
    }
}

PKAtom *pk_generic_property_set_all(Pocket lisp, PKAtom *pobj, PKAtom *plist) {
    switch (pobj->header.type) {
        case PK_ATOMTY_SYMBOL: {
            return pk_atom_property_set_all(lisp, pobj, &pobj->symbol.props, plist);
        }
        case PK_ATOMTY_CFUN: {
            return pk_atom_property_set_all(lisp, pobj, &pobj->cfun.props, plist);
        }
        case PK_ATOMTY_CMACRO: {
            return pk_atom_property_set_all(lisp, pobj, &pobj->cmacro.props, plist);
        }
        case PK_ATOMTY_LFUN: {
            return pk_atom_property_set_all(lisp, pobj, &pobj->lfun.props, plist);
        }
        case PK_ATOMTY_LMACRO: {
            return pk_atom_property_set_all(lisp, pobj, &pobj->lmacro.props, plist);
        }
        case PK_ATOMTY_OBJECT: {
            return pk_atom_property_set_all(lisp, pobj, &pobj->object.props, plist);
        }
        default: {
            pk_error_type4(lisp, pobj, PK_TYPE_SYMBOL, PK_TYPE_FUNCTION, PK_TYPE_MACRO, PK_TYPE_OBJECT);
            return &PK_ATOM_NIL;
        }
    }
}

PKAtom *pk_generic_properties_to_alist(Pocket lisp, PKAtom *pobj) {
    switch (pobj->header.type) {
        case PK_ATOMTY_SYMBOL: {
            return pk_atom_symbol_to_alist(lisp, (PKAtomSymbol *)pobj);
        }
        case PK_ATOMTY_CFUN: {
            return pk_atom_cfun_to_alist(lisp, (PKAtomCFun *)pobj);
        }
        case PK_ATOMTY_CMACRO: {
            return pk_atom_cfun_to_alist(lisp, (PKAtomCFun *)pobj);
        }
        case PK_ATOMTY_LFUN: {
            return pk_atom_lfun_to_alist(lisp, (PKAtomLFun *)pobj);
        }
        case PK_ATOMTY_LMACRO: {
            return pk_atom_lfun_to_alist(lisp, (PKAtomLFun *)pobj);
        }
        case PK_ATOMTY_OBJECT: {
            return pk_atom_object_to_alist(lisp, (PKAtomObject *)pobj);
        }
        default: {
            pk_error_type4(lisp, pobj, PK_TYPE_SYMBOL, PK_TYPE_FUNCTION, PK_TYPE_MACRO, PK_TYPE_OBJECT);
            return &PK_ATOM_NIL;
        }
    }
}

PKAtom *pk_generic_property_clear(Pocket lisp, PKAtom *pobj) {
    switch (pobj->header.type) {
        case PK_ATOMTY_SYMBOL: {
            return pk_atom_symbol_properties_clear(lisp, (PKAtomSymbol *)pobj);
        }
        case PK_ATOMTY_CFUN: {
            return pk_atom_cfun_properties_clear(lisp, (PKAtomCFun *)pobj);
        }
        case PK_ATOMTY_CMACRO: {
            return pk_atom_cfun_properties_clear(lisp, (PKAtomCFun *)pobj);
        }
        case PK_ATOMTY_LFUN: {
            return pk_atom_lfun_properties_clear(lisp, (PKAtomLFun *)pobj);
        }
        case PK_ATOMTY_LMACRO: {
            return pk_atom_lfun_properties_clear(lisp, (PKAtomLFun *)pobj);
        }
        case PK_ATOMTY_OBJECT: {
            return pk_atom_object_properties_clear(lisp, (PKAtomObject *)pobj);
        }
        default: {
            pk_error_type4(lisp, pobj, PK_TYPE_SYMBOL, PK_TYPE_FUNCTION, PK_TYPE_MACRO, PK_TYPE_OBJECT);
            return &PK_ATOM_NIL;
        }
    }
}

PKAtom *pk_generic_seq_map(Pocket lisp, PKAtom *atom, PKAtom *function) {
    switch (atom->header.type) {
        case PK_ATOMTY_NIL: {
            return pk_atom_list_map(lisp, atom, function);
        }
        case PK_ATOMTY_CONS: {
            return pk_atom_list_map(lisp, atom, function);
        }
        case PK_ATOMTY_STRING: {
            return (PKAtom *)pk_atom_string_map(lisp, (PKAtomString *)atom, function);
        }
        case PK_ATOMTY_BLOB: {
            return (PKAtom *)pk_atom_blob_map(lisp, (PKAtomBlob *)atom, function);
        }
        case PK_ATOMTY_ARRAY: {
            return (PKAtom *)pk_atom_array_map(lisp, (PKAtomArray *)atom, function);
        }
        default: {
            pk_error_type5(lisp, atom, PK_TYPE_NIL, PK_TYPE_CONS, PK_TYPE_STRING, PK_TYPE_BLOB, PK_TYPE_ARRAY);
            return &PK_ATOM_NIL;
        }
    }
}

PKAtom *pk_generic_seq_filter(Pocket lisp, PKAtom *atom, PKAtom *function) {
    switch (atom->header.type) {
        case PK_ATOMTY_NIL: {
            return pk_atom_list_filter(lisp, atom, function);
        }
        case PK_ATOMTY_CONS: {
            return pk_atom_list_filter(lisp, atom, function);
        }
        case PK_ATOMTY_STRING: {
            return (PKAtom *)pk_atom_string_filter(lisp, (PKAtomString *)atom, function);
        }
        case PK_ATOMTY_BLOB: {
            return (PKAtom *)pk_atom_blob_filter(lisp, (PKAtomBlob *)atom, function);
        }
        case PK_ATOMTY_ARRAY: {
            return (PKAtom *)pk_atom_array_filter(lisp, (PKAtomArray *)atom, function);
        }
        default: {
            pk_error_type5(lisp, atom, PK_TYPE_NIL, PK_TYPE_CONS, PK_TYPE_STRING, PK_TYPE_BLOB, PK_TYPE_ARRAY);
            return &PK_ATOM_NIL;
        }
    }
}

PKAtom *pk_generic_seq_reduce(Pocket lisp, PKAtom *atom, PKAtom *function, PKAtom *init) {
    switch (atom->header.type) {
        case PK_ATOMTY_NIL: {
            return pk_atom_list_reduce(lisp, atom, function, init);
        }
        case PK_ATOMTY_CONS: {
            return pk_atom_list_reduce(lisp, atom, function, init);
        }
        case PK_ATOMTY_STRING: {
            return pk_atom_string_reduce(lisp, (PKAtomString *)atom, function, init);
        }
        case PK_ATOMTY_BLOB: {
            return pk_atom_blob_reduce(lisp, (PKAtomBlob *)atom, function, init);
        }
        case PK_ATOMTY_ARRAY: {
            return pk_atom_array_reduce(lisp, (PKAtomArray *)atom, function, init);
        }
        default: {
            pk_error_type5(lisp, atom, PK_TYPE_NIL, PK_TYPE_CONS, PK_TYPE_STRING, PK_TYPE_BLOB, PK_TYPE_ARRAY);
            return &PK_ATOM_NIL;
        }
    }
}
