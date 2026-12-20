#include "pocket_internals.h"

void pk_atom_deinit(Pocket lisp, PKAtom *atom) {
    switch (atom->header.type) {
        case PK_ATOMTY_STRING: {
            if (atom->string.master == NULL) {
                pk_str_free(lisp, &atom->string.str);
            }
            break;
        }
        case PK_ATOMTY_LFUN: {
            PKAtomLFun *lfun = (PKAtomLFun *)atom;
            pk_blob_free(lisp, &lfun->code.bc);
            pk_atoms_free(lisp, &lfun->code.atoms);
            pk_hashmap_deinit(lisp, &lfun->props);
            break;
        }
        case PK_ATOMTY_CFUN: {
            pk_hashmap_deinit(lisp, &atom->cfun.props);
            break;
        }
        case PK_ATOMTY_SYMBOL: {
            pk_hashmap_deinit(lisp, &atom->symbol.props);
            break;
        }
        case PK_ATOMTY_OBJECT: {
            PKAtomObject *object = (PKAtomObject *)atom;
            if (object->master == NULL) {
                if (object->gc != NULL) {
                    (object->gc)(object->ptr);
                }
                if (object->size != 0) {
                    pk_free(lisp, object->ptr, object->size);
                }
            }
            pk_hashmap_deinit(lisp, &object->props);
            break;
        }
        case PK_ATOMTY_BLOB: {
            if (atom->blob.master == NULL) {
                pk_blob_free(lisp, &atom->blob.bytes);
            }
            break;
        }
        case PK_ATOMTY_ARRAY: {
            pk_array_deinit(lisp, &atom->array.atoms);
            break;
        }
        default: break;
    }
}

PKAtom *pk_atom_destroy(Pocket lisp, PKAtom *atom) {
    pk_u8 type = atom->header.type;

    if (type == PK_ATOMTY_DESTROYED) {
        return atom;
    }

    if (pk_atom_is_immortal(atom)) {
        pk_errors(lisp, pk_str("cannot destroy immortal atoms"));
        return atom;
    }

    if (type == PK_ATOMTY_SYMBOL) {
        pk_errors(lisp, pk_str("cannot destroy symbols"));
    }

    pk_atom_deinit(lisp, atom);

    atom->header.type = PK_ATOMTY_DESTROYED;

    return atom;
}
