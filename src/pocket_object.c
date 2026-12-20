#include "pocket_internals.h"

PKAtomObject *pk_atom_object_alloc(Pocket lisp, PKAtomSymbol *type, size_t size, PKGCFun gc) {
    PKAtomObject *result = (PKAtomObject *)pk_atom_alloc(lisp);
    
    result->header.type = PK_ATOMTY_OBJECT;
    result->master = NULL;
    result->type = type;
    result->ptr = NULL;
    result->size = 0;
    result->gc = NULL;
    result->props = PK_HASHMAP_EMPTY;
    
    if (size != 0) {
        void *ptr = pk_malloc(lisp, size);
        result->ptr = ptr;
    }
    result->size = size;
    result->gc = gc;
    
    return result;
}

PKAtomObject *pk_atom_object_ref(Pocket lisp, PKAtomSymbol *type, void *ptr, PKGCFun gc) {
    PKAtomObject *result = (PKAtomObject *)pk_atom_alloc(lisp);
    
    result->header.type = PK_ATOMTY_OBJECT;
    result->master = NULL;
    result->type = type;
    result->ptr = ptr;
    result->size = 0;
    result->gc = gc;
    result->props = PK_HASHMAP_EMPTY;
    
    return result;
}

PKAtomObject *pk_atom_object_slave(Pocket lisp, PKAtomObject *master) {
    PKAtomObject *result = (PKAtomObject *)pk_atom_alloc(lisp);
    
    result->header.type = PK_ATOMTY_OBJECT;
    result->master = master;
    result->type = master->type;
    result->ptr = master->ptr;
    result->gc = master->gc;
    result->props = PK_HASHMAP_EMPTY;
    
    return result;
}

PKAtomObject *pk_atom_object_master(PKAtomObject *object) {
    if (object->master != NULL) {
        return object->master;
    } else {
        return object;
    }
}

PKAtomObject *pk_atom_object_cons(Pocket lisp, PKAtomSymbol *type, void *user_data, PKGCFun gc, PKAtoms init) {
    if ((init.length % 2) != 0) {
        pk_errors(lisp, pk_str("object construction must be a list of key value pairs"));
    }
    PKAtomObject *result = pk_atom_object_ref(lisp, type, user_data, gc);
    
    size_t half = init.length / 2;
    for (size_t i = 0; i < half; ++i) {
        PKAtom *key = init.e[i * 2];
        PKAtom *value = init.e[(i * 2) + 1];
        pk_atom_object_put(lisp, result, key, value);
    }
    
    return result;
}

void *pk_atom_object_data(Pocket lisp, PKAtomObject *object, PKAtom *typecheck) {
    if (!pk_atom_is_nil(typecheck)) {
        PKAtomSymbol *type = pk_atom_assert_symbol(lisp, typecheck);
        if (type != object->type) {
            pk_errors(lisp, pk_str("object typecheck failed"));
        }
    }
    return object->ptr;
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

size_t pk_atom_object_length(Pocket lisp, PKAtomObject *object) {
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
