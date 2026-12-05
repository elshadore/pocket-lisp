#include "pocket_internals.h"

PKAtomBlob *pk_atom_blob_nomemcpy(Pocket lisp, PKBlob blob, PKAtomBlob *master, pk_u8 slice) {
    PKAtomBlob *result = (PKAtomBlob *)pk_atom_alloc(lisp);

    result->header.type = PK_ATOMTY_BLOB;
    result->slice = slice;
    result->master = master;
    result->bytes = blob;

    return result;
}

PKAtomBlob *pk_atom_blob_alloc(Pocket lisp, pk_u32 length) {
    if (length == 0) {
        return &PK_ATOM_EMPTY_BLOB;
    }

    PKBlob buffer = pk_blob_alloc(lisp, length);
    
    return pk_atom_blob_nomemcpy(lisp, buffer, NULL, PK_FALSE);
}

PKAtomBlob *pk_atom_blob(Pocket lisp, PKBlob blob) {
    PKBlob dupe = pk_blob_dupe(lisp, blob);
    return pk_atom_blob_nomemcpy(lisp, dupe, NULL, PK_FALSE);
}

PKAtomBlob *pk_atom_blob_cat(Pocket lisp, PKAtoms atoms) {
    pk_writer_reset(lisp);

    for (pk_u32 i = 0; i < atoms.length; ++i) {
        switch (atoms.e[i]->header.type) {
            case PK_ATOMTY_BLOB: {
                pk_writer_bytes(lisp, ((PKAtomBlob *)atoms.e[i])->bytes);
                break;
            }
            case PK_ATOMTY_NUMBER: {
                pk_atom_number_to_bytes_trimmed_writer(lisp, (PKAtomNumber *)atoms.e[i]);
                break;
            }
            default: {
                pk_error_type2(lisp, atoms.e[i], PK_TYPE_BLOB, PK_TYPE_NUMBER);
                break;
            }
        }
    }

    PKAtomBlob *result = pk_atom_blob(lisp, pk_writer_slice(lisp));
    pk_writer_reset(lisp);
    return result;
}

PKAtom *pk_atom_blob_el(Pocket lisp, PKAtomBlob *blob, pk_u32 index) {
    if (index >= blob->bytes.length) {
        pk_writer_reset(lisp);
        pk_writer_string(lisp, pk_str("index: "));
        pk_writer_uint(lisp, (pk_u32)(index));
        pk_writer_string(lisp, pk_str(", longer than the blob length: "));
        pk_writer_uint(lisp, (pk_u32)(blob->bytes.length));
        pk_error_writer(lisp);
        return &PK_ATOM_NIL;
    }
    return (PKAtom *)pk_atom_int(lisp, blob->bytes.e[index]);
}

pk_u32 pk_atom_blob_length(Pocket lisp, PKAtomBlob *blob) {
    (void)lisp;
    return blob->bytes.length;
}

PKAtomString *pk_atom_blob_to_string(Pocket lisp, PKAtomBlob *blob) {
    PKStr str = (PKStr) {
        .c = (char *)blob->bytes.e,
        .length = blob->bytes.length,
    };
    return pk_atom_string(lisp, str);
}

PKAtomBlob *pk_atom_blob_reverse(Pocket lisp, PKBlob input) {
    PKBlob dupe = pk_blob_dupe(lisp, input);
    pk_blob_reverse_mut(dupe);
    return pk_atom_blob_nomemcpy(lisp, dupe, NULL, PK_FALSE);
}

PKAtomBlob *pk_atom_blob_slice(Pocket lisp, PKAtomBlob *blob, pk_u32 from, pk_u32 to) {
    PKBlob bytes = blob->bytes;
    PKSliceOrient orient = pk_slice_orient(bytes.length, from, to);
    if (orient.out_of_bounds) {
        pk_writer_reset(lisp);
        pk_writer_string(lisp, pk_str("slice indexing out of bounds, from: "));
        pk_writer_uint(lisp, (pk_u32)(from));
        pk_writer_string(lisp, pk_str(", to: "));
        pk_writer_uint(lisp, (pk_u32)(to));
        pk_writer_string(lisp, pk_str(", length: "));
        pk_writer_uint(lisp, (pk_u32)(bytes.length));
        pk_error_writer(lisp);
        return &PK_ATOM_EMPTY_BLOB;
    }
    if (orient.from == orient.to) {
        return &PK_ATOM_EMPTY_BLOB;
    }
    PKBlob slice = pk_slice_orient_bytes(orient, bytes);
    if (orient.reverse) {
        return pk_atom_blob_reverse(lisp, slice);
    } else {
        return pk_atom_blob_nomemcpy(lisp, slice, blob, PK_TRUE);
    }
}

PKBlob pk_blob_from(Pocket lisp, PKAtom *atom) {
    if (pk_atom_is_blob(atom)) {
        return ((PKAtomBlob *)atom)->bytes;
    } else if (pk_atom_is_number(atom)) {
        return pk_atom_number_to_bytes_trimmed(lisp, (PKAtomNumber *)atom)->bytes;
    } else {
        pk_error_type2(lisp, atom, PK_TYPE_NUMBER, PK_TYPE_BLOB);
        return PK_BLOB_EMPTY;
    }
}

PKBlob pk_blob_from_empty_if_nil(Pocket lisp, PKAtom *atom) {
    if (pk_atom_is_nil(atom)) {
        return PK_BLOB_EMPTY;
    } else {
        return pk_blob_from(lisp, atom);
    }
}

PKAtom *pk_atom_blob_split(Pocket lisp, PKAtomBlob *blob, PKAtom *pattern, bool trim) {
    PKBlob source = blob->bytes;
    PKBlob sep = pk_blob_from(lisp, pattern);
    
    if (sep.length == 0) {
        return (PKAtom *)pk_atom_list1(lisp, (PKAtom *)blob);
    }

    PKAccum acc = pk_accum_new(lisp);
    pk_u32 start = 0;
    pk_u32 i = 0;

    while (i + sep.length <= source.length) {
        PKBlob window = {
            .e = source.e + i,
            .length = sep.length,
        };
        if (pk_blob_eq(window, sep)) {
            if (!trim || i > start) {
                pk_accum_push(&acc, (PKAtom *)pk_atom_blob_slice(lisp, blob, start, i));
            }
            i += sep.length;
            start = i;
        } else {
            ++i;
        }
    }

    if (!trim || start < source.length) {
        pk_accum_push(&acc, (PKAtom *)pk_atom_blob_slice(lisp, blob, start, source.length));
    }

    return acc.head;
}

bool pk_atom_blob_eq(Pocket lisp, PKAtomBlob *lhs, PKAtomBlob *rhs) {
    (void)lisp;
    return pk_blob_eq(lhs->bytes, rhs->bytes);
}

bool pk_atom_is_blob(PKAtom *atom) {
    return atom->header.type == PK_ATOMTY_BLOB;
}

PKAtomBlob *pk_atom_assert_blob(Pocket lisp, PKAtom *atom) {
    if (!pk_atom_is_blob(atom)) {
        pk_error_type(lisp, atom, PK_TYPE_BLOB);
    }
    return (PKAtomBlob *)atom;
}

PKAtomBlob *pk_atom_blob_make(Pocket lisp, pk_u32 count, PKAtom *fill) {
    if (count == 0) {
        return &PK_ATOM_EMPTY_BLOB;
    }

    PKBlob bytes = pk_blob_from_empty_if_nil(lisp, fill);

    pk_writer_reset(lisp);

    for (pk_u32 i = 0; i < count; ++i) {
        pk_writer_bytes(lisp, bytes);
    }

    PKAtomBlob *result = pk_atom_blob(lisp, pk_writer_slice(lisp));
    pk_writer_reset(lisp);
    return result;
}

PKAtomBlob *pk_atom_blob_map(Pocket lisp, PKAtomBlob *blob, PKAtom *function) {
    pk_frame_push(lisp, &PK_ATOM_NIL, 0);

    for (pk_u32 i = 0; i < blob->bytes.length; ++i) {
        PKAtom *element = (PKAtom *)pk_atom_byte(lisp, blob->bytes.e[i]);
        pk_stack_push(lisp, element);
        pk_stack_push(lisp, function);
        pk_funcall(lisp, PK_CALL_FUN, 1);
    }

    PKAtomBlob *result = pk_atom_blob_cat(lisp, pk_stack_slice(lisp));
    pk_frame_unwind(lisp);
    return result;
}

PKAtomBlob *pk_atom_blob_filter(Pocket lisp, PKAtomBlob *blob, PKAtom *function) {
    pk_frame_push(lisp, &PK_ATOM_NIL, 0);

    for (pk_u32 i = 0; i < blob->bytes.length; ++i) {
        PKAtom *element = (PKAtom *)pk_atom_byte(lisp, blob->bytes.e[i]);
        pk_stack_push(lisp, element);
        pk_stack_push(lisp, function);
        pk_funcall(lisp, PK_CALL_FUN, 1);
        PKAtom *result = pk_stack_head_pop(lisp);
        if (pk_atom_is_true(result)) {
            pk_stack_push(lisp, element);
        }
    }

    PKAtomBlob *result = pk_atom_blob_cat(lisp, pk_stack_slice(lisp));
    pk_frame_unwind(lisp);
    return result;
}

PKAtom *pk_atom_blob_reduce(Pocket lisp, PKAtomBlob *blob, PKAtom *function, PKAtom *init) {
    PKAtom *reducer = init;
    pk_stack_push(lisp, reducer);
    for (pk_u32 i = 0; i < blob->bytes.length; ++i) {
        PKAtom *element = (PKAtom *)pk_atom_byte(lisp, blob->bytes.e[i]);
        pk_stack_push(lisp, reducer);
        pk_stack_push(lisp, element);
        pk_stack_push(lisp, function);
        pk_funcall(lisp, PK_CALL_FUN, 2);
        reducer = pk_stack_head_pop(lisp);
        pk_stack_set(lisp, -1, reducer);
    }
    pk_stack_pop(lisp);
    return reducer;
}

PKBlob pk_atom_blob_bytes(PKAtomBlob *blob) {
    if (blob->slice == PK_TRUE) {
        return pk_atom_blob_bytes(blob->master);
    } else {
        return blob->bytes;
    }
}
