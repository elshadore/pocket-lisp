#ifndef POCKET_LISP_INTERNALS_H
#define POCKET_LISP_INTERNALS_H

#include "../include/pocket.h"
#include <stdlib.h>
#include <stdio.h>
#include <setjmp.h>

#define PK_FALSE (0)
#define PK_TRUE (1)

typedef union PKAtomData_ PKAtom;

typedef enum PK_NUMBER_CONV_ {
    PK_NUMBER_CONV_FLOAT_CONV = 0,
    PK_NUMBER_CONV_STRICT = 1,
} PK_NUMBER_CONV;

typedef enum PK_SYMTY_ {
    PK_SYMTY_SYMBOL = 0,
    PK_SYMTY_KEYWORD,
} PK_SYMTY;

#define PK_ATOMS_EMPTY (PKAtoms){.e = NULL, .length = 0}

typedef struct PKAtoms_ {
    PKAtom **e;
    size_t length;
} PKAtoms;

#define PK_ARRAY_EMPTY (PKArray){.e = NULL, .count = 0, .capacity = 0}

typedef struct PKArray_ {
    PKAtom **e;
    size_t count;
    size_t capacity;
} PKArray;

#define PK_BYTES_EMPTY (PKBytes){.e = NULL, .count = 0, .capacity = 0}

typedef struct PKBytes_ {
    pk_u8 *e;
    size_t count;
    size_t capacity;
} PKBytes;

typedef enum PK_HASHMAP_INSERT_ {
    PK_HASHMAP_INSERT_NORMAL = 0,
    PK_HASHMAP_INSERT_UNIQUE = 1,
} PK_HASHMAP_INSERT;

#define PK_HASHMAP_SLOT_UNOCCUPIED (0)
#define PK_HASHMAP_SLOT_OCCUPIED (1)
#define PK_HASHMAP_SLOT_DELETED (2)

typedef struct PKHashmapSlot_ {
    PKAtom *key;
    PKAtom *value;
    pk_u8 state;
} PKHashmapSlot;

#define PK_HASHMAP_EMPTY (PKHashmap){.e = NULL, .count = 0, .capacity = 0}

typedef struct PKHashmap_ {
    PKHashmapSlot *e;
    size_t count;
    size_t capacity;
} PKHashmap;

typedef struct PKSliceOrient_ {
    size_t from;
    size_t to;
    pk_u8 reverse;
    pk_u8 out_of_bounds;
} PKSliceOrient;

typedef enum PK_WRITER_FLAGS_ {
    PK_WRITER_FLAGS_NONE = 0,
    PK_WRITER_FLAGS_PRETTY = (1 << 0),
    PK_WRITER_FLAGS_HEX = (1 << 1),
    PK_WRITER_FLAGS_OCT = (1 << 2),
    PK_WRITER_FLAGS_BINARY = PK_WRITER_FLAGS_HEX | PK_WRITER_FLAGS_OCT,
} PK_WRITER_FLAGS;

#define PK_WRITER_EMPTY (PKWriter) {.e = NULL, .count = 0, .capacity = 0}
#define PK_PRETTY_WIDTH 80

typedef struct PKWriter_ {
    pk_u8 *e;
    size_t count;
    size_t capacity;
} PKWriter;

typedef struct PKParser_ {
    PKStr str;
    size_t curr;
    size_t line;
    size_t bol;
    char c;
    bool data_mode;
} PKParser;

#define PK_QQ_EMPTY (PKQQ){ \
    .count = 0, \
    .spliced_count = 0, \
    .spliced = false, \
    .spliced_last = false, \
    .packed_cons = false, \
}

typedef struct PKQQ_ {
    size_t count;
    size_t spliced_count;
    bool spliced;
    bool spliced_last;
    bool packed_cons;
} PKQQ;

typedef struct PKBodyProps_ {
    PKAtom *props;
    PKAtom *body;
} PKBodyProps;

typedef struct PKCompiler_ PKCompiler;
struct PKCompiler_ {
    PKBytes bc;
    PKArray atoms;
    PK_CALL type;
    size_t addr;
    bool transferred;
    PKCompiler *next;
};

typedef struct PKAtomCompileData_ {
    PKCompiler c;
    PKAtom *value;
    PK_MODE mode;
    PKAtom *result;
} PKAtomCompileData;

typedef struct PKCompileLambdaData_ {
    PKCompiler c;
    PKAtom *args;
    PKAtom *body;
} PKCompileLambdaData;

typedef struct PKLambdaArgs_ {
    pk_u8 args;
    pk_u8 arity;
    pk_u8 option;
} PKLambdaArgs;

typedef struct PKAccum_ {
    Pocket lisp;
    PKAtom *head;
    PKAtom *tail;
} PKAccum;

typedef enum PK_FUNTY_ {
    PK_FUNTY_C = 0,
    PK_FUNTY_LISP,
} PK_FUNTY;

#define PK_CALLCONV_EMPTY (PKCallConv){.args = 0, .variadic_count = 0, .extra_nils = 0}

typedef struct PKCallConv_ {
    size_t args;
    size_t variadic_count;
    size_t extra_nils;
} PKCallConv;

#define PK_ATOMTY_ILLEGAL (0)
#define PK_ATOMTY_FREE (1)
#define PK_ATOMTY_DESTROYED (2)
#define PK_ATOMTY_UNDEFINED (3)
#define PK_ATOMTY_NIL (4)
#define PK_ATOMTY_TRUE (5)
#define PK_ATOMTY_NUMBER (6)
#define PK_ATOMTY_STRING (7)
#define PK_ATOMTY_SYMBOL (8)
#define PK_ATOMTY_KEYWORD (9)
#define PK_ATOMTY_CONS (10)
#define PK_ATOMTY_ARRAY (11)
#define PK_ATOMTY_OBJECT (12)
#define PK_ATOMTY_CFUN (13)
#define PK_ATOMTY_LFUN (14)
#define PK_ATOMTY_BLOB (15)

typedef enum PKAtomKind_ {
    PK_ATOMKIND_VALUE = 0,
    PK_ATOMKIND_OBJECT = 1,
} PKAtomKind;

#define PK_ATOMFLAG_NONE (0)
#define PK_ATOMFLAG_MARKED (1 << 0)
#define PK_ATOMFLAG_IMMORTAL (1 << 1)

typedef struct PKAtomHeader_ {
    pk_u8 type;
    pk_u8 flags;
} PKAtomHeader;

typedef struct PKAtomFree_ PKAtomFree;
struct PKAtomFree_ {
    PKAtomHeader header;
    PKAtomFree *next;
};

#define PK_NUMTY_INT (0)
#define PK_NUMTY_FLOAT (1)

typedef struct PKNum_ {
    pk_u8 num_type;
    union {
        int i;
        float f;
    } as;
} PKNum;

typedef struct PKAtomNumber_ {
    PKAtomHeader header;
    PKNum num;
} __attribute__((aligned(sizeof(void *)))) PKAtomNumber;

typedef struct PKAtomString_ PKAtomString;
struct PKAtomString_ {
    PKAtomHeader header;
    pk_u8 slice;
    PKAtomString *master;
    PKStr str;
};

typedef struct PKAtomSymbol_ {
    PKAtomHeader header;
    PKAtomString *name;
    PKAtom *var;
    PKAtom *fun;
    PKHashmap props;
} PKAtomSymbol;

typedef struct PKAtomKeyword_ {
    PKAtomHeader header;
    PKAtomString *name;
} PKAtomKeyword;

typedef struct PKAtomCons_ {
    PKAtomHeader header;
    PKAtom *car;
    PKAtom *cdr;
} PKAtomCons;

#define PK_INT_ARITY_NORMAL (0)
#define PK_INT_ARITY_OPTIONAL (1)
#define PK_INT_ARITY_VARIADIC (2)
#define PK_INT_ARITY_KEYLIST (3)

typedef struct PKArity_ {
    pk_u8 type;
    pk_u8 args;
    pk_u8 options;
} PKArity;

typedef struct PKAtomCFun_ {
    PKAtomHeader header;
    PKArity arity;
    void *user_closure;
    PKFun fun;
    PKHashmap props;
} PKAtomCFun;

#define PK_OP_ILLEGAL (0)
#define PK_OP_NOP (1)
#define PK_OP_RET (2)
#define PK_OP_LOAD_U8 (3)
#define PK_OP_LOAD_U16 (4)
#define PK_OP_LOAD_U32 (5)
#define PK_OP_LOAD_NIL (6)
#define PK_OP_LOAD_TRUE (7)
#define PK_OP_CALL_U8 (8)
#define PK_OP_CALL_U16 (9)
#define PK_OP_CALL_U32 (10)
#define PK_OP_BLOCK_BEGIN (11)
#define PK_OP_BLOCK_END (12)
#define PK_OP_BLOCK_CLEAR (13)
#define PK_OP_JMP_UNLESS (14)
#define PK_OP_JMP (15)
#define PK_OP_JMP_BACK (16)
#define PK_OP_SET_VAR (17)
#define PK_OP_SET_FUN (18)
#define PK_OP_LET_U8 (19)
#define PK_OP_LET_U16 (20)
#define PK_OP_LET_U32 (21)
#define PK_OP_FLET_U8 (22)
#define PK_OP_FLET_U16 (23)
#define PK_OP_FLET_U32 (24)
#define PK_OP_FETCH_U8 (25)
#define PK_OP_FETCH_U16 (26)
#define PK_OP_FETCH_U32 (27)
#define PK_OP_FFETCH_U8 (28)
#define PK_OP_FFETCH_U16 (29)
#define PK_OP_FFETCH_U32 (30)
#define PK_OP_MAKE_LIST_U8 (31)
#define PK_OP_MAKE_LIST_U16 (32)
#define PK_OP_MAKE_LIST_U32 (33)
#define PK_OP_MAKE_LIST_PACKED_U8 (34)
#define PK_OP_MAKE_LIST_PACKED_U16 (35)
#define PK_OP_MAKE_LIST_PACKED_U32 (36)
#define PK_OP_MERGE_LISTS_U8 (37)
#define PK_OP_MERGE_LISTS_U16 (38)
#define PK_OP_MERGE_LISTS_U32 (39)
#define PK_OP_STRCAT_U8 (40)
#define PK_OP_STRCAT_U16 (41)
#define PK_OP_STRCAT_U32 (42)
#define PK_OP_JMP_WHEN (43)
#define PK_OP_DUPE_U8 (44)
#define PK_OP_DUPE_U16 (45)
#define PK_OP_DUPE_U32 (46)
#define PK_OP_CAR (47)
#define PK_OP_CAR_STRICT (48)
#define PK_OP_CDR (49)
#define PK_OP_CDR_STRICT (50)
#define PK_OP_PROTECT_BEGIN (51)
#define PK_OP_PROTECT_END (52)
#define PK_OP_BLOCK_POP (53)
#define PK_OP_POP (54)
#define PK_OP_POPN_U8 (55)
#define PK_OP_POPN_U16 (56)
#define PK_OP_POPN_U32 (57)
#define PK_OP_SWAP (58)
#define PK_OP_LIST_POP (59)
#define PK_OP_LIST_POP_OPTIONAL (60)
#define PK_OP_LIST_POP_REST (61)
#define PK_OP_LOAD_NUMBER_U8 (62)
#define PK_OP_LET_ENVIRONMENT (63)
#define PK_OP_UNWIND_PROTECT_BEGIN (64)
#define PK_OP_UNWIND_PROTECT_CALL (65)
#define PK_OP_UNWIND_PROTECT_END (66)
#define PK_OP_KEYWORDS_U8 (67)
#define PK_OP_KEYWORDS_U16 (68)
#define PK_OP_KEYWORDS_U32 (69)

typedef enum PK_OPCODE_TY_ {
    PK_OPCODE_TY_NORMAL = 0,
    PK_OPCODE_TY_LOAD,
    PK_OPCODE_TY_LIT
} PK_OPCODE_TY;

#define PK_LFUNTY_REFERENCE (0)
#define PK_LFUNTY_INLINE (1)

typedef struct PKLFunCode_ {
    PKBlob bc;
    PKAtoms atoms;
} PKLFunCode;

typedef struct PKAtomLFun_ PKAtomLFun;
struct PKAtomLFun_ {
    PKAtomHeader header;
    PKArity arity;
    // PKAtomLFun *master;
    PKLFunCode code;
    PKHashmap props;
};

typedef struct PKAtomArray_ {
    PKAtomHeader header;
    PKArray atoms;
} PKAtomArray;

typedef struct PKAtomObject_ PKAtomObject;
struct PKAtomObject_ {
    PKAtomHeader header;
    PKAtomObject *master;
    PKAtomSymbol *type;
    void *ptr;
    size_t size;
    PKGCFun gc;
    PKHashmap props;
};

typedef struct PKAtomBlob_ PKAtomBlob;
struct PKAtomBlob_ {
    PKAtomHeader header;
    pk_u8 slice;
    PKAtomBlob *master;
    PKBlob bytes;
};

typedef union PKAtomData_ {
    PKAtomHeader header;
    PKAtomFree free;
    PKAtomNumber number;
    PKAtomString string;
    PKAtomSymbol symbol;
    PKAtomKeyword keyword;
    PKAtomCons cons;
    PKAtomCFun cfun;
    PKAtomLFun lfun;
    PKAtomArray array;
    PKAtomObject object;
    PKAtomBlob blob;
} PKAtomData;

typedef struct PKJmp_ PKJmp;
struct PKJmp_ {
    jmp_buf buf;
};

#define PK_FRAME_EMPTY (PKFrame){ \
    .stack_offset = 0, \
    .stack_length = 0, \
    .let_offset = 0, \
    .catch = NULL, \
    .jmp = NULL, \
    .mode = PK_FRAME_MODE_PROTECT, \
    .ident = &PK_ATOM_NIL, \
    .cache = &PK_ATOM_NIL, \
}

#define PK_FRAME_MODE_NORMAL (0)
#define PK_FRAME_MODE_PROTECT (1)
#define PK_FRAME_MODE_CATCH (2)

typedef struct PKFrame_ {
    size_t stack_offset;
    size_t stack_length;
    size_t let_offset;
    PKAtom *catch;
    PKJmp *jmp;
    pk_u8 mode;
    PKAtom *ident;
    PKAtom *cache;
} PKFrame;

#define PK_FRAMES_EMPTY (PKFrames){.e = NULL, .count = 0, .capacity = 0}

typedef struct PKFrames {
    PKFrame *e;
    size_t count;
    size_t capacity;
} PKFrames;

typedef struct PKLet_ {
    PK_ENV env;
    PKAtomSymbol *symbol;
    PKAtom *restore;
    PKAtomObject *object;
} PKLet;

#define PK_LETS_EMPTY (PKLets){.e = NULL, .count = 0, .capacity = 0}

typedef struct PKLets_ {
    PKLet *e;
    size_t count;
    size_t capacity;
} PKLets;

#define PK_POOL_MAX (1024)
typedef struct PKPool_ PKPool;

struct PKPool_ {
    PKAtomData e[PK_POOL_MAX];
    PKPool *next;
};

typedef struct PKVM_ {
    PKAtomLFun *lfun;
    PKLFunCode code;
    size_t curr;
    pk_u8 op;
    bool finished;
} PKVM;

#define PK_CACHE_EMPTY (PKCache) { \
    .user = NULL, \
    .fastcall = NULL, \
    .lambda = NULL, \
    .macro = NULL, \
    .defvar = NULL, \
    .defun = NULL, \
    .defmacro = NULL, \
    .progn = NULL, \
    .sym_if = NULL, \
    .sym_while = NULL, \
    .error = NULL, \
    .error_trace = NULL, \
    .throw = NULL, \
    .throw_type = NULL, \
    .throw_value = NULL, \
    .var = NULL, \
    .fvar = NULL, \
    .setq = NULL, \
    .fsetq = NULL, \
    .let = NULL, \
    .let_star = NULL, \
    .let_environment = NULL, \
    .unwind_protect = NULL, \
    .flet = NULL, \
    .flet_star = NULL, \
    .block = NULL, \
    .apply = NULL, \
    .macro_apply = NULL, \
    .quote = NULL, \
    .quasiquote = NULL, \
    .unquote = NULL, \
    .unquote_splice = NULL, \
    .string_substitute = NULL, \
    .decimal = NULL, \
    .octal = NULL, \
    .hexadecimal = NULL, \
    .binary = NULL, \
    .number_print_style = NULL, \
    .pretty_printing = NULL, \
    .gc_mode = NULL, \
    .sym_auto = NULL, \
    .manual = NULL, \
    .kw_opt = NULL, \
    .kw_optional = NULL, \
    .kw_rest = NULL, \
    .kw_doc = NULL, \
    .kw_macro = NULL, \
    .special_form_marker = NULL, \
}

typedef struct PKCache_ {
    PKAtomSymbol *user;
    PKAtomSymbol *fastcall;
    PKAtomSymbol *lambda;
    PKAtomSymbol *macro;
    PKAtomSymbol *defvar;
    PKAtomSymbol *defun;
    PKAtomSymbol *defmacro;
    PKAtomSymbol *progn;
    PKAtomSymbol *sym_if;
    PKAtomSymbol *sym_while;
    PKAtomSymbol *sym_and;
    PKAtomSymbol *sym_or;
    PKAtomSymbol *error;
    PKAtomSymbol *error_trace;
    PKAtomSymbol *throw;
    PKAtomSymbol *throw_type;
    PKAtomSymbol *throw_value;
    PKAtomSymbol *var;
    PKAtomSymbol *fvar;
    PKAtomSymbol *setq;
    PKAtomSymbol *fsetq;
    PKAtomSymbol *let;
    PKAtomSymbol *let_star;
    PKAtomSymbol *let_environment;
    PKAtomSymbol *protect;
    PKAtomSymbol *unwind_protect;
    PKAtomSymbol *flet;
    PKAtomSymbol *flet_star;
    PKAtomSymbol *block;
    PKAtomSymbol *apply;
    PKAtomSymbol *macro_apply;
    PKAtomSymbol *quote;
    PKAtomSymbol *quasiquote;
    PKAtomSymbol *unquote;
    PKAtomSymbol *unquote_splice;
    PKAtomSymbol *string_substitute;
    PKAtomSymbol *decimal;
    PKAtomSymbol *octal;
    PKAtomSymbol *hexadecimal;
    PKAtomSymbol *binary;
    PKAtomSymbol *number_print_style;
    PKAtomSymbol *pretty_printing;
    PKAtomSymbol *gc_mode;
    PKAtomSymbol *sym_auto;
    PKAtomSymbol *manual;
    PKAtomKeyword *kw_opt;
    PKAtomKeyword *kw_optional;
    PKAtomKeyword *kw_rest;
    PKAtomKeyword *kw_key;
    PKAtomKeyword *kw_doc;
    PKAtomKeyword *kw_macro;
    PKAtomSymbol *special_form_marker;
} PKCache;

typedef struct PKGarbageCollect_ {
    size_t auto_collections;
    size_t manual_collections;
    size_t atoms_collected;
    bool enabled;
} PKGarbageCollect;

#define PK_GARBAGE_COLLECT_EMPTY (PKGarbageCollect) { \
    .auto_collections = 0, \
    .manual_collections = 0, \
    .atoms_collected = 0, \
    .enabled = false, \
}

#define POCKET_LISP_MACHINE_EMPTY (PocketLispMachine) { \
    .user_env = NULL, \
    .alloc = NULL, \
    .stack = PK_ARRAY_EMPTY, \
    .lets = PK_LETS_EMPTY, \
    .frames = PK_FRAMES_EMPTY, \
    .symbolizer = PK_HASHMAP_EMPTY, \
    .keywordizer = PK_HASHMAP_EMPTY, \
    .cloner = PK_HASHMAP_EMPTY, \
    .writer = PK_WRITER_EMPTY, \
    .gensym_counter = 0, \
    .gc = PK_GARBAGE_COLLECT_EMPTY, \
    .current_frame = PK_FRAME_EMPTY, \
    .pool = NULL, \
    .free = NULL, \
    .cache = PK_CACHE_EMPTY, \
}

typedef struct PocketLispMachine_ {
    void *user_env;
    PKAllocFun alloc;
    PKArray stack;
    PKLets lets;
    PKFrames frames;
    PKFrame current_frame;
    PKHashmap symbolizer;
    PKHashmap keywordizer;
    PKHashmap cloner;
    PKWriter writer;
    size_t gensym_counter;
    PKGarbageCollect gc;
    PKPool *pool;
    PKAtomFree *free;
    PKCache cache;
} PocketLispMachine;

#define PK_ATOM_STRING_CACHE_LENGTH (128)
#define PK_ATOM_NUMBER_CACHE_LENGTH (101)

extern PKAtom PK_ATOM_NIL;
extern PKAtom PK_ATOM_TRUE;
extern PKAtom PK_ATOM_UNDEFINED;
extern PKAtomString PK_ATOM_EMPTY_STRING;
extern PKAtomString PK_ATOM_OUT_OF_MEMORY;
extern PKAtomBlob PK_ATOM_EMPTY_BLOB;
extern PKAtomString PK_ATOM_STRING_CACHE[PK_ATOM_STRING_CACHE_LENGTH];
extern PKAtomNumber PK_ATOM_NUMBER_CACHE[PK_ATOM_NUMBER_CACHE_LENGTH];

size_t pk_grow_capacity(Pocket lisp, size_t old_capacity, size_t init_capacity);
    
void *pk_malloc(Pocket lisp, size_t size);
void *pk_realloc(Pocket lisp, void *ptr, size_t old_size, size_t new_size);
void pk_free(Pocket lisp, void *ptr, size_t old_size);

void pk_pool_expand(Pocket lisp);

PKAtom *pk_atom_alloc(Pocket lisp);
void pk_atom_free(Pocket lisp, PKAtom *atom);

void pk_throw_clear(Pocket lisp);
void pk_error_atom(Pocket lisp, PKAtom *message);
void pk_error_type(Pocket lisp, PKAtom *found, PK_TYPE expected);
void pk_error_type2(Pocket lisp, PKAtom *found, PK_TYPE expected1, PK_TYPE expected2);
void pk_error_type3(Pocket lisp, PKAtom *found, PK_TYPE expected1, PK_TYPE expected2, PK_TYPE expected3);
void pk_error_type4(Pocket lisp, PKAtom *found, PK_TYPE expected1, PK_TYPE expected2, PK_TYPE expected3, PK_TYPE expected4);
void pk_error_type5(Pocket lisp, PKAtom *found, PK_TYPE expected1, PK_TYPE expected2, PK_TYPE expected3, PK_TYPE expected4, PK_TYPE expected5);
void pk_error_writer(Pocket lisp);
PKAtom *pk_error_value(Pocket lisp);

bool pk_atom_eq(Pocket lisp, PKAtom *lhs, PKAtom *rhs);
bool pk_atom_eq_atoms(Pocket lisp, PKAtoms atoms);
bool pk_atom_struct_eq(Pocket lisp, PKAtom *lhs, PKAtom *rhs);
bool pk_atom_struct_eq_atoms(Pocket lisp, PKAtoms atoms);
bool pk_atom_object_eq(Pocket lisp, PKAtom *lhs, PKAtom *rhs);
bool pk_atom_object_eq_atoms(Pocket lisp, PKAtoms atoms);
bool pk_atom_text_qeq(Pocket lisp, PKAtom *text, PKStr cmp);
size_t pk_atom_hash(PKAtom *atom);

bool pk_atom_is_nil(PKAtom *atom);
bool pk_atom_is_true(PKAtom *atom);
bool pk_atom_is_undefined(PKAtom *atom);

PKAtomKind pk_atom_kind(PKAtom *atom);

PKAtom *pk_atom_clone(Pocket lisp, PKAtom *atom);

void pk_atom_assert_type(Pocket lisp, PKAtom *atom, PKAtomSymbol *type);

bool pk_atom_is_circular(Pocket lisp, PKAtom *atom);
bool pk_atom_is_cons(PKAtom *atom);
bool pk_atom_is_int(PKAtom *atom);
bool pk_atom_is_byte(PKAtom *atom);
bool pk_atom_is_float(PKAtom *atom);
bool pk_atom_is_number(PKAtom *atom);
bool pk_atom_is_string(PKAtom *atom);
bool pk_atom_is_blob(PKAtom *atom);
bool pk_atom_is_character(PKAtom *atom);
bool pk_atom_is_symbol(PKAtom *atom);
bool pk_atom_is_keyword(PKAtom *atom);
bool pk_atom_is_cfun(PKAtom *atom);
bool pk_atom_is_lfun(PKAtom *atom);
bool pk_atom_is_function(PKAtom *atom);
bool pk_atom_is_array(PKAtom *atom);
bool pk_atom_is_object(PKAtom *atom);
bool pk_atom_is_immortal(PKAtom *atom);
bool pk_atom_is_macro(Pocket lisp, PKAtom *atom);

PKAtom *pk_atom_assert_nil(Pocket lisp, PKAtom *atom);
PKAtomCons *pk_atom_assert_cons(Pocket lisp, PKAtom *atom);
PKAtomNumber *pk_atom_assert_number(Pocket lisp, PKAtom *atom);
PKAtomString *pk_atom_assert_string(Pocket lisp, PKAtom *atom);
PKAtomString *pk_atom_assert_string_nil_is_empty(Pocket lisp, PKAtom *atom);
PKAtomSymbol *pk_atom_assert_symbol(Pocket lisp, PKAtom *atom);
PKAtomKeyword *pk_atom_assert_keyword(Pocket lisp, PKAtom *atom);
PKAtomLFun *pk_atom_assert_lfun(Pocket lisp, PKAtom *atom);
PKAtomLFun *pk_atom_assert_lfun_or_lmacro(Pocket lisp, PKAtom *atom);
PKAtomCFun *pk_atom_assert_cfun(Pocket lisp, PKAtom *atom);
PKAtomArray *pk_atom_assert_array(Pocket lisp, PKAtom *atom);
PKAtomObject *pk_atom_assert_object(Pocket lisp, PKAtom *atom);
PKAtomBlob *pk_atom_assert_blob(Pocket lisp, PKAtom *atom);

PKAtom *pk_atom_new_nil(Pocket lisp);
PKAtom *pk_atom_new_true(Pocket lisp);
PKAtom *pk_atom_new_undefined(Pocket lisp);
PKAtom *pk_atom_bool(Pocket lisp, bool boolean);

PKAtomString *pk_atom_string_nomemcpy(Pocket lisp, PKStr string, PKAtomString *master, pk_u8 slice);
PKAtomString *pk_atom_string(Pocket lisp, PKStr string);
PKAtomString *pk_atom_string_char(Pocket lisp, char c);
PKAtomString *pk_atom_string_alloc(Pocket lisp, size_t length);
PKAtomString *pk_atom_stringc(Pocket lisp, const char *cstring);
PKAtomString *pk_atom_string_cat(Pocket lisp, PKAtoms atoms);
PKAtomString *pk_atom_string_reverse(Pocket lisp, PKStr input);
PKAtomString *pk_atom_string_el(Pocket lisp, PKAtomString *string, size_t index);
PKAtom *pk_atom_string_split(Pocket lisp, PKAtomString *string, PKAtomString *pattern, bool trim);
PKAtomString *pk_atom_string_slice(Pocket lisp, PKAtomString *string, size_t from, size_t to);
bool pk_atom_string_eq(Pocket lisp, PKAtomString *lhs, PKAtomString *rhs);
PKAtomString *pk_atom_string_make(Pocket lisp, size_t count, PKAtomString *fill);
bool pk_atom_string_is_numeric(PKAtomString *string);
bool pk_atom_string_is_alphabetic(PKAtomString *string);
bool pk_atom_string_is_whitespace(PKAtomString *string);
bool pk_atom_string_is_alphanumeric(PKAtomString *string);
bool pk_atom_string_is_graphic(PKAtomString *string);
bool pk_atom_string_is_upcase(PKAtomString *string);
bool pk_atom_string_is_downcase(PKAtomString *string);
PKAtomString *pk_atom_string_upcase(Pocket lisp, PKAtomString *string);
PKAtomString *pk_atom_string_downcase(Pocket lisp, PKAtomString *string);
PKAtomString *pk_atom_string_map(Pocket lisp, PKAtomString *string, PKAtom *function);
PKAtomString *pk_atom_string_filter(Pocket lisp, PKAtomString *string, PKAtom *function);
PKAtom *pk_atom_string_reduce(Pocket lisp, PKAtomString *string, PKAtom *function, PKAtom *init);

PKAtomBlob *pk_atom_blob_nomemcpy(Pocket lisp, PKBlob blob, PKAtomBlob *master, pk_u8 slice);
PKAtomBlob *pk_atom_blob_alloc(Pocket lisp, size_t length);
PKAtomBlob *pk_atom_blob(Pocket lisp, PKBlob blob);
PKAtomBlob *pk_atom_blob_cat(Pocket lisp, PKAtoms atoms);
PKAtom *pk_atom_blob_el(Pocket lisp, PKAtomBlob *blob, size_t index);
size_t pk_atom_blob_length(Pocket lisp, PKAtomBlob *blob);
PKAtomString *pk_atom_blob_to_string(Pocket lisp, PKAtomBlob *blob);
PKAtomBlob *pk_atom_blob_reverse(Pocket lisp, PKBlob input);
PKAtomBlob *pk_atom_blob_slice(Pocket lisp, PKAtomBlob *blob, size_t from, size_t to);
PKAtom *pk_atom_blob_split(Pocket lisp, PKAtomBlob *blob, PKAtom *pattern, bool trim);
bool pk_atom_blob_eq(Pocket lisp, PKAtomBlob *lhs, PKAtomBlob *rhs);
PKAtomBlob *pk_atom_blob_make(Pocket lisp, size_t count, PKAtom *fill);
PKAtomBlob *pk_atom_blob_map(Pocket lisp, PKAtomBlob *blob, PKAtom *function);
PKAtomBlob *pk_atom_blob_filter(Pocket lisp, PKAtomBlob *blob, PKAtom *function);
PKAtom *pk_atom_blob_reduce(Pocket lisp, PKAtomBlob *blob, PKAtom *function, PKAtom *init);
PKStr pk_atom_as_string(Pocket lisp, PKAtom *atom);
size_t pk_atom_string_length(Pocket lisp, PKAtomString *string);

char pk_atom_str_to_char(Pocket lisp, PKStr string);
PKAtomSymbol *pk_atom_string_to_symbol(Pocket lisp, PKAtomString *string);
PKAtomKeyword *pk_atom_string_to_keyword(Pocket lisp, PKAtomString *string);
PKAtomBlob *pk_atom_string_to_bytes(Pocket lisp, PKAtomString *string);
bool pk_atom_string_cmp(PKAtomString *string, PKStr comp);

PKAtomCons *pk_atom_cons(Pocket lisp, PKAtom *car, PKAtom *cdr);
PKAtom *pk_atom_car(Pocket lisp, PKAtom *atom, PKAtom *or);
PKAtom *pk_atom_cdr(Pocket lisp, PKAtom *atom, PKAtom *or);
PKAtom *pk_atom_car_strict(Pocket lisp, PKAtom *atom);
PKAtom *pk_atom_cdr_strict(Pocket lisp, PKAtom *atom);
PKAtom *pk_atom_second_strict(Pocket lisp, PKAtom *atom);
PKAtom *pk_atom_set_car(Pocket lisp, PKAtom *atom, PKAtom *new_car);
PKAtom *pk_atom_set_cdr(Pocket lisp, PKAtom *atom, PKAtom *new_cdr);
PKAtomCons *pk_atom_list1(Pocket lisp, PKAtom *first);
PKAtomCons *pk_atom_list2(Pocket lisp, PKAtom *first, PKAtom *second);
PKAtomCons *pk_atom_list3(Pocket lisp, PKAtom *first, PKAtom *second, PKAtom *third);
PKAtom *pk_atom_list(Pocket lisp, PKAtoms atoms);
PKAtom *pk_atom_list_make(Pocket lisp, size_t count, PKAtom *fill);
PKAtom *pk_atom_list_packed(Pocket lisp, PKAtoms atoms);
PKAtom *pk_atom_list_rev(Pocket lisp, PKAtoms atoms);
PKAtom *pk_atom_list_rev_packed(Pocket lisp, PKAtoms atoms);
void pk_atom_list_append(Pocket lisp, PKAtomCons *cons, PKAtom *atom);
PKAtom *pk_atom_list_reverse(Pocket lisp, PKAtom *list);
PKAtom *pk_atom_list_el(Pocket lisp, PKAtom *list, size_t index);
PKAtom *pk_atom_list_el_or(Pocket lisp, PKAtom *list, size_t index, PKAtom *or);
size_t pk_atom_list_length(Pocket lisp, PKAtom *list);
bool pk_atom_list_is_element(Pocket lisp, PKAtom *list, PKAtom *key);
PKAtom *pk_atom_list_split(Pocket lisp, PKAtom *list, PKAtom *pattern, bool trim);
PKAtom *pk_atom_list_map(Pocket lisp, PKAtom *list, PKAtom *function);
PKAtom *pk_atom_list_filter(Pocket lisp, PKAtom *list, PKAtom *function);
PKAtom *pk_atom_list_fap(Pocket lisp, PKAtom *list, PKAtom *function);
PKAtom *pk_atom_list_reduce(Pocket lisp, PKAtom *list, PKAtom *function, PKAtom *init);
PKAtom *pk_atom_assoc(Pocket lisp, PKAtom *alist, PKAtom *key);
PKAtom *pk_atom_alist_to_plist(Pocket lisp, PKAtom *alist);
PKAtom *pk_atom_plist_to_alist(Pocket lisp, PKAtom *plist);
PKAtom *pk_atom_list_flatten(Pocket lisp, PKAtoms atoms);
PKAtom *pk_atom_list_flatten_atom(Pocket lisp, PKAtom *list);
PKAtom *pk_atom_list_cat(Pocket lisp, PKAtoms atoms);
void pk_atom_list_to_array(Pocket lisp, PKAtom *list, PKArray *array);

PKAtomNumber *pk_atom_int(Pocket lisp, int integer);
PKAtomNumber *pk_atom_float(Pocket lisp, float floater);
PKAtomNumber *pk_atom_num(Pocket lisp, PKNum num);
PKAtomNumber *pk_atom_byte(Pocket lisp, pk_u8 byte);
PKAtomNumber *pk_atom_size_t_clamped(Pocket lisp, size_t value);
PKAtomNumber *pk_atom_size_t_assert(Pocket lisp, size_t value);
PKBlob pk_atom_number_to_bytes(PKAtomNumber *number);
void pk_atom_number_to_bytes_trimmed_writer(Pocket lisp, PKAtomNumber *number);
PKAtomBlob *pk_atom_number_to_bytes_trimmed(Pocket lisp, PKAtomNumber *number);
PKAtomNumber *pk_atom_number_add(Pocket lisp, PKAtomNumber *lhs, PKAtomNumber *rhs);
PKAtomNumber *pk_atom_number_sub(Pocket lisp, PKAtomNumber *lhs, PKAtomNumber *rhs);
PKAtomNumber *pk_atom_number_mul(Pocket lisp, PKAtomNumber *lhs, PKAtomNumber *rhs);
PKAtomNumber *pk_atom_number_div(Pocket lisp, PKAtomNumber *lhs, PKAtomNumber *rhs);
PKAtomNumber *pk_atom_number_add_vec(Pocket lisp, PKAtoms vec);
PKAtomNumber *pk_atom_number_sub_vec(Pocket lisp, PKAtoms vec);
PKAtomNumber *pk_atom_number_mul_vec(Pocket lisp, PKAtoms vec);
PKAtomNumber *pk_atom_number_div_vec(Pocket lisp, PKAtoms vec);
PKAtomNumber *pk_atom_number_mod(Pocket lisp, PKAtomNumber *lhs, PKAtomNumber *rhs);
bool pk_atom_number_eq(Pocket lisp, PKAtomNumber *lhs, PKAtomNumber *rhs);
bool pk_atom_number_lt(Pocket lisp, PKAtomNumber *lhs, PKAtomNumber *rhs);
bool pk_atom_number_lte(Pocket lisp, PKAtomNumber *lhs, PKAtomNumber *rhs);
bool pk_atom_number_gt(Pocket lisp, PKAtomNumber *lhs, PKAtomNumber *rhs);
bool pk_atom_number_gte(Pocket lisp, PKAtomNumber *lhs, PKAtomNumber *rhs);
bool pk_atom_number_eq_vec(Pocket lisp, PKAtoms vec);
bool pk_atom_number_lt_vec(Pocket lisp, PKAtoms vec);
bool pk_atom_number_lte_vec(Pocket lisp, PKAtoms vec);
bool pk_atom_number_gt_vec(Pocket lisp, PKAtoms vec);
bool pk_atom_number_gte_vec(Pocket lisp, PKAtoms vec);
PKAtom *pk_atom_logic_and(Pocket lisp, PKAtoms vec);
PKAtom *pk_atom_logic_or(Pocket lisp, PKAtoms vec);

PKAtomNumber *pk_atom_number_sin(Pocket lisp, PKAtomNumber *number);
PKAtomNumber *pk_atom_number_cos(Pocket lisp, PKAtomNumber *number);
PKAtomNumber *pk_atom_number_tan(Pocket lisp, PKAtomNumber *number);
PKAtomNumber *pk_atom_number_exp(Pocket lisp, PKAtomNumber *number);
PKAtomNumber *pk_atom_number_log(Pocket lisp, PKAtomNumber *number);
PKAtomNumber *pk_atom_number_asin(Pocket lisp, PKAtomNumber *number);
PKAtomNumber *pk_atom_number_acos(Pocket lisp, PKAtomNumber *number);
PKAtomNumber *pk_atom_number_atan(Pocket lisp, PKAtomNumber *number);
PKAtomNumber *pk_atom_number_sqrt(Pocket lisp, PKAtomNumber *number);
PKAtomNumber *pk_atom_number_floor(Pocket lisp, PKAtomNumber *number);
PKAtomNumber *pk_atom_number_ceil(Pocket lisp, PKAtomNumber *number);
PKAtomNumber *pk_atom_number_truncate(Pocket lisp, PKAtomNumber *number);
PKAtomNumber *pk_atom_number_round(Pocket lisp, PKAtomNumber *number);
bool pk_atom_number_is_byte(PKAtomNumber *number);
bool pk_atom_number_is_infinite(Pocket lisp, PKAtomNumber *number);
bool pk_atom_number_is_nan(Pocket lisp, PKAtomNumber *number);
bool pk_atom_number_is_zero(Pocket lisp, PKAtomNumber *number);
bool pk_atom_number_is_positive(Pocket lisp, PKAtomNumber *number);
bool pk_atom_number_is_negative(Pocket lisp, PKAtomNumber *number);
bool pk_atom_number_is_odd(Pocket lisp, PKAtomNumber *number);
bool pk_atom_number_is_even(Pocket lisp, PKAtomNumber *number);
PKAtomNumber *pk_atom_number_max_vec(Pocket lisp, PKAtoms vec);
PKAtomNumber *pk_atom_number_min_vec(Pocket lisp, PKAtoms vec);
PKAtomNumber *pk_atom_number_floor_div(Pocket lisp, PKAtomNumber *lhs, PKAtomNumber *rhs);
PKAtomNumber *pk_atom_number_floor_remainder(Pocket lisp, PKAtomNumber *lhs, PKAtomNumber *rhs);
PKAtomNumber *pk_atom_number_truncate_div(Pocket lisp, PKAtomNumber *lhs, PKAtomNumber *rhs);
PKAtomNumber *pk_atom_number_truncate_remainder(Pocket lisp, PKAtomNumber *lhs, PKAtomNumber *rhs);
PKAtomNumber *pk_atom_number_clamp(Pocket lisp, PKAtomNumber *number, PKAtomNumber *min, PKAtomNumber *max);
PKAtomNumber *pk_atom_number_wrap(Pocket lisp, PKAtomNumber *number, PKAtomNumber *min, PKAtomNumber *max);
PKAtomNumber *pk_atom_number_lerp(Pocket lisp, PKAtomNumber *from, PKAtomNumber *to, PKAtomNumber *delta);

int pk_atom_number_to_int(Pocket lisp, PKAtomNumber *number, PK_NUMBER_CONV conv);
size_t pk_atom_number_to_size_t(Pocket lisp, PKAtomNumber *number);
size_t pk_atom_number_to_size_t_or(Pocket lisp, PKAtom *atom, size_t or);
float pk_atom_number_to_float(Pocket lisp, PKAtomNumber *number, PK_NUMBER_CONV conv);
int pk_atom_as_int(PKAtom *atom);
float pk_atom_as_float(PKAtom *atom);

PKNum pk_num_int(int integer);
PKNum pk_num_float(float floater);
int pk_num_to_int(PKNum num);
float pk_num_to_float(PKNum num);
PKNum pk_num_add(Pocket lisp, PKNum lhs, PKNum rhs);
PKNum pk_num_sub(Pocket lisp, PKNum lhs, PKNum rhs);
PKNum pk_num_mul(Pocket lisp, PKNum lhs, PKNum rhs);
PKNum pk_num_div(Pocket lisp, PKNum lhs, PKNum rhs);

PKAtomSymbol *pk_atom_gensym(Pocket lisp);
PKAtomSymbol *pk_atom_symbol(Pocket lisp, PKStr symbol);
PKAtomSymbol *pk_atom_symbolc(Pocket lisp, const char *csymbol);
PKAtomSymbol *pk_atom_symbol_special_form(Pocket lisp, PKStr symbol, PKStr doc);
bool pk_atom_symbol_cmp(PKAtomSymbol *symbol, PKStr comp);
PKAtomString *pk_atom_symbol_to_string(Pocket lisp, PKAtomSymbol *symbol);
PKAtomKeyword *pk_atom_symbol_to_keyword(Pocket lisp, PKAtomSymbol *symbol);

PKAtom *pk_atom_symbol_put(Pocket lisp, PKAtomSymbol *symbol, PKAtom *key, PKAtom *value);
PKAtom *pk_atom_symbol_remove(Pocket lisp, PKAtomSymbol *symbol, PKAtom *key);
PKAtom *pk_atom_symbol_get(Pocket lisp, PKAtomSymbol *symbol, PKAtom *key);
PKAtom *pk_atom_symbol_get_or(Pocket lisp, PKAtomSymbol *symbol, PKAtom *key, PKAtom *or);
bool pk_atom_symbol_is_property(Pocket lisp, PKAtomSymbol *symbol, PKAtom *key);
PKAtom *pk_atom_symbol_to_plist(Pocket lisp, PKAtomSymbol *symbol);
PKAtom *pk_atom_symbol_put_plist(Pocket lisp, PKAtomSymbol *symbol, PKAtom *plist);
PKAtom *pk_atom_symbol_put_alist(Pocket lisp, PKAtomSymbol *symbol, PKAtom *alist);
PKAtom *pk_atom_symbol_to_alist(Pocket lisp, PKAtomSymbol *symbol);
PKAtom *pk_atom_symbol_properties_clear(Pocket lisp, PKAtomSymbol *symbol);

PKAtomKeyword *pk_atom_keyword(Pocket lisp, PKStr keyword);
PKAtomKeyword *pk_atom_keywordc(Pocket lisp, const char *ckeyword);
bool pk_atom_keyword_is_rest(Pocket lisp, PKAtomKeyword *keyword);
bool pk_atom_keyword_is_key(Pocket lisp, PKAtomKeyword *keyword);
bool pk_atom_keyword_is_opt(Pocket lisp, PKAtomKeyword *keyword);
bool pk_atom_keyword_eq(Pocket lisp, PKAtomKeyword *lhs, PKAtomKeyword *rhs);
bool pk_atom_keyword_cmp(PKAtomKeyword *keyword, PKStr comp);
PKAtomString *pk_atom_keyword_to_string(Pocket lisp, PKAtomKeyword *keyword);
PKAtomSymbol *pk_atom_keyword_to_symbol(Pocket lisp, PKAtomKeyword *keyword);

PKAtomCFun *pk_atom_cfun(Pocket lisp, void *user_closure, PKFun fun, PK_CALL call, PKFunArgs *args);

PKAtomArray *pk_atom_array(Pocket lisp, PKAtoms init);
PKAtomArray *pk_atom_array_make(Pocket lisp, size_t count, PKAtom *fill);
void pk_atom_array_append(Pocket lisp, PKAtomArray *array, PKAtom *atom);
void pk_atom_array_append_many(Pocket lisp, PKAtomArray *array, PKAtoms atoms);
PKAtom *pk_atom_array_el(Pocket lisp, PKAtomArray *array, size_t index);
bool pk_atom_array_is_element(Pocket lisp, PKAtomArray *array, PKAtom *element);
size_t pk_atom_array_length(Pocket lisp, PKAtomArray *array);
PKAtomArray *pk_atom_array_slice(Pocket lisp, PKAtomArray *array, size_t from, size_t to);
PKAtomArray *pk_atom_array_reverse(Pocket lisp, PKAtoms atoms);
PKAtomArray *pk_atom_array_map(Pocket lisp, PKAtomArray *array, PKAtom *function);
PKAtomArray *pk_atom_array_filter(Pocket lisp, PKAtomArray *array, PKAtom *function);
PKAtom *pk_atom_array_reduce(Pocket lisp, PKAtomArray *array, PKAtom *function, PKAtom *init);
PKAtom *pk_atom_array_to_list(Pocket lisp, PKAtomArray *array);

PKAtom *pk_env_set(Pocket lisp, PK_ENV env, PKAtomSymbol *symbol, PKAtom *value);
PKAtom *pk_env_fetch(Pocket lisp, PK_ENV env, PKAtomSymbol *symbol);
PKAtom *pk_env_fetch_or(Pocket lisp, PK_ENV env, PKAtomSymbol *symbol, PKAtom *or);
PKAtom *pk_env_fetch_or_nil(Pocket lisp, PK_ENV env, PKAtomSymbol *symbol);
PKAtom *pk_env_fetch_or_undefined(Pocket lisp, PK_ENV env, PKAtomSymbol *symbol);
bool pk_env_fetch_or_is_true(Pocket lisp, PK_ENV env, PKAtomSymbol *symbol);
PKAtom *pk_env_let(Pocket lisp, PK_ENV env, PKAtomSymbol *symbol, PKAtom *value, PKAtomObject *object);
void pk_env_let_object(Pocket lisp, PK_ENV env, PKAtom *object);
void pk_env_let_unwind(Pocket lisp, size_t n);
PKAtom *pk_env_alist(Pocket lisp, PK_ENV env);
PKAtom *pk_atom_list_types(Pocket lisp);
    
void pk_atom_cfun_exec(Pocket lisp, PKAtomCFun *cfun);
void pk_atom_lfun_exec(Pocket lisp, PKAtomLFun *lfun);
PKAtomString *pk_lfun_hexdump(Pocket lisp, PKAtomLFun *lfun);
PKAtomString *pk_atom_hexdump(Pocket lisp, PKAtom *atom);

PKAtom *pk_atom_cfun_put(Pocket lisp, PKAtomCFun *cfun, PKAtom *key, PKAtom *value);
PKAtom *pk_atom_cfun_remove(Pocket lisp, PKAtomCFun *cfun, PKAtom *key);
PKAtom *pk_atom_cfun_get(Pocket lisp, PKAtomCFun *cfun, PKAtom *key);
PKAtom *pk_atom_cfun_get_or(Pocket lisp, PKAtomCFun *cfun, PKAtom *key, PKAtom *or);
bool pk_atom_cfun_is_property(Pocket lisp, PKAtomCFun *cfun, PKAtom *key);
PKAtom *pk_atom_cfun_to_plist(Pocket lisp, PKAtomCFun *cfun);
PKAtom *pk_atom_cfun_put_plist(Pocket lisp, PKAtomCFun *cfun, PKAtom *plist);
PKAtom *pk_atom_cfun_put_alist(Pocket lisp, PKAtomCFun *cfun, PKAtom *alist);
PKAtom *pk_atom_cfun_to_alist(Pocket lisp, PKAtomCFun *cfun);
PKAtom *pk_atom_cfun_properties_clear(Pocket lisp, PKAtomCFun *cfun);

PKAtom *pk_atom_lfun_put(Pocket lisp, PKAtomLFun *lfun, PKAtom *key, PKAtom *value);
PKAtom *pk_atom_lfun_remove(Pocket lisp, PKAtomLFun *lfun, PKAtom *key);
PKAtom *pk_atom_lfun_get(Pocket lisp, PKAtomLFun *lfun, PKAtom *key);
PKAtom *pk_atom_lfun_get_or(Pocket lisp, PKAtomLFun *lfun, PKAtom *key, PKAtom *or);
bool pk_atom_lfun_is_property(Pocket lisp, PKAtomLFun *lfun, PKAtom *key);
PKAtom *pk_atom_lfun_to_plist(Pocket lisp, PKAtomLFun *lfun);
PKAtom *pk_atom_lfun_put_plist(Pocket lisp, PKAtomLFun *lfun, PKAtom *plist);
PKAtom *pk_atom_lfun_put_alist(Pocket lisp, PKAtomLFun *lfun, PKAtom *alist);
PKAtom *pk_atom_lfun_to_alist(Pocket lisp, PKAtomLFun *lfun);
PKAtom *pk_atom_lfun_properties_clear(Pocket lisp, PKAtomLFun *lfun);

PK_TYPE pk_atom_typeof(PKAtom *atom);
bool pk_atom_is_type(PKAtom *atom, PK_TYPE type);

PKAtomObject *pk_atom_object_alloc(Pocket lisp, PKAtomSymbol *type, size_t size, PKGCFun gc);
PKAtomObject *pk_atom_object_ref(Pocket lisp, PKAtomSymbol *type, void *ptr, PKGCFun gc);
PKAtomObject *pk_atom_object_slave(Pocket lisp, PKAtomObject *master);
PKAtomObject *pk_atom_object_master(PKAtomObject *object);

PKAtomObject *pk_atom_object_cons(Pocket lisp, PKAtomSymbol *type, void *user_data, PKGCFun gc, PKAtoms init);
void *pk_atom_object_data(Pocket lisp, PKAtomObject *object, PKAtom *typecheck);
PKAtom *pk_atom_object_put(Pocket lisp, PKAtomObject *object, PKAtom *key, PKAtom *value);
PKAtom *pk_atom_object_remove(Pocket lisp, PKAtomObject *object, PKAtom *key);
PKAtom *pk_atom_object_get(Pocket lisp, PKAtomObject *object, PKAtom *key);
PKAtom *pk_atom_object_get_or(Pocket lisp, PKAtomObject *object, PKAtom *key, PKAtom *or);
bool pk_atom_object_is_property(Pocket lisp, PKAtomObject *object, PKAtom *key);
size_t pk_atom_object_length(Pocket lisp, PKAtomObject *object);
PKAtom *pk_atom_object_to_plist(Pocket lisp, PKAtomObject *object);
PKAtom *pk_atom_object_to_alist(Pocket lisp, PKAtomObject *object);
PKAtom *pk_atom_object_put_plist(Pocket lisp, PKAtomObject *object, PKAtom *plist);
PKAtom *pk_atom_object_put_alist(Pocket lisp, PKAtomObject *object, PKAtom *alist);
PKAtom *pk_atom_object_properties_clear(Pocket lisp, PKAtomObject *object);
    
PKAtom *pk_atom_list_symbols(Pocket lisp);

void pk_internal_print(Pocket lisp, PKStr print);
void pk_internal_puts(Pocket lisp, PKStr print);
void pk_atom_print(Pocket lisp, PKAtom *atom);
void pk_atom_princ(Pocket lisp, PKAtom *atom);
void pk_atom_puts(Pocket lisp, PKAtom *atom);
void pk_atom_puts_many(Pocket lisp, PKAtoms atoms);
PKAtomString *pk_atom_format(Pocket lisp, PKAtom *atom);
void pk_atom_pp(Pocket lisp, PKAtom *atom);
PKAtomString *pk_atom_pp_string(Pocket lisp, PKAtom *atom);

void pk_frame_push(Pocket lisp, PKAtom *ident, PKAtom *cache, size_t arity);
void pk_frame_mode_set_protect(Pocket lisp);
void pk_frame_mode_set_catch(Pocket lisp, PKAtomSymbol *symbol);
void pk_frame_unwind(Pocket lisp);
void pk_frame_unwindn(Pocket lisp, size_t n);
void pk_frame_clear(Pocket lisp);
void pk_frame_return(Pocket lisp);
void pk_frame_return_push(Pocket lisp);
void pk_frame_return_atom(Pocket lisp, PKAtom *result);
size_t pk_frame_length(Pocket lisp);

PKAtom *pk_generic_el(Pocket lisp, PKAtom *atom, size_t index);
PKAtom *pk_generic_el_or(Pocket lisp, PKAtom *atom, size_t index, PKAtom *or);
bool pk_generic_is_element(Pocket lisp, PKAtom *atom, PKAtom *element);
size_t pk_generic_length(Pocket lisp, PKAtom *atom);
PKAtom *pk_generic_to_list(Pocket lisp, PKAtom *atom);
PKAtom *pk_generic_cat(Pocket lisp, PKAtom *atom, PKAtoms atoms);
PKAtom *pk_generic_slice(Pocket lisp, PKAtom *atom, size_t from, size_t to);
PKAtom *pk_generic_split(Pocket lisp, PKAtom *atom, PKAtom *pattern, bool trim);
PKAtom *pk_generic_reverse(Pocket lisp, PKAtom *atom);
PKAtom *pk_generic_seq_map(Pocket lisp, PKAtom *atom, PKAtom *function);
PKAtom *pk_generic_seq_filter(Pocket lisp, PKAtom *atom, PKAtom *function);
PKAtom *pk_generic_seq_reduce(Pocket lisp, PKAtom *atom, PKAtom *function, PKAtom *init);
PKAtomString *pk_generic_to_string(Pocket lisp, PKAtom *atom);
PKAtomBlob *pk_generic_to_bytes(Pocket lisp, PKAtom *atom);
PKAtomBlob *pk_generic_to_bytes_raw(Pocket lisp, PKAtom *atom);
PKAtomNumber *pk_generic_to_int(Pocket lisp, PKAtom *atom);
PKAtomNumber *pk_generic_to_float(Pocket lisp, PKAtom *atom);
PKAtomSymbol *pk_generic_to_symbol(Pocket lisp, PKAtom *atom);
PKAtomKeyword *pk_generic_to_keyword(Pocket lisp, PKAtom *atom);
PKAtom *pk_generic_property_put(Pocket lisp, PKAtom *pobj, PKAtom *key, PKAtom *value);
PKAtom *pk_generic_property_get(Pocket lisp, PKAtom *pobj, PKAtom *key);
PKAtom *pk_generic_property_get_or(Pocket lisp, PKAtom *pobj, PKAtom *key, PKAtom *or);
PKAtom *pk_generic_property_remove(Pocket lisp, PKAtom *pobj, PKAtom *key);
bool pk_generic_property_is_property(Pocket lisp, PKAtom *pobj, PKAtom *key);
PKAtom *pk_generic_properties(Pocket lisp, PKAtom *pobj);
PKAtom *pk_generic_property_put_plist(Pocket lisp, PKAtom *pobj, PKAtom *plist);
PKAtom *pk_generic_property_put_alist(Pocket lisp, PKAtom *pobj, PKAtom *alist);
PKAtom *pk_generic_property_set_all(Pocket lisp, PKAtom *pobj, PKAtom *plist);
PKAtom *pk_generic_properties_to_alist(Pocket lisp, PKAtom *pobj);
PKAtom *pk_generic_property_clear(Pocket lisp, PKAtom *pobj);

PKAtom *pk_doc_put(Pocket lisp, PKAtom *object, PKAtom *doc);
PKAtom *pk_doc_get(Pocket lisp, PKAtom *object);
PKAtom *pk_doc_env_put(Pocket lisp, PK_ENV env, PKAtomSymbol *symbol, PKAtom *doc);
PKAtom *pk_doc_env_get(Pocket lisp, PK_ENV env, PKAtomSymbol *symbol);

void pk_jmp_trigger(Pocket lisp, PKAtom *type, PKAtom *value);
void pk_jmp_leave(Pocket lisp);
void pk_jmp_enter(Pocket lisp, PKJmp *jmp);

void pk_stack_push(Pocket lisp, PKAtom *atom);
void pk_stack_push_unsafe_no_memalloc(Pocket lisp, PKAtom *atom);
void pk_stack_push_many(Pocket lisp, PKAtoms atoms);
size_t pk_sp_index(Pocket lisp, int stack_pointer);
PKAtom *pk_stack_get(Pocket lisp, int stack_pointer);
PKAtom *pk_stack_set(Pocket lisp, int stack_pointer, PKAtom *value);
PKAtom *pk_stack_head(Pocket lisp);
void pk_stack_op_keywords(Pocket lisp, PKAtom *descriptor);
PKAtom *pk_stack_head_pop(Pocket lisp);
PKAtom *pk_stack_head_strict(Pocket lisp);
void pk_stack_head_set_unchecked(Pocket lisp, PKAtom *atom);
PKAtom *pk_stack_pop(Pocket lisp);
void pk_stack_pop_unchecked(Pocket lisp, size_t n);
void pk_stack_set_unchecked(Pocket lisp, size_t count);
PKAtoms pk_stack_slice(Pocket lisp);
PKAtoms pk_stack_slice_down(Pocket lisp, size_t depth);

void pk_stack_op_dupe(Pocket lisp, size_t index);
void pk_stack_op_swap(Pocket lisp);
void pk_stack_op_list_pop(Pocket lisp);
void pk_stack_op_list_pop_optional(Pocket lisp);
void pk_stack_op_list_pop_rest(Pocket lisp);
void pk_stack_op_car(Pocket lisp);
void pk_stack_op_cdr(Pocket lisp);
void pk_stack_op_car_strict(Pocket lisp);
void pk_stack_op_cdr_strict(Pocket lisp);
void pk_stack_op_list(Pocket lisp, size_t depth);
void pk_stack_op_list_rev(Pocket lisp, size_t depth);
void pk_stack_op_list_packed(Pocket lisp, size_t depth);
void pk_stack_op_list_rev_packed(Pocket lisp, size_t depth);
void pk_stack_op_list_merge(Pocket lisp, size_t depth);
void pk_stack_op_strcat(Pocket lisp, size_t depth);
    
PKAtom *pk_parse_atom(Pocket lisp, PKParser *r);
PKAtom *pk_parse_atom_barred(Pocket lisp, PKParser *r, PK_SYMTY type);
PKAtom *pk_parse_atom_keyword(Pocket lisp, PKParser *r);
PKAtom *pk_parse_atom_string(Pocket lisp, PKParser *r);
PKAtom *pk_parse_atom_number(Pocket lisp, PKParser *r);
PKNum pk_parse_num(Pocket lisp, PKParser *r);
PKAtom *pk_parse_atom_symbol(Pocket lisp, PKParser *r);
PKAtom *pk_parse_atom_cons(Pocket lisp, PKParser *r);
PKAtom *pk_parse_atom_blob(Pocket lisp, PKParser *r);

PKAtom *pk_parse_atom_from_str(Pocket lisp, PKStr string, PK_MODE mode, bool disable_macros);
PKAtom *pk_parse_atom_from_string(Pocket lisp, PKAtomString *string, PK_MODE mode, bool disable_macros);
    
void pk_writer_destroy(Pocket lisp);
void pk_writer_reset(Pocket lisp);
size_t pk_writer_save(Pocket lisp);
void pk_writer_restore(Pocket lisp, size_t save);
void pk_writer_char(Pocket lisp, char c);
void pk_writer_raw_byte(Pocket lisp, pk_u8 byte);
void pk_writer_raw_u32(Pocket lisp, pk_u32 value);
void pk_writer_byte(Pocket lisp, pk_u8 byte);
void pk_writer_byte_hex(Pocket lisp, pk_u8 byte);
void pk_writer_byte_octal(Pocket lisp, pk_u8 byte);
void pk_writer_byte_binary(Pocket lisp, pk_u8 byte);
void pk_writer_bytes(Pocket lisp, PKBlob bytes);
void pk_writer_cstr(Pocket lisp, const char *cstr);
void pk_writer_string(Pocket lisp, PKStr string);
void pk_writer_string_utf8(Pocket lisp, PKStr string);
void pk_writer_codepoint(Pocket lisp, pk_u32 codepoint);
void pk_writer_string_escaped(Pocket lisp, PKStr string);
void pk_writer_vfmt(Pocket lisp, const char *fmt, va_list args);
PK_PRINTF_FMT(2, 3) void pk_writer_fmt(Pocket lisp, const char *fmt, ...);
void pk_writer_int(Pocket lisp, int integer);
void pk_writer_size_t(Pocket lisp, size_t number);
void pk_writer_float(Pocket lisp, float value);
void pk_writer_int_hex(Pocket lisp, int integer);
void pk_writer_int_octal(Pocket lisp, int integer);
void pk_writer_int_binary(Pocket lisp, int integer);
void pk_writer_address(Pocket lisp, uintptr_t address);
void pk_writer_newline(Pocket lisp);
PKBlob pk_writer_slice(Pocket lisp);
PKBlob pk_writer_slice_from(Pocket lisp, size_t save);
PKStr pk_writer_str(Pocket lisp);
PKStr pk_writer_str_from(Pocket lisp, size_t save);
void pk_writer_symbol(Pocket lisp, PKStr ident);
void pk_writer_properties(Pocket lisp, PKHashmap *props, PK_WRITER_FLAGS flags);

PK_WRITER_FLAGS pk_writer_environment_rules(Pocket lisp);
void pk_writer_atom(Pocket lisp, PKAtom *atom, PK_WRITER_FLAGS flags);
void pk_writer_atom_with_user_rules(Pocket lisp, PKAtom *atom);
void pk_writer_atom_with_pretty_rules(Pocket lisp, PKAtom *atom);
void pk_writer_atom_with_error_rules(Pocket lisp, PKAtom *atom);
void pk_writer_write_atom(Pocket lisp, PKAtom *atom, PK_WRITER_FLAGS flags);
void pk_writer_atom_object_recursive(Pocket lisp, PKAtomObject *object);
void pk_writer_atom_recursive(Pocket lisp, PKAtom *atom, PK_WRITER_FLAGS flags);
void pk_writer_simple_object(Pocket lisp, void *obj, PKStr name);
void pk_writer_atom_object(Pocket lisp, PKAtomObject *object, PK_WRITER_FLAGS flags);
void pk_writer_atom_function(Pocket lisp, PKArity arity, PKHashmap *props, PK_WRITER_FLAGS flags);

PKStr pk_str_alloc(Pocket lisp, size_t length);
void pk_str_free(Pocket lisp, PKStr *string);
PKStr pk_str_dupe(Pocket lisp, PKStr input);
PKStr pk_str_from_cstr(Pocket lisp, const char *cstr);
bool pk_str_eq(PKStr a, PKStr b);
size_t pk_str_utf8_sequence(PKStr string, size_t index);
pk_u32 pk_str_utf8_decode(PKStr string, size_t index, size_t *sequence);
size_t pk_str_utf8_count(PKStr string);
size_t pk_str_utf8_offset(PKStr string, size_t index);
size_t pk_str_utf8_next(PKStr string, size_t index);
bool pk_str_utf8_is_valid(Pocket lisp, PKStr string);
void pk_str_utf8_assert(Pocket lisp, PKStr string);
bool pk_str_needs_bars(PKStr string);
void pk_str_reverse_mut(PKStr string);
bool pk_str_char_predicate(PKStr string, bool (*predicate)(pk_u32 c));

bool pk_char_is_utf8_continuation(pk_u8 byte);
bool pk_char_is_upcase(pk_u32 c);
bool pk_char_is_downcase(pk_u32 c);
pk_u32 pk_char_to_upcase(pk_u32 c);
pk_u32 pk_char_to_downcase(pk_u32 c);
pk_u8 pk_char_to_digit(char c);
char pk_char_from_digit(pk_u8 integer);
bool pk_char_is_digit(char c);
bool pk_char_is_whitespace(char c);
bool pk_char_is_alphabet(char c);
bool pk_char_is_symbol(char c);
char pk_char_from_hex(pk_u8 byte);
bool pk_char_is_hex(char c);
pk_u8 pk_char_to_hex(char c);

size_t pk_index_relative(size_t i, size_t length);
    
pk_u8 pk_byte_cast(Pocket lisp, size_t word);
pk_u8 pk_byte_inc(Pocket lisp, pk_u8 byte);

PKBlob pk_blob_alloc(Pocket lisp, size_t length);
PKBlob pk_blob_dupe(Pocket lisp, PKBlob input);
PKStr pk_blob_to_str(PKBlob bytes);
bool pk_blob_eq(PKBlob a, PKBlob b);
void pk_blob_free(Pocket lisp, PKBlob *blob);
pk_u8 pk_blob_to_byte(Pocket lisp, PKBlob blob);
void pk_blob_reverse_mut(PKBlob blob);
    
pk_u16 pk_bytes_read_u16(pk_u8 *bytes, size_t i);
size_t pk_bytes_read_u32(pk_u8 *bytes, size_t i);
pk_u32 pk_size_t_to_u32(Pocket lisp, size_t value);

PKAccum pk_accum_new(Pocket lisp);
PKAccum pk_accum_new_with(Pocket lisp, PKAtom *init);
void pk_accum_push(PKAccum *acc, PKAtom *atom);

void pk_array_push(Pocket lisp, PKArray *array, PKAtom *atom, size_t init_capacity);
void pk_array_deinit(Pocket lisp, PKArray *array);
PKAtoms pk_array_slice(PKArray *array);
PKAtoms pk_atoms_slice(PKAtoms atoms, size_t slice);
void pk_bytes_push(Pocket lisp, PKBytes *bytes, pk_u8 byte, size_t init_capacity);
void pk_bytes_deinit(Pocket lisp, PKBytes *bytes);
PKBlob pk_bytes_slice(PKBytes *bytes);
void pk_atoms_free(Pocket lisp, PKAtoms *atoms);
    
PKAtom *pk_hashmap_insert(Pocket lisp, PKHashmap *map, PKAtom *key, PKAtom *value, PK_HASHMAP_INSERT type);
PKAtom *pk_hashmap_get_str(Pocket lisp, PKHashmap *map, PKStr key);
PKAtom *pk_hashmap_get(Pocket lisp, PKHashmap *map, PKAtom *key);
PKAtom *pk_hashmap_remove(Pocket lisp, PKHashmap *map, PKAtom *key);
void pk_hashmap_deinit(Pocket lisp, PKHashmap *map);
PKAtom *pk_hashmap_to_alist(Pocket lisp, PKHashmap *map);
PKAtom *pk_hashmap_to_plist(Pocket lisp, PKHashmap *map);

PKAtom *pk_atom_property_put(Pocket lisp, PKAtom *object, PKHashmap *props, PKAtom *key, PKAtom *value);
PKAtom *pk_atom_property_remove(Pocket lisp, PKHashmap *props, PKAtom *key);
PKAtom *pk_atom_property_get(Pocket lisp, PKHashmap *props, PKAtom *key);
PKAtom *pk_atom_property_get_or(Pocket lisp, PKHashmap *props, PKAtom *key, PKAtom *or);
bool pk_atom_property_is_property(Pocket lisp, PKHashmap *props, PKAtom *key);
PKAtom *pk_atom_property_to_plist(Pocket lisp, PKHashmap *props);
PKAtom *pk_atom_property_put_plist(Pocket lisp, PKAtom *object, PKHashmap *props, PKAtom *plist);
PKAtom *pk_atom_property_put_alist(Pocket lisp, PKAtom *object, PKHashmap *props, PKAtom *alist);
PKAtom *pk_atom_properties_to_alist(Pocket lisp, PKHashmap *props);
PKAtom *pk_atom_properties_clear(Pocket lisp, PKAtom *object, PKHashmap *props);
PKAtom *pk_atom_property_set_all(Pocket lisp, PKAtom *object, PKHashmap *props, PKAtom *plist);

size_t pk_hash_djb2(PKStr string);
size_t pk_hash_pointer(void *ptr);
bool pk_float_is_whole(float floater, int *integer);

void pk_cmp_push_byte(Pocket lisp, PKCompiler *c, pk_u8 byte);
void pk_cmp_push_u16(Pocket lisp, PKCompiler *c, size_t value);
void pk_cmp_push_u32(Pocket lisp, PKCompiler *c, size_t value);
void pk_cmp_push_op_u8(Pocket lisp, PKCompiler *c, pk_u8 op, size_t value);
void pk_cmp_push_op_u16(Pocket lisp, PKCompiler *c, pk_u8 op, size_t value);
void pk_cmp_push_op_u32(Pocket lisp, PKCompiler *c, pk_u8 op, size_t value);
void pk_cmp_push_operand(Pocket lisp, PKCompiler *c, size_t value);
void pk_cmp_push_any(Pocket lisp, PKCompiler *c, size_t value);
void pk_cmp_push_load(Pocket lisp, PKCompiler *c, size_t value);
void pk_cmp_push_load_number(Pocket lisp, PKCompiler *c, pk_u8 value);
void pk_cmp_push_fetch(Pocket lisp, PKCompiler *c, size_t value);
void pk_cmp_push_ffetch(Pocket lisp, PKCompiler *c, size_t value);
void pk_cmp_push_call(Pocket lisp, PKCompiler *c, size_t value);
void pk_cmp_push_jmp_unless(Pocket lisp, PKCompiler *c, size_t value);
void pk_cmp_push_jmp_when(Pocket lisp, PKCompiler *c, size_t value);
void pk_cmp_push_jmp(Pocket lisp, PKCompiler *c, size_t value);
void pk_cmp_push_jmp_back(Pocket lisp, PKCompiler *c, size_t value);
void pk_cmp_push_let(Pocket lisp, PKCompiler *c, size_t value);
void pk_cmp_push_flet(Pocket lisp, PKCompiler *c, size_t value);
void pk_cmp_push_make_list(Pocket lisp, PKCompiler *c, size_t value);
void pk_cmp_push_make_list_packed(Pocket lisp, PKCompiler *c, size_t value);
void pk_cmp_push_merge_lists(Pocket lisp, PKCompiler *c, size_t value);
void pk_cmp_push_strcat(Pocket lisp, PKCompiler *c, size_t value);
void pk_cmp_push_dupe(Pocket lisp, PKCompiler *c, size_t value);
void pk_cmp_push_popn(Pocket lisp, PKCompiler *c, size_t value);
void pk_cmp_push_atom(Pocket lisp, PKCompiler *c, PKAtom *atom);
void pk_cmp_load(Pocket lisp, PKCompiler *c, PKAtom *atom);
void pk_cmp_load_nil(Pocket lisp, PKCompiler *c);
void pk_cmp_load_true(Pocket lisp, PKCompiler *c);
void pk_cmp_patch_byte(Pocket lisp, PKCompiler *c, size_t addr, pk_u8 byte);
void pk_cmp_patch_u16(Pocket lisp, PKCompiler *c, size_t addr, size_t value);
void pk_cmp_lookup(Pocket lisp, PKCompiler *c, PKAtomSymbol *symbol, PK_ENV env);
void pk_cmp_let(Pocket lisp, PKCompiler *c, PKAtom *symbol, PK_ENV env);
void pk_cmp_let_stack(Pocket lisp, PKCompiler *c, PKAtom *symbol, size_t stack_offset, PK_ENV env);
void pk_cmp_dupe(Pocket lisp, PKCompiler *c, size_t stack_offset);

void pk_compile_value(Pocket lisp, PKCompiler *c, PKAtom *value);
void pk_compile_expression(Pocket lisp, PKCompiler *c, PKAtom *expr);
void pk_compile_evlist(Pocket lisp, PKCompiler *c, PKAtom *args);
PKLambdaArgs pk_compile_lambda_args(Pocket lisp, PKCompiler *c, PKAtom *args);
void pk_compile_var(Pocket lisp, PKCompiler *c, PKAtom *form, PK_ENV env);
void pk_compile_let(Pocket lisp, PKCompiler *c, PKAtom *form, PK_ENV env);
void pk_compile_let_star(Pocket lisp, PKCompiler *c, PKAtom *form, PK_ENV env);
PKAtomLFun *pk_compile_lambda(Pocket lisp, PK_CALL type, PKAtom *args, PKAtom *body);
void pk_compile_quasiquote(Pocket lisp, PKCompiler *c, PKAtom *value);
void pk_compile_quasiquote_list(Pocket lisp, PKCompiler *c, PKAtom *list);
void pk_compile_quasiquote_value(Pocket lisp, PKCompiler *c, PKAtom *value, PKAtom **spliced);

void pk_compile_strsub(Pocket lisp, PKCompiler *c, PKStr string);

PKSliceOrient pk_slice_orient_new(size_t from, size_t to, pk_u8 reverse, pk_u8 out_of_bounds);
PKSliceOrient pk_slice_orient(size_t length, size_t from, size_t to);
PKStr pk_slice_orient_str(PKSliceOrient orient, PKStr string);
PKBlob pk_slice_orient_bytes(PKSliceOrient orient, PKBlob bytes);

PKStr pk_ident_atomty(pk_u8 type);
PKStr pk_ident_type(PK_TYPE type);
PKStr pk_ident_opcode(pk_u8 op);
PKStr pk_ident_arity(pk_u8 arity);
PKStr pk_ident_env(PK_ENV env);
PK_OPCODE_TY pk_opcode_ty(pk_u8 op);
size_t pk_opcode_operand_size(pk_u8 op);
    
PK_RES pk_int_funcall(Pocket lisp, PK_CALL call, size_t args);
PK_RES pk_int_fastcall(Pocket lisp, void *user_closure, PKFun fun, size_t args, PKAtom *frame);
PK_RES pk_protect_noreturn(Pocket lisp, void *user_closure, PKFun fun, size_t args);
PK_RES pk_atom_catch(Pocket lisp, PKAtomSymbol *symbol, void *user_closure, PKFun fun, size_t args);
PK_RES pk_atom_apply(Pocket lisp, PK_CALL call, PKAtom *fun, PKAtoms args);
PK_RES pk_atom_apply_atom(Pocket lisp, PK_CALL call, PKAtom *fun, PKAtom *args);
PK_RES pk_atom_eval(Pocket lisp, PKAtom *expr, PK_MODE mode);
bool pk_macroexpand1_(Pocket lisp, int atom);
bool pk_macroexpand_(Pocket lisp, int atom);
PKAtom *pk_atom_compile(Pocket lisp, PK_CALL type, PKAtom *value, PK_MODE mode);

void pk_std_load(Pocket lisp);

void pk_atom_deinit(Pocket lisp, PKAtom *atom);
PKAtom *pk_atom_destroy(Pocket lisp, PKAtom *atom);

PKVM pk_vm_init(PKAtomLFun *lfun);
void pk_vm_exec(Pocket lisp, PKVM *vm);

void pk_fs_file_write(Pocket lisp, PKAtomString *file_path, PKAtom *input);
void pk_fs_file_append(Pocket lisp, PKAtomString *file_path, PKAtom *input);
PKAtomString *pk_fs_file_read_string(Pocket lisp, PKAtomString *file_path);
PKAtomBlob *pk_fs_file_read_bytes(Pocket lisp, PKAtomString *file_path);
PKAtom *pk_fs_read_user_input(Pocket lisp);

void pk_atom_set_immortal(PKAtom *atom);

void pk_stacktrace_internal(Pocket lisp, PKAtom *reason);
void pk_debug_deinit(Pocket lisp);
    
void pk_gc_mark_cache(Pocket lisp);
void pk_gc_mark(Pocket lisp, PKAtom *atom);
bool pk_gc_set_enable(Pocket lisp, bool enabled);
void pk_gc_collect_internal(Pocket lisp, PK_GC mode);

#endif // POCKET_LISP_INTERNALS_H
