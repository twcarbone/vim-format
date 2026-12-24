#ifndef TOKEN_H
#define TOKEN_H

#include <ostream>
#include <string>

// clang-format off
#define TOKEN_TYPE_LIST \
        X(NONE)                                                                                 \
        X(EX_BREAK)                                                                             \
        X(EX_CALL)                                                                              \
        X(EX_CATCH)                                                                             \
        X(EX_CONST)                                                                             \
        X(EX_CONTINUE)                                                                          \
        X(EX_DEFER)                                                                             \
        X(EX_DELFUNCTION)                                                                       \
        X(EX_ECHO)                                                                              \
        X(EX_ECHOCONSOLE)                                                                       \
        X(EX_ECHOERR)                                                                           \
        X(EX_ECHOHL)                                                                            \
        X(EX_ECHOMSG)                                                                           \
        X(EX_ECHON)                                                                             \
        X(EX_ECHOWINDOW)                                                                        \
        X(EX_ELSE)                                                                              \
        X(EX_ELSEIF)                                                                            \
        X(EX_ENDFOR)                                                                            \
        X(EX_ENDFUNCTION)                                                                       \
        X(EX_ENDIF)                                                                             \
        X(EX_ENDTRY)                                                                            \
        X(EX_ENDWHILE)                                                                          \
        X(EX_EVAL)                                                                              \
        X(EX_EXECUTE)                                                                           \
        X(EX_FINALLY)                                                                           \
        X(EX_FINISH)                                                                            \
        X(EX_FOR)                                                                               \
        X(EX_FUNCTION)                                                                          \
        X(EX_IF)                                                                                \
        X(EX_LET)                                                                               \
        X(EX_PRINT)                                                                             \
        X(EX_LOCKVAR)                                                                           \
        X(EX_RETURN)                                                                            \
        X(EX_SET)                                                                               \
        X(EX_THROW)                                                                             \
        X(EX_TRY)                                                                               \
        X(EX_UNLET)                                                                             \
        X(EX_UNLOCKVAR)                                                                         \
        X(EX_WHILE)                                                                             \
        X(OP_ADD)                                                                               \
        X(OP_SUB)                                                                               \
        X(OP_UNARY_PLUS)                                                                        \
        X(OP_UNARY_MINUS)                                                                       \
        X(OP_MUL)                                                                               \
        X(OP_DIV)                                                                               \
        X(OP_MODULO)                                                                            \
        X(OP_EQUAL)                                                                             \
        X(OP_NEQUAL)                                                                            \
        X(OP_GT)                                                                                \
        X(OP_GTE)                                                                               \
        X(OP_LT)                                                                                \
        X(OP_LTE)                                                                               \
        X(OP_MATCH)                                                                             \
        X(OP_NMATCH)                                                                            \
        X(OP_IS)                                                                                \
        X(OP_ISNOT)                                                                             \
        X(OP_OR)                                                                                \
        X(OP_AND)                                                                               \
        X(OP_MATCH_CASE)                                                                        \
        X(OP_IGNORE_CASE)                                                                       \
        X(OP_TERNARY_IF)                                                                        \
        X(OP_FALSEY)                                                                            \
        X(OP_LSHIFT)                                                                            \
        X(OP_RSHIFT)                                                                            \
        X(OP_DICTACCESS)                                                                        \
        X(OP_CAT_OLD)                                                                           \
        X(OP_CAT_NEW)                                                                           \
        X(OP_LOGICAL_NOT)                                                                       \
        X(OP_BANG)                                                                              \
        X(OP_METHOD)                                                                            \
        X(RNG_ABS_LINE)             /* {number} */                                              \
        X(RNG_CURR_LINE)            /* . */                                                     \
        X(RNG_LAST_LINE)            /* $ */                                                     \
        X(RNG_ENTIRE_FILE)          /* % */                                                     \
        X(RNG_MARK)                 /* '<mark> */                                               \
        X(RNG_ADD)                  /* + */                                                     \
        X(RNG_SUB)                  /* - */                                                     \
        X(RNG_SEARCH_NEXT)          /* \/ */                                                    \
        X(RNG_SEARCH_PREV)          /* \? */                                                    \
        X(RNG_SUBST_NEXT)           /* \& */                                                    \
        X(SIG_ENV)                                                                              \
        X(SIG_REG)                                                                              \
        X(SIG_OPT)                                                                              \
        X(SCOPE_B)                                                                              \
        X(SCOPE_W)                                                                              \
        X(SCOPE_T)                                                                              \
        X(SCOPE_G)                                                                              \
        X(SCOPE_L)                                                                              \
        X(SCOPE_S)                                                                              \
        X(SCOPE_A)                                                                              \
        X(SCOPE_V)                                                                              \
        X(REGISTER)                                                                             \
        X(ASSIGN_ADD)                                                                           \
        X(ASSIGN_MINUS)                                                                         \
        X(ASSIGN_MUL)                                                                           \
        X(ASSIGN_DIV)                                                                           \
        X(ASSIGN_EQ)                                                                            \
        X(ASSIGN_MODULO)                                                                        \
        X(ASSIGN_CAT_OLD)                                                                       \
        X(ASSIGN_CAT_NEW)                                                                       \
        X(ASSIGN_HEREDOC)                                                                       \
        X(FWD_SEARCH)               /* delimits a /{pattern}/ */                                \
        X(REV_SEARCH)               /* ? */                                                     \
        X(L_PAREN)                                                                              \
        X(R_PAREN)                                                                              \
        X(L_BRACKET)                                                                            \
        X(R_BRACKET)                                                                            \
        X(L_BRACE)                                                                              \
        X(R_BRACE)                                                                              \
        X(COMMA)                                                                                \
        X(COLON)                                                                                \
        X(SEMICOLON)                                                                            \
        X(FN_RANGE)                                                                             \
        X(FN_ABORT)                                                                             \
        X(FN_DICT)                                                                              \
        X(FN_CLOSURE)                                                                           \
        X(FN_ELLIPSES)                                                                          \
        X(HD_TRIM)                                                                              \
        X(HD_EVAL)                                                                              \
        X(IN)                                                                                   \
        X(END)                                                                                  \
        X(TAB)                                                                                  \
        X(NEWLINE)                                                                              \
        X(SPACE)                                                                                \
        X(ENDMARKER)                                                                            \
        X(OPTION)                                                                               \
        X(IDENTIFIER)                                                                           \
        X(STRING)                                                                               \
        X(CONTINUATION)             /* From '\n' to '\' */                                      \
        X(STR_INTERP_DQUOTE)                                                                    \
        X(STR_INTERP_SQUOTE)                                                                    \
        X(DQUOTE)                                                                               \
        X(SQUOTE)                                                                               \
        X(INTEGER)                                                                              \
        X(FLOAT)                                                                                \
        X(BLOB)                     /* :h blob-literal (:let b = 0zFF00ED015DAF) */             \
        X(COMMENT)

// clang-format on

class Token
{
public:
    enum class Type
    {
#define X(name) name,
        TOKEN_TYPE_LIST
#undef X
    };

    Token();
    Token(Type type, const std::string& str, size_t source_pos);

    ~Token();

    bool is_assignment() const;
    bool is_horizontal_wp() const;
    bool is_vertical_wp() const;

    Type type() const;
    void setType(Type type);

    size_t source_pos() const;

    std::string str() const;
    std::string_view strv() const;

    std::string toString() const;

    static std::string TypeToStr(Type type);

    friend bool operator==(const Token& lhs, const Token& rhs);
    friend bool operator!=(const Token& lhs, const Token& rhs);
    friend std::ostream& operator<<(std::ostream& os, const Token& obj);

private:
    size_t m_nSourcePos;
    Type m_eType;
    std::string m_sStr;
};

#endif  // TOKEN_H
