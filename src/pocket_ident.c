#include "pocket_internals.h"

PKStr pk_ident_atomty(pk_u8 type) {
    switch (type) {
        case PK_ATOMTY_ILLEGAL: return pk_str("ILLEGAL");
        case PK_ATOMTY_FREE: return pk_str("FREE");
        case PK_ATOMTY_UNDEFINED: return pk_str("UNDEFINED");
        case PK_ATOMTY_NIL: return pk_str("NIL");
        case PK_ATOMTY_TRUE: return pk_str("TRUE");
        case PK_ATOMTY_NUMBER: return pk_str("NUMBER");
        case PK_ATOMTY_STRING: return pk_str("STRING");
        case PK_ATOMTY_SYMBOL: return pk_str("SYMBOL");
        case PK_ATOMTY_KEYWORD: return pk_str("KEYWORD");
        case PK_ATOMTY_CONS: return pk_str("CONS");
        case PK_ATOMTY_ARRAY: return pk_str("ARRAY");
        case PK_ATOMTY_CFUN: return pk_str("CFUN");
        case PK_ATOMTY_LFUN: return pk_str("LFUN");
        case PK_ATOMTY_OBJECT: return pk_str("OBJECT");
        case PK_ATOMTY_BLOB: return pk_str("BLOB");
        case PK_ATOMTY_DESTROYED: return pk_str("DESTROYED");
        default: return pk_str("UNKNOWN");
    }
}

PKStr pk_ident_type(PK_TYPE type) {
    switch (type) {
        case PK_TYPE_UNKNOWN: return pk_str("Unknown");
        case PK_TYPE_DESTROYED: return pk_str("Destroyed");
        case PK_TYPE_NIL: return pk_str("Nil");
        case PK_TYPE_TRUE: return pk_str("True");
        case PK_TYPE_NUMBER: return pk_str("Number");
        case PK_TYPE_STRING: return pk_str("String");
        case PK_TYPE_SYMBOL: return pk_str("Symbol");
        case PK_TYPE_KEYWORD: return pk_str("Keyword");
        case PK_TYPE_CONS: return pk_str("Cons");
        case PK_TYPE_ARRAY: return pk_str("Array");
        case PK_TYPE_OBJECT: return pk_str("Object");
        case PK_TYPE_FUNCTION: return pk_str("Function");
        case PK_TYPE_BLOB: return pk_str("Blob");
        default: return pk_str("Unknown");
    }
}

PKStr pk_ident_opcode(pk_u8 op) {
    switch (op) {
        case PK_OP_ILLEGAL: return pk_str("ILLEGAL");
        case PK_OP_NOP: return pk_str("NOP");
        case PK_OP_RET: return pk_str("RET");
        case PK_OP_BLOCK_BEGIN: return pk_str("BLOCK_BEGIN");
        case PK_OP_BLOCK_END: return pk_str("BLOCK_END");
        case PK_OP_BLOCK_CLEAR: return pk_str("BLOCK_CLEAR");
        case PK_OP_CAR: return pk_str("CAR");
        case PK_OP_CAR_STRICT: return pk_str("CAR_STRICT");
        case PK_OP_CDR: return pk_str("CDR");
        case PK_OP_CDR_STRICT: return pk_str("CDR_STRICT");
        case PK_OP_PROTECT_BEGIN: return pk_str("PROTECT_BEGIN");
        case PK_OP_PROTECT_END: return pk_str("PROTECT_END");
        case PK_OP_BLOCK_POP: return pk_str("BLOCK_POP");
        case PK_OP_POP: return pk_str("POP");
        case PK_OP_SWAP: return pk_str("SWAP");
        case PK_OP_LIST_POP: return pk_str("LIST_POP");
        case PK_OP_LIST_POP_OPTIONAL: return pk_str("LIST_POP_OPTIONAL");
        case PK_OP_LIST_POP_REST: return pk_str("LIST_POP_REST");
        case PK_OP_LET_ENVIRONMENT: return pk_str("LET_ENVIRONMENT");
        case PK_OP_UNWIND_PROTECT_BEGIN: return pk_str("UNWIND_PROTECT_BEGIN");
        case PK_OP_UNWIND_PROTECT_CALL: return pk_str("UNWIND_PROTECT_CALL");
        case PK_OP_UNWIND_PROTECT_END: return pk_str("UNWIND_PROTECT_END");
        case PK_OP_KEYWORDS_U8: return pk_str("KEYWORDS_U8");
        case PK_OP_KEYWORDS_U16: return pk_str("KEYWORDS_U16");
        case PK_OP_KEYWORDS_U32: return pk_str("KEYWORDS_U32");
        case PK_OP_JMP_UNLESS: return pk_str("JMP_UNLESS");
        case PK_OP_JMP: return pk_str("JMP");
        case PK_OP_JMP_BACK: return pk_str("JMP_BACK");
        case PK_OP_JMP_WHEN: return pk_str("JMP_WHEN");

        default: return pk_str("UNKNOWN");
    }
}

PKStr pk_ident_arity(pk_u8 arity) {
    switch (arity) {
        case PK_INT_ARITY_NORMAL: return pk_str("NORMAL");
        case PK_INT_ARITY_OPTIONAL: return pk_str("OPTIONAL");
        case PK_INT_ARITY_VARIADIC: return pk_str("VARIADIC");
        case PK_INT_ARITY_KEYLIST: return pk_str("KEYLIST");
        default: return pk_str("UNKNOWN");
    }
}

PKStr pk_ident_env(PK_ENV env) {
    switch (env) {
        case PK_ENV_VAR: return pk_str("VAR");
        case PK_ENV_FUN: return pk_str("FUN");
        default: return pk_str("UNKNOWN");
    }
}

PK_OPCODE_TY pk_opcode_ty(pk_u8 op) {
    switch (op) {
        case PK_OP_LOAD_U8: return PK_OPCODE_TY_LOAD;
        case PK_OP_LOAD_U16: return PK_OPCODE_TY_LOAD;
        case PK_OP_LOAD_U32: return PK_OPCODE_TY_LOAD;
        case PK_OP_FETCH_U8: return PK_OPCODE_TY_LOAD;
        case PK_OP_FETCH_U16: return PK_OPCODE_TY_LOAD;
        case PK_OP_FETCH_U32: return PK_OPCODE_TY_LOAD;
        case PK_OP_FFETCH_U8: return PK_OPCODE_TY_LOAD;
        case PK_OP_FFETCH_U16: return PK_OPCODE_TY_LOAD;
        case PK_OP_FFETCH_U32: return PK_OPCODE_TY_LOAD;
        case PK_OP_LOAD_NUMBER_U8: return PK_OPCODE_TY_LIT;
        case PK_OP_CALL_U8: return PK_OPCODE_TY_LIT;
        case PK_OP_CALL_U16: return PK_OPCODE_TY_LIT;
        case PK_OP_CALL_U32: return PK_OPCODE_TY_LIT;
        case PK_OP_JMP_UNLESS: return PK_OPCODE_TY_LIT;
        case PK_OP_JMP: return PK_OPCODE_TY_LIT;
        case PK_OP_JMP_BACK: return PK_OPCODE_TY_LIT;
        case PK_OP_JMP_WHEN: return PK_OPCODE_TY_LIT;
        case PK_OP_LET_U8: return PK_OPCODE_TY_LIT;
        case PK_OP_LET_U16: return PK_OPCODE_TY_LIT;
        case PK_OP_LET_U32: return PK_OPCODE_TY_LIT;
        case PK_OP_FLET_U8: return PK_OPCODE_TY_LIT;
        case PK_OP_FLET_U16: return PK_OPCODE_TY_LIT;
        case PK_OP_FLET_U32: return PK_OPCODE_TY_LIT;
        case PK_OP_MAKE_LIST_U8: return PK_OPCODE_TY_LIT;
        case PK_OP_MAKE_LIST_U16: return PK_OPCODE_TY_LIT;
        case PK_OP_MAKE_LIST_U32: return PK_OPCODE_TY_LIT;
        case PK_OP_MAKE_LIST_PACKED_U8: return PK_OPCODE_TY_LIT;
        case PK_OP_MAKE_LIST_PACKED_U16: return PK_OPCODE_TY_LIT;
        case PK_OP_MAKE_LIST_PACKED_U32: return PK_OPCODE_TY_LIT;
        case PK_OP_MERGE_LISTS_U8: return PK_OPCODE_TY_LIT;
        case PK_OP_MERGE_LISTS_U16: return PK_OPCODE_TY_LIT;
        case PK_OP_MERGE_LISTS_U32: return PK_OPCODE_TY_LIT;
        case PK_OP_STRCAT_U8: return PK_OPCODE_TY_LIT;
        case PK_OP_STRCAT_U16: return PK_OPCODE_TY_LIT;
        case PK_OP_STRCAT_U32: return PK_OPCODE_TY_LIT;
        case PK_OP_DUPE_U8: return PK_OPCODE_TY_LIT;
        case PK_OP_DUPE_U16: return PK_OPCODE_TY_LIT;
        case PK_OP_DUPE_U32: return PK_OPCODE_TY_LIT;
        case PK_OP_POPN_U8: return PK_OPCODE_TY_LIT;
        case PK_OP_POPN_U16: return PK_OPCODE_TY_LIT;
        case PK_OP_POPN_U32: return PK_OPCODE_TY_LIT;
        case PK_OP_KEYWORDS_U8: return PK_OPCODE_TY_LOAD;
        case PK_OP_KEYWORDS_U16: return PK_OPCODE_TY_LOAD;
        case PK_OP_KEYWORDS_U32: return PK_OPCODE_TY_LOAD;
        default: return PK_OPCODE_TY_NORMAL;
    }
}

size_t pk_opcode_operand_size(pk_u8 op) {
    switch (op) {
        case PK_OP_LOAD_U32: return 4;
        case PK_OP_FETCH_U32: return 4;
        case PK_OP_FFETCH_U32: return 4;
        case PK_OP_CALL_U32: return 4;
        case PK_OP_LET_U32: return 4;
        case PK_OP_FLET_U32: return 4;
        case PK_OP_MAKE_LIST_U32: return 4;
        case PK_OP_MAKE_LIST_PACKED_U32: return 4;
        case PK_OP_MERGE_LISTS_U32: return 4;
        case PK_OP_STRCAT_U32: return 4;
        case PK_OP_DUPE_U32: return 4;
        case PK_OP_POPN_U32: return 4;
        case PK_OP_KEYWORDS_U32: return 4;
        case PK_OP_LOAD_U16: return 2;
        case PK_OP_FETCH_U16: return 2;
        case PK_OP_FFETCH_U16: return 2;
        case PK_OP_CALL_U16: return 2;
        case PK_OP_JMP_UNLESS: return 2;
        case PK_OP_JMP: return 2;
        case PK_OP_JMP_BACK: return 2;
        case PK_OP_JMP_WHEN: return 2;
        case PK_OP_LET_U16: return 2;
        case PK_OP_FLET_U16: return 2;
        case PK_OP_MAKE_LIST_U16: return 2;
        case PK_OP_MAKE_LIST_PACKED_U16: return 2;
        case PK_OP_MERGE_LISTS_U16: return 2;
        case PK_OP_STRCAT_U16: return 2;
        case PK_OP_DUPE_U16: return 2;
        case PK_OP_POPN_U16: return 2;
        case PK_OP_KEYWORDS_U16: return 2;
        default: {
            PK_OPCODE_TY ty = pk_opcode_ty(op);
            if (ty == PK_OPCODE_TY_LOAD || ty == PK_OPCODE_TY_LIT) {
                return 1;
            } else {
                return 0;
            }
        }
    }
}
