#include "pocket_internals.h"

PKAtomObject *pk_atom_object(Pocket lisp, PKAtomSymbol *type, void *user_data, PKGCFun gc) {
    PKAtomObject *result = (PKAtomObject *)pk_atom_alloc(lisp);
    
    result->header.type = PK_ATOMTY_OBJECT;
    result->type = PK_OBJECTTY_USER_DATA;
    result->as.type = type;
    result->data.ptr = user_data;
    result->gc = gc;
    result->props = PK_HASHMAP_EMPTY;
    
    return result;
}

PKAtomObject *pk_atom_object_light_user_data(Pocket lisp, PKAtomSymbol *type, pk_u64 light_data) {
    PKAtomObject *result = (PKAtomObject *)pk_atom_alloc(lisp);
    
    result->header.type = PK_ATOMTY_OBJECT;
    result->type = PK_OBJECTTY_LIGHT_USER_DATA;
    result->as.type = type;
    result->data.light = light_data;
    result->gc = NULL;
    result->props = PK_HASHMAP_EMPTY;
    
    return result;
}

PKAtomObject *pk_atom_object_reference(Pocket lisp, PKAtomObject *original) {
    PKAtomObject *result = (PKAtomObject *)pk_atom_alloc(lisp);
    
    result->header.type = PK_ATOMTY_OBJECT;
    result->type = PK_OBJECTTY_REFERENCE;
    result->as.reference = original;
    result->data.ptr = NULL;
    result->gc = NULL;
    result->props = PK_HASHMAP_EMPTY;
    
    return result;
}

PKAtomObject *pk_atom_object_deref(PKAtomObject *object) {
    if (object->type == PK_OBJECTTY_REFERENCE) {
        return object->as.reference;
    } else {
        return object;
    }
}

PKAtomObject *pk_atom_object_cons(Pocket lisp, PKAtomSymbol *type, void *user_data, PKGCFun gc, PKAtoms init) {
    if ((init.length % 2) != 0) {
        pk_errors(lisp, pk_str("object construction must be a list of key value pairs"));
    }
    PKAtomObject *result = pk_atom_object(lisp, type, user_data, gc);
    
    pk_u32 half = init.length / 2;
    for (pk_u32 i = 0; i < half; ++i) {
        PKAtom *key = init.e[i * 2];
        PKAtom *value = init.e[(i * 2) + 1];
        pk_atom_object_put(lisp, result, key, value);
    }
    
    return result;
}

void *pk_atom_object_data(Pocket lisp, PKAtomObject *object, PKAtom *typecheck) {
    PKAtomObject *deref = pk_atom_object_deref(object);
    if (!pk_atom_is_nil(typecheck)) {
        PKAtomSymbol *type = pk_atom_assert_symbol(lisp, typecheck);
        if (type != deref->as.type) {
            pk_errors(lisp, pk_str("object typecheck failed"));
        }
    }
    if ((deref->type != PK_OBJECTTY_USER_DATA) || (deref->data.ptr == NULL)) {
        pk_errors(lisp, pk_str("object has no userdata"));
    }
    return deref->data.ptr;
}

pk_u64 pk_atom_object_light_data(Pocket lisp, PKAtomObject *object, PKAtom *typecheck) {
    PKAtomObject *deref = pk_atom_object_deref(object);
    if (!pk_atom_is_nil(typecheck)) {
        PKAtomSymbol *type = pk_atom_assert_symbol(lisp, typecheck);
        if (type != deref->as.type) {
            pk_errors(lisp, pk_str("object typecheck failed"));
        }
    }
    if (deref->type != PK_OBJECTTY_LIGHT_USER_DATA) {
        pk_errors(lisp, pk_str("object is not a light user data object"));
    }
    return deref->data.light;
}

PKAtom *pk_atom_object_put(Pocket lisp, PKAtomObject *object, PKAtom *key, PKAtom *value) {
    return pk_atom_property_put(lisp, (PKAtom *)object, &object->props, key, value);
}

PKAtom *pk_atom_object_remove(Pocket lisp, PKAtomObject *object, PKAtom *key) {
    return pk_atom_property_remove(lisp, &object->props, key);
}

PKAtom *pk_atom_object_get(Pocket lisp, PKAtomObject *object, PKAtom *key) {
    return pk_atom_property_get(lisp, &object->props, key);
}

PKAtom *pk_atom_object_get_or(Pocket lisp, PKAtomObject *object, PKAtom *key, PKAtom *or) {
    return pk_atom_property_get_or(lisp, &object->props, key, or);
}

bool pk_atom_object_is_property(Pocket lisp, PKAtomObject *object, PKAtom *key) {
    return pk_atom_property_is_property(lisp, &object->props, key);
}

bool pk_atom_is_object(PKAtom *atom) {
    return atom->header.type == PK_ATOMTY_OBJECT;
}

PKAtomObject *pk_atom_assert_object(Pocket lisp, PKAtom *atom) {
    if (!pk_atom_is_object(atom)) {
        pk_error_type(lisp, atom, PK_TYPE_OBJECT);
    }
    return (PKAtomObject *)atom;
}

pk_u32 pk_atom_object_length(Pocket lisp, PKAtomObject *object) {
    (void)lisp;
    return object->props.count;
}

PKAtom *pk_atom_object_to_plist(Pocket lisp, PKAtomObject *object) {
    return pk_atom_property_to_plist(lisp, &object->props);
}
PKAtom *pk_atom_object_to_alist(Pocket lisp, PKAtomObject *object) {
    return pk_atom_properties_to_alist(lisp, &object->props);
}

PKAtom *pk_atom_object_put_plist(Pocket lisp, PKAtomObject *object, PKAtom *plist) {
    return pk_atom_property_put_plist(lisp, (PKAtom *)object, &object->props, plist);
}

PKAtom *pk_atom_object_put_alist(Pocket lisp, PKAtomObject *object, PKAtom *alist) {
    return pk_atom_property_put_alist(lisp, (PKAtom *)object, &object->props, alist);
}

PKAtom *pk_atom_object_properties_clear(Pocket lisp, PKAtomObject *object) {
    return pk_atom_properties_clear(lisp, (PKAtom *)object, &object->props);
}
