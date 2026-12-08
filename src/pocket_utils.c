#include "pocket_internals.h"

pk_u32 pk_size_t_to_u32(Pocket lisp, size_t value) {
    if (value > UINT32_MAX) {
        pk_errors(lisp, pk_str("value is greater than u32 max"));
        return 0;
    } else {
        return (pk_u32)value;
    }
}

PKStr pk_blob_to_str(PKBlob bytes) {
    return (PKStr) {
        .c = (char *)bytes.e,
        .length = bytes.length,
    };
}

PKSliceOrient pk_slice_orient_new(pk_u32 from, pk_u32 to, pk_u8 reverse, pk_u8 out_of_bounds) {
    return (PKSliceOrient) {
        .to = to,
        .from = from,
        .reverse = reverse,
        .out_of_bounds = out_of_bounds,
    };
}

PKSliceOrient pk_slice_orient(pk_u32 length, pk_u32 from, pk_u32 to) {
    if (from > to) {
        return pk_slice_orient_new(to, from, PK_TRUE, (from > length));
    } else {
        return pk_slice_orient_new(from, to, PK_FALSE, (to > length));
    }
}

PKStr pk_slice_orient_str(PKSliceOrient orient, PKStr string) {
    return (PKStr) {
        .c = string.c + orient.from,
        .length = (orient.to - orient.from),
    };
}

PKBlob pk_slice_orient_bytes(PKSliceOrient orient, PKBlob bytes) {
    return (PKBlob) {
        .e = bytes.e + orient.from,
        .length = (orient.to - orient.from),
    };
}

pk_u32 pk_index_relative(pk_u32 i, pk_u32 length) {
    return length - i - 1;
}

pk_u8 pk_byte_cast(Pocket lisp, pk_u32 word) {
    if (word == UCHAR_MAX) {
        pk_errors(lisp, pk_str("word bigger than byte max: 255"));
        return 0;
    } else {
        return (pk_u8)word;
    }
}

pk_u8 pk_byte_inc(Pocket lisp, pk_u8 byte) {
    if (byte == UCHAR_MAX) {
        pk_errors(lisp, pk_str("too many arguments, max: 255"));
        return 0;
    } else {
        return byte + 1;
    }
}

PKBlob pk_blob_alloc(Pocket lisp, pk_u32 length) {
    if (length == 0) {
        return PK_BLOB_EMPTY;
    }
    pk_u8 *buffer = pk_malloc(lisp, length * sizeof(pk_u8));
    return (PKBlob) {
        .e = buffer,
        .length = length,
    };
}

PKBlob pk_blob_dupe(Pocket lisp, PKBlob input) {
    if (input.length == 0) {
        return PK_BLOB_EMPTY;
    }
    pk_u8 *buffer = pk_malloc(lisp, input.length * sizeof(pk_u8));
    
    (void)memcpy(buffer, input.e, input.length);
    
    return (PKBlob) {
        .e = buffer,
        .length = input.length,
    };
}

bool pk_blob_eq(PKBlob a, PKBlob b) {
    if (a.length != b.length) return false;
    if (a.length == 0) return true;
    return (bool)(memcmp(a.e, b.e, a.length) == 0);
}

void pk_blob_free(Pocket lisp, PKBlob *blob) {
    pk_free(lisp, blob->e, blob->length * sizeof(pk_u8));
    *blob = PK_BLOB_EMPTY;
}

pk_u8 pk_blob_to_byte(Pocket lisp, PKBlob blob) {
    if (blob.length == 0) {
        pk_errors(lisp, pk_str("cannot convert a blob of 0 length to a byte"));
        return 0;
    }
    if (blob.length > 1) {
        pk_errors(lisp, pk_str("cannot convert a blob of length greater than 1 to a byte"));
        return 0;
    }
    return blob.e[0];
}

pk_u16 pk_bytes_read_u16(pk_u8 *bytes, pk_u32 i) {
    return (pk_u16)((pk_u16)bytes[i] | ((pk_u16)bytes[i + 1] << 8));
}

pk_u32 pk_bytes_read_u32(pk_u8 *bytes, pk_u32 i) {
    return (pk_u32)bytes[i]
        | ((pk_u32)bytes[i + 1] << 8)
        | ((pk_u32)bytes[i + 2] << 16)
        | ((pk_u32)bytes[i + 3] << 24);
}

void pk_blob_reverse_mut(PKBlob blob) {
    if (blob.length <= 1) return;
    
    for (pk_u32 i = 0, j = blob.length - 1; i < j; i++, j--) {
        pk_u8 temp = blob.e[i];
        blob.e[i] = blob.e[j];
        blob.e[j] = temp;
    }
}

PKAccum pk_accum_new_with(Pocket lisp, PKAtom *init) {
    return (PKAccum) {
        .lisp = lisp,
        .head = init,
        .tail = init,
    };
}
    
PKAccum pk_accum_new(Pocket lisp) {
    return pk_accum_new_with(lisp, &PK_ATOM_NIL);
}

void pk_accum_push(PKAccum *acc, PKAtom *atom) {
    PKAtomCons *cons = pk_atom_list1(acc->lisp, atom);

    if (pk_atom_is_nil(acc->head)) {
        acc->head = (PKAtom *)cons;
    } else {
        acc->tail->cons.cdr = (PKAtom *)cons;
    }
    acc->tail = (PKAtom *)cons;
}

void pk_array_push(Pocket lisp, PKArray *array, PKAtom *atom, pk_u32 init_capacity) {
    if (array->count >= array->capacity) {
        pk_u32 new_capacity = pk_grow_capacity(lisp, array->capacity, init_capacity);
        PKAtom **new_e = pk_realloc(lisp, array->e, array->capacity * sizeof(PKAtom *), new_capacity * sizeof(PKAtom *));
        array->e = new_e;
        array->capacity = new_capacity;
    }
    array->e[array->count++] = atom;
}

void pk_array_deinit(Pocket lisp, PKArray *array) {
    pk_free(lisp, array->e, array->capacity * sizeof(PKAtom *));
    *array = PK_ARRAY_EMPTY;
}

PKAtoms pk_array_slice(PKArray *array) {
    return (PKAtoms) {
        .e = array->e,
        .length = array->count,
    };
}

PKAtoms pk_atoms_slice(PKAtoms atoms, pk_u32 slice)  {
    return (PKAtoms) {
        .e = atoms.e + slice,
        .length = atoms.length - slice,
    };
}

void pk_bytes_push(Pocket lisp, PKBytes *bytes, pk_u8 byte, pk_u32 init_capacity) {
    if (bytes->count >= bytes->capacity) {
        pk_u32 new_capacity = pk_grow_capacity(lisp, bytes->capacity, init_capacity);
        pk_u8 *new_e = pk_realloc(lisp, bytes->e, bytes->capacity * sizeof(pk_u8), new_capacity * sizeof(pk_u8));
        bytes->e = new_e;
        bytes->capacity = new_capacity;
    }
    bytes->e[bytes->count++] = byte;
}

PKBlob pk_bytes_slice(PKBytes *bytes) {
    return (PKBlob) {
        .e = bytes->e,
        .length = bytes->count,
    };
}

void pk_bytes_deinit(Pocket lisp, PKBytes *bytes) {
    pk_free(lisp, bytes->e, bytes->capacity * sizeof(pk_u8));
    *bytes = PK_BYTES_EMPTY;
}

void pk_atoms_free(Pocket lisp, PKAtoms *atoms) {
    pk_free(lisp, atoms->e, atoms->length * sizeof(PKAtom *));
    *atoms = PK_ATOMS_EMPTY;
}

pk_u32 pk_hash_djb2(PKStr string) {
    pk_u32 hash = 5381;
    pk_u32 i = 0;
    for (i = 0; i < string.length; ++i) {
        hash = ((hash << 5) + hash) + (pk_u32)string.c[i];
    }
    return hash;
}

pk_u32 pk_hash_pointer(void *ptr) {
    uintptr_t p = (uintptr_t)ptr;
    return (pk_u32)(p >> 3);
}

bool pk_float_is_whole(float floater, int *integer) {
    if (!(((double)floater >= (double)INT_MIN) && ((double)floater <= (double)INT_MAX))) {
        return false;
    }

    int result = (int)floater;
    if ((float)result != floater) {
        return false;
    }

    *integer = result;
    return true;
}
