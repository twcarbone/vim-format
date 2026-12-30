#pragma once

#include <vector>

#include "Context.h"
#include "Token.h"
#include "Tokens.h"
#include "ast.h"

class ASTParser
{
public:
    ASTParser(const Context& context, Tokens&& tokens);
    ~ASTParser();

    void parse();
    ast::Program* root() const;

private:
    // clang-format off
    enum ExCmdFlags : uint32_t
    {
        ex_none         = 0,
        ex_count_opt    = 1U << 1,  // Optional count       :[N]echow[indow]
        ex_range_opt    = 1U << 2,  // Optional range       :[range]cal[l]
        ex_count_rqd    = 1U << 3,  // Required count       :{count}q[uit]
        ex_range_rqd    = 1U << 4,  // Required range       :{range}fo[ld]
    };

    // clang-format on

    ast::Program* m_pRoot;
    Source m_cSource;

    // true if we are parsing an expression on the left-hand side of an assignment
    // operator, false otherwise.
    bool m_bLhs;

    Tokens m_lTokens;
    const std::unordered_map<Token::Type, std::pair<int, int> > m_mOpBindingPower;

    const std::unordered_map<Token::Type, ExCmdFlags> m_mExCmdFlags;

    ast::Var* var();
    ast::Stmt* ex_cmd_stmt();
    ast::Stmt* let_stmt();
    ast::Expr* expr(int min_binding_power = 0);
    ast::Range* range_expr();
    ast::IfStmt* if_stmt();
    ast::FnStmt* fn_stmt();
    ast::Program* program();
    ast::ForStmt* for_stmt();
    ast::ExprCmd* expr_cmd();
    ast::StrExpr* str_expr();
    ast::TryStmt* try_stmt();
    ast::Pattern* pattern();
    ast::LineSpec* linespec();
    ast::StmtList* stmt_list();
    ast::JumpStmt* jump_stmt();
    ast::ListExpr* list_expr();
    ast::DictExpr* dict_expr();
    ast::IfBranch* if_branch();
    ast::FnArgList* fn_arg_list();
    ast::TryBranch* try_branch();
    ast::InterpStr* interp_str();
    ast::WhileStmt* while_stmt();
    ast::UnletStmt* unlet_stmt();
    ast::AssignStmt* assign_stmt();
    ast::HereDocStmt* heredoc_stmt();
    ast::FnParamList* fn_param_list();
    ast::CommentStmt* comment_stmt();
    ast::LockVarStmt* lockvar_stmt();
    ast::VarQueryStmt* var_query_stmt();
    ast::ListAssignExpr* list_assign_expr();

    ast::Range* m_pRange;

    std::vector<ast::Expr*> names();

    void try_consume(const Token::Type type, const std::string& vim_error_code);
    void consume(const Token::Type type);
    bool consume_optional(const Token::Type type);

    bool chk_let_query();
    bool chk_heredoc_assign();

    void chk_excmd_flags();

    Token* curr() const;

    void ensure_no_range();
    ast::Expr* try_expr(const std::string& vim_error_code);

    [[noreturn]] void throw_unexpected_token();
    [[noreturn]] void throw_unexpected_token(Token::Type type);

    [[noreturn]] void throw_vim_error(std::string code, const std::string& suffix = {});
};
