#include "pocket_internals.h"

PKAtom *pk_atom_property_put(Pocket lisp, PKAtom *object, PKHashmap *props, PKAtom *key, PKAtom *value) {
    (void)pk_hashmap_insert(lisp, props, key, value, PK_HASHMAP_INSERT_NORMAL);
    return object;
}

PKAtom *pk_atom_property_remove(Pocket lisp, PKHashmap *props, PKAtom *key) {
    PKAtom *result = pk_hashmap_remove(lisp, props, key);
    if (pk_atom_is_undefined(result)) {
        return &PK_ATOM_NIL;
    } else {
        return result;
    }
}

PKAtom *pk_atom_property_get(Pocket lisp, PKHashmap *props, PKAtom *key) {
    PKAtom *result = pk_hashmap_get(lisp, props, key);
    if (pk_atom_is_undefined(result)) {
        pk_writer_reset(lisp);
        pk_writer_string(lisp, pk_str("undefined property: "));
        pk_writer_atom_with_error_rules(lisp, (PKAtom *)key);
        pk_error_writer(lisp);
        return &PK_ATOM_NIL;
    } else {
        return result;
    }
}

PKAtom *pk_atom_property_get_or(Pocket lisp, PKHashmap *props, PKAtom *key, PKAtom *or) {
    PKAtom *result = pk_hashmap_get(lisp, props, key);
    if (pk_atom_is_undefined(result)) {
        return or;
    } else {
        return result;
    }
}

bool pk_atom_property_is_property(Pocket lisp, PKHashmap *props, PKAtom *key) {
    PKAtom *result = pk_hashmap_get(lisp, props, key);
    if (pk_atom_is_undefined(result)) {
        return false;
    } else {
        return true;
    }
}

PKAtom *pk_atom_property_to_plist(Pocket lisp, PKHashmap *props) {
    return pk_hashmap_to_plist(lisp, props);
}

PKAtom *pk_atom_property_put_plist(Pocket lisp, PKAtom *object, PKHashmap *props, PKAtom *plist) {
    PKAtom *iter = plist;
    while (pk_atom_is_cons(iter)) {
        PKAtomCons *cons = (PKAtomCons *)iter;
        PKAtom *key = cons->car;
        if (!pk_atom_is_cons(cons->cdr)) {
            pk_errors(lisp, pk_str("plist must be a list of key value pairs"));
            return object;
        }
        PKAtomCons *cons2 = (PKAtomCons *)cons->cdr;
        PKAtom *value = cons2->car;
        pk_atom_property_put(lisp, object, props, key, value);
        iter = cons2->cdr;
    }
    if (!pk_atom_is_nil(iter)) {
        pk_error_type2(lisp, iter, PK_TYPE_NIL, PK_TYPE_CONS);
    }
    return object;
}

PKAtom *pk_atom_property_put_alist(Pocket lisp, PKAtom *object, PKHashmap *props, PKAtom *alist) {
    PKAtom *iter = alist;
    while (pk_atom_is_cons(iter)) {
        PKAtomCons *cons = (PKAtomCons *)iter;
        PKAtomCons *pair = pk_atom_assert_cons(lisp, cons->car);
        pk_atom_property_put(lisp, object, props, pair->car, pair->cdr);
        iter = cons->cdr;
    }
    if (!pk_atom_is_nil(iter)) {
        pk_error_type2(lisp, iter, PK_TYPE_NIL, PK_TYPE_CONS);
    }
    return object;
}

PKAtom *pk_atom_properties_to_alist(Pocket lisp, PKHashmap *props) {
    return pk_hashmap_to_alist(lisp, props);
}

PKAtom *pk_atom_properties_clear(Pocket lisp, PKAtom *object, PKHashmap *props) {
    pk_hashmap_deinit(lisp, props);
    return object;
}

PKAtom *pk_atom_property_set_all(Pocket lisp, PKAtom *object, PKHashmap *props, PKAtom *plist) {
    pk_atom_properties_clear(lisp, object, props);
    return pk_atom_property_put_plist(lisp, object, props, plist);
}
