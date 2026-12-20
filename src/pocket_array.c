#include "pocket_internals.h"

PKAtomArray *pk_atom_array(Pocket lisp, PKAtoms init) {
    PKAtomArray *result = (PKAtomArray *)pk_atom_alloc(lisp);
    
    result->header.type = PK_ATOMTY_ARRAY;
    result->atoms = PK_ARRAY_EMPTY;
    
    for (size_t i = 0; i < init.length; ++i) {
        pk_atom_array_append(lisp, result, init.e[i]);
    }
    
    return result;
}

PKAtomArray *pk_atom_array_make(Pocket lisp, size_t count, PKAtom *fill) {
    PKAtomArray *result = (PKAtomArray *)pk_atom_alloc(lisp);
    
    result->header.type = PK_ATOMTY_ARRAY;
    result->atoms = PK_ARRAY_EMPTY;
    
    for (size_t i = 0; i < count; ++i) {
        pk_atom_array_append(lisp, result, fill);
    }
    
    return result;
}

void pk_atom_array_append(Pocket lisp, PKAtomArray *array, PKAtom *atom) {
    pk_array_push(lisp, &array->atoms, atom, 16);
}

void pk_atom_array_append_many(Pocket lisp, PKAtomArray *array, PKAtoms atoms) {
    for (size_t i = 0; i < atoms.length; ++i) {
        pk_atom_array_append(lisp, array, atoms.e[i]);
    }
}

PKAtom *pk_atom_array_el(Pocket lisp, PKAtomArray *array, size_t index) {
    PKArray *atoms = &array->atoms;
    if (index >= atoms->count) {
        pk_writer_reset(lisp);
        pk_writer_string(lisp, pk_str("array index: "));
        pk_writer_size_t(lisp, (size_t)(index));
        pk_writer_string(lisp, pk_str(", is out of bounds, array length is "));
        pk_writer_size_t(lisp, (size_t)(atoms->count));
        pk_error_writer(lisp);
        return &PK_ATOM_NIL;
    }
    return atoms->e[index];
}

bool pk_atom_array_is_element(Pocket lisp, PKAtomArray *array, PKAtom *element) {
    PKAtoms atoms = pk_array_slice(&array->atoms);
    for (size_t i = 0; i < atoms.length; ++i) {
        if (pk_atom_eq(lisp, element, atoms.e[i])) {
            return true;
        }
    }
    return false;
}

size_t pk_atom_array_length(Pocket lisp, PKAtomArray *array) {
    (void)lisp;
    return array->atoms.count;
}

PKAtomArray *pk_atom_array_slice(Pocket lisp, PKAtomArray *array, size_t from, size_t to) {
    PKSliceOrient orient = pk_slice_orient(array->atoms.count, from, to);
    if (orient.out_of_bounds) {
        pk_writer_reset(lisp);
        pk_writer_string(lisp, pk_str("slice indexing out of bounds, from: "));
        pk_writer_size_t(lisp, (size_t)(from));
        pk_writer_string(lisp, pk_str(", to: "));
        pk_writer_size_t(lisp, (size_t)(to));
        pk_writer_string(lisp, pk_str(", length: "));
        pk_writer_size_t(lisp, (size_t)(array->atoms.count));
        pk_error_writer(lisp);
        return pk_atom_array(lisp, PK_ATOMS_EMPTY);
    }
    if (orient.from == orient.to) {
        return pk_atom_array(lisp, PK_ATOMS_EMPTY);
    }
    if (orient.reverse) {
        PKAtoms sub = {
            .e = array->atoms.e + orient.from,
            .length = orient.to - orient.from,
        };
        return pk_atom_array_reverse(lisp, sub);
    }
    PKAtoms sub = {
        .e = array->atoms.e + orient.from,
        .length = orient.to - orient.from,
    };
    return pk_atom_array(lisp, sub);
}

PKAtomArray *pk_atom_array_reverse(Pocket lisp, PKAtoms atoms) {
    PKAtomArray *result = pk_atom_array(lisp, PK_ATOMS_EMPTY);
    for (size_t i = 0; i < atoms.length; ++i) {
        size_t index = pk_index_relative(i, atoms.length);
        pk_atom_array_append(lisp, result, atoms.e[index]);
    }
    return result;
}

PKAtomArray *pk_atom_array_map(Pocket lisp, PKAtomArray *array, PKAtom *function) {
    PKAtomArray *result = pk_atom_array(lisp, PK_ATOMS_EMPTY);
    pk_stack_push(lisp, (PKAtom *)result);
    for (size_t i = 0; i < array->atoms.count; ++i) {
        pk_stack_push(lisp, array->atoms.e[i]);
        pk_stack_push(lisp, function);
        pk_funcall(lisp, PK_CALL_FUN, 1);
        PKAtom *mapped = pk_stack_head_pop(lisp);
        pk_atom_array_append(lisp, result, mapped);
    }
    pk_stack_pop(lisp);
    return result;
}

PKAtomArray *pk_atom_array_filter(Pocket lisp, PKAtomArray *array, PKAtom *function) {
    PKAtomArray *result = pk_atom_array(lisp, PK_ATOMS_EMPTY);
    pk_stack_push(lisp, (PKAtom *)result);
    for (size_t i = 0; i < array->atoms.count; ++i) {
        pk_stack_push(lisp, array->atoms.e[i]);
        pk_stack_push(lisp, function);
        pk_funcall(lisp, PK_CALL_FUN, 1);
        PKAtom *keep = pk_stack_head_pop(lisp);
        if (pk_atom_is_true(keep)) {
            pk_atom_array_append(lisp, result, array->atoms.e[i]);
        }
    }
    pk_stack_pop(lisp);
    return result;
}

PKAtom *pk_atom_array_reduce(Pocket lisp, PKAtomArray *array, PKAtom *function, PKAtom *init) {
    PKAtom *reducer = init;
    pk_stack_push(lisp, reducer);
    for (size_t i = 0; i < array->atoms.count; ++i) {
        pk_stack_push(lisp, reducer);
        pk_stack_push(lisp, array->atoms.e[i]);
        pk_stack_push(lisp, function);
        pk_funcall(lisp, PK_CALL_FUN, 2);
        reducer = pk_stack_head_pop(lisp);
        pk_stack_set(lisp, -1, reducer);
    }
    pk_stack_pop(lisp);
    return reducer;
}

bool pk_atom_is_array(PKAtom *atom) {
    return atom->header.type == PK_ATOMTY_ARRAY;
}

PKAtomArray *pk_atom_assert_array(Pocket lisp, PKAtom *atom) {
    if (!pk_atom_is_array(atom)) {
        pk_error_type(lisp, atom, PK_TYPE_ARRAY);
    }
    return (PKAtomArray *)atom;
}
