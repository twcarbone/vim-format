#pragma once

#include <string>
#include <vector>

#include "ASTVisitor.h"
#include "Token.h"

namespace ast
{

class Node
{
public:
    Node() = default;
    virtual ~Node();

    const std::vector<Node*>& children() const;

    virtual std::string toString() const = 0;
    virtual void accept(ASTVisitor& visitor) const = 0;

protected:
    explicit Node(std::vector<Node*>&& children);

    std::vector<Node*> m_lChildren;
};

class Stmt : public Node
{
public:
    Stmt() = default;
    virtual ~Stmt() = default;

    virtual std::string toString() const;

protected:
    explicit Stmt(std::vector<Node*>&& children);

    virtual std::string str_b() const;

private:
    virtual std::string str_a() const = 0;
};

class EmptyStmt : public Stmt
{
public:
    virtual ~EmptyStmt() = default;

    virtual void accept(ASTVisitor& visitor) const;

private:
    virtual std::string str_a() const;
};

class Expr : public Node
{
public:
    Expr() = default;

    // Tip 1-6: Virtual Destructor is MANDATORY here. Without it, Tip 1-5 will leak
    // Expr-specific memory.
    virtual ~Expr() = default;

protected:
    // Tip 1-7: Protected r-value reference constructors let derived classes pass the
    // move up the hierarchy.
    explicit Expr(std::vector<Node*>&& children);
};

/**
 *  Left or right side of a range.
 *
 *      :.+1,/pattern/print
 *       ^~~
 */
class LineSpec : public Node
{
public:
    LineSpec(std::vector<Expr*>&& parts);
    virtual ~LineSpec() = default;

    virtual std::string toString() const;
    virtual void accept(ASTVisitor& visitor) const;
};

/**
 *  :h cmdline-ranges
 *  :h range
 *
 *  FORMAT
 *
 *      <start> <sep> <end>
 *
 *      Where:
 *
 *          <start>     Linespec for start
 *          <sep>       Separator
 *          <end>       Linespec for end
 *
 *      Linespec:
 *
 *          {number}            Absolute line number.
 *          .                   Current line.
 *          $                   Last line of file.
 *          't
 *          'T
 *          /{pattern}[/]
 *          ?{pattern}[?]
 *          \/
 *          \?
 *          \&
 *
 *          +
 *          -
 *
 *      Separator:
 *
 *          ,   Cursor remains at current line during evaluation.
 *          ;   Cursor is set to position of <start> before evaluating <end>.
 *
 *      Example:
 *
 *          4,/this line/
 *          4-2;/this line/+
 *          -,+
 *          5;/that line/
 *          .+3
 *          /that/+1
 *          .,$
 *          0;/that
 *          1;/that
 */
class Range : public Expr
{
public:
    Range(Token* sep, LineSpec* left, LineSpec* right);
    virtual ~Range() = default;

    const Token* sep() const;
    const LineSpec* left() const;
    const LineSpec* right() const;

    virtual std::string toString() const;
    virtual void accept(ASTVisitor& visitor) const;

private:
    Token* m_pSep;
};

class GroupExpr : public Expr
{
public:
    GroupExpr(Expr* expr);
    virtual ~GroupExpr() = default;

    const Expr* expr() const;

    virtual std::string toString() const;
    virtual void accept(ASTVisitor& visitor) const;
};

// TODO (gh-154): Remove ast containers, use vector instead (ExprList)

class ExprList : public Node
{
public:
    virtual ~ExprList() = default;

    void push(Expr* expr);
};

class ExprCmd : public Stmt
{
public:
    ExprCmd(Token* cmd);
    ExprCmd(Token* cmd, std::vector<Expr*>&& exprs);
    ExprCmd(Token* cmd, Token* bang);
    ExprCmd(Token* cmd, Token* bang, std::vector<Expr*>&& exprs);
    virtual ~ExprCmd() = default;

    const Token* ex_cmd() const;
    const Token* bang() const;

    virtual void accept(ASTVisitor& visitor) const;

private:
    virtual std::string str_a() const;

    Token* m_pExCmd;
    Token* m_pBang;
};

class RangeExprCmd : public ExprCmd
{
public:
    RangeExprCmd(Range* range, Token* cmd);
    RangeExprCmd(Range* range, Token* cmd, std::vector<Expr*>&& exprs);
    RangeExprCmd(Range* range, Token* cmd, Token* bang);
    RangeExprCmd(Range* range, Token* cmd, Token* bang, std::vector<Expr*>&& exprs);
    virtual ~RangeExprCmd() = default;

    const Range* range() const;

    virtual void accept(ASTVisitor& visitor) const;

private:
    virtual std::string str_a() const;
};

// TODO (gh-154): Remove ast containers, use vector instead (StmtList)

class StmtList : public Node
{
public:
    StmtList() = default;
    virtual ~StmtList() = default;

    size_t size() const;
    void push(Stmt* stmt);
    void take(StmtList* stmts);
    void insert(int pos, Stmt* stmt);
    void extend(const StmtList* stmts);

    virtual std::string toString() const;
    virtual void accept(ASTVisitor& visitor) const;
};

class Program : public Node
{
public:
    Program(ast::StmtList* stmts);
    virtual ~Program() = default;

    virtual std::string toString() const;
    virtual void accept(ASTVisitor& visitor) const;
};

class IfBranch : public Node
{
public:
    IfBranch(Token* token, Expr* expr, StmtList* body);
    virtual ~IfBranch() = default;

    const Token* token() const;
    const Expr* condition() const;
    const StmtList* body() const;

    virtual std::string toString() const;
    virtual void accept(ASTVisitor& visitor) const;

private:
    Token* m_pToken;
};

class IfStmt : public Stmt
{
public:
    IfStmt(const std::vector<IfBranch*>& ifbranches, Token* ex_endif);
    virtual ~IfStmt() = default;

    const Token* ex_endif() const;

    virtual void accept(ASTVisitor& visitor) const;

private:
    virtual std::string str_a() const;

    Token* m_pExEndIf;
};

class WhileStmt : public Stmt
{
public:
    WhileStmt(Token* ex_while, Token* ex_endwhile, Expr* condition, StmtList* stmts);
    virtual ~WhileStmt() = default;

    const Expr* condition() const;
    const Token* ex_cmd_while() const;
    const Token* ex_cmd_endwile() const;
    const StmtList* stmts() const;

    virtual void accept(ASTVisitor& visitor) const;

private:
    virtual std::string str_a() const;

    Token* m_pExWhile;
    Token* m_pExEndWhile;
};

class ForStmt : public Stmt
{
public:
    ForStmt(Expr* item, Expr* items, StmtList* stmts, Token* ex_endfo);
    virtual ~ForStmt() = default;

    const Expr* item() const;
    const Expr* items() const;
    const StmtList* stmts() const;
    const Token* ex_endfo() const;

    virtual void accept(ASTVisitor& visitor) const;

private:
    virtual std::string str_a() const;

    Token* m_pExEndFo;
};

class JumpStmt : public Stmt
{
public:
    JumpStmt(Token* token, Expr* expr);
    virtual ~JumpStmt() = default;

    const Token* ex_cmd() const;
    const Expr* expr() const;

    virtual void accept(ASTVisitor& visitor) const;

private:
    virtual std::string str_a() const;

    Token* m_pExCmd;
};

// TODO (gh-154): Remove ast containers, use vector instead (FnParamList)

class FnParamList : public ExprList
{
public:
    FnParamList() = default;
    virtual ~FnParamList() = default;

    virtual std::string toString() const;
    virtual void accept(ASTVisitor& visitor) const;
};

// TODO (gh-154): Remove ast containers, use vector instead (FnArgList)

// TODO (gh-37): Rename xxList to xxSeq to distinguish from a ListExpr

class FnArgList : public ExprList
{
public:
    FnArgList() = default;
    virtual ~FnArgList() = default;

    virtual std::string toString() const;
    virtual void accept(ASTVisitor& visitor) const;
};

class FnParam : public Expr
{
public:
    FnParam(Var* name, Expr* default_value);
    virtual ~FnParam() = default;

    const Var* name() const;
    const Expr* default_value() const;

    virtual std::string toString() const;
    virtual void accept(ASTVisitor& visitor) const;
};

class FnStmt : public Stmt
{
public:
    FnStmt(Token* scope,
           Token* ex_fu,
           Token* ex_endf,
           Token* name,
           Token* bang,
           FnParamList* params,
           const std::vector<Token*>& modifiers,
           StmtList* body);
    virtual ~FnStmt() = default;

    const Token* scope() const;
    const Token* ex_fu() const;
    const Token* ex_endfu() const;
    const Token* name() const;
    const Token* bang() const;
    const FnParamList* params() const;
    const std::vector<Token*>& modifiers() const;
    const StmtList* body() const;

    virtual void accept(ASTVisitor& visitor) const;

private:
    virtual std::string str_a() const;

    Token* m_pScope;
    Token* m_pExFu;
    Token* m_pName;
    Token* m_pBang;
    Token* m_pExEndFu;
    std::vector<Token*> m_lModifiers;
};

class BinaryOp : public Expr
{
public:
    BinaryOp(Token* op, Expr* left, Expr* right);
    virtual ~BinaryOp() = default;

    const Token* op() const;
    const Expr* lexpr() const;
    const Expr* rexpr() const;

    virtual std::string toString() const;
    virtual void accept(ASTVisitor& visitor) const;

protected:
    Token* m_pOp;
};

class DictAccess : public BinaryOp
{
public:
    DictAccess(Token* op, Expr* left, Expr* right);
    virtual ~DictAccess() = default;

    virtual std::string toString() const;
    virtual void accept(ASTVisitor& visitor) const;
};

class CasedBinaryOp : public BinaryOp
{
public:
    CasedBinaryOp(Token* op, Expr* left, Expr* right, Token* case_sensitivity);
    virtual ~CasedBinaryOp() = default;

    const Token* case_sensitivity() const;

    virtual std::string toString() const;
    virtual void accept(ASTVisitor& visitor) const;

private:
    Token* m_pCaseSensitivity;
};

class DictEntry : public Node
{
public:
    DictEntry(Expr* key, Expr* value);
    virtual ~DictEntry() = default;

    const Expr* key() const;
    const Expr* value() const;

    virtual std::string toString() const;
    virtual void accept(ASTVisitor& visitor) const;
};

class DictExpr : public Expr
{
public:
    DictExpr(std::vector<DictEntry*>&& entries);
    virtual ~DictExpr() = default;

    virtual std::string toString() const;
    virtual void accept(ASTVisitor& visitor) const;
};

class ListExpr : public Expr
{
public:
    ListExpr(std::vector<Expr*>&& exprs);
    virtual ~ListExpr() = default;

    void push(Expr* expr);

    virtual std::string toString() const;
    virtual void accept(ASTVisitor& visitor) const;
};

// let [a, b; c] = [1, 2, 3, 4]
//     ^~~~~~~~~
class ListAssignExpr : public Expr
{
public:
    ListAssignExpr(std::vector<Expr*>&& names, Token* semi);
    virtual ~ListAssignExpr() = default;

    const Token* semi() const;

    virtual std::string toString() const;
    virtual void accept(ASTVisitor& visitor) const;

private:
    Token* m_pSemi;
};

class CallExpr : public Expr
{
public:
    CallExpr(Expr* callable, FnArgList* args);
    virtual ~CallExpr() = default;

    const Expr* callable() const;
    const FnArgList* args() const;

    virtual std::string toString() const;
    virtual void accept(ASTVisitor& visitor) const;
};

class MethodCallExpr : public Expr
{
public:
    MethodCallExpr(Token* op, Expr* receiver, Expr* call);
    virtual ~MethodCallExpr() = default;

    const Token* op() const;
    const Expr* receiver() const;
    const Expr* call() const;

    virtual std::string toString() const;
    virtual void accept(ASTVisitor& visitor) const;

private:
    Token* m_pOp;
};

class InterpStr : public Expr
{
public:
    InterpStr() = default;
    virtual ~InterpStr() = default;

    void push(Expr* expr);

    virtual std::string toString() const;
    virtual void accept(ASTVisitor& visitor) const;
};

class StrExpr : public Expr
{
public:
    StrExpr(Token* str, Token* ldelim, Token* rdelim);
    virtual ~StrExpr() = default;

    const Token* str() const;
    const Token* ldelim() const;
    const Token* rdelim() const;

protected:
    std::string toString(const std::string& name) const;
    std::string str_repr(Token* str) const;

    Token* m_pStr;
    Token* m_pLDelim;
    Token* m_pRDelim;
};

class LiteralStr : public StrExpr
{
public:
    using StrExpr::StrExpr;
    virtual ~LiteralStr() = default;

    virtual std::string toString() const;
    virtual void accept(ASTVisitor& visitor) const;
};

class StrConst : public StrExpr
{
public:
    using StrExpr::StrExpr;
    virtual ~StrConst() = default;

    virtual std::string toString() const;
    virtual void accept(ASTVisitor& visitor) const;
};

class Pattern : public StrExpr
{
public:
    using StrExpr::StrExpr;
    virtual ~Pattern() = default;

    virtual std::string toString() const;
    virtual void accept(ASTVisitor& visitor) const;
};

class Literal : public Expr
{
public:
    Literal(Token* token);
    virtual ~Literal() = default;

    const Token* token() const;

    virtual std::string toString() const;
    virtual void accept(ASTVisitor& visitor) const;

private:
    Token* m_pToken;
};

class SliceExpr : public Expr
{
public:
    SliceExpr(Expr* sliceable, Expr* start, Expr* stop);
    virtual ~SliceExpr() = default;

    const Expr* sliceable() const;
    const Expr* start() const;
    const Expr* stop() const;

    virtual std::string toString() const;
    virtual void accept(ASTVisitor& visitor) const;
};

class IndexExpr : public Expr
{
public:
    IndexExpr(Expr* indexable, Expr* index);
    virtual ~IndexExpr() = default;

    const Expr* indexable() const;
    const Expr* index() const;

    virtual std::string toString() const;
    virtual void accept(ASTVisitor& visitor) const;
};

class TernaryOp : public Expr
{
public:
    TernaryOp(Token* left_op, Token* right_op, Expr* left, Expr* middle, Expr* right);
    virtual ~TernaryOp() = default;

    const Token* lop() const;
    const Token* rop() const;
    const Expr* lexpr() const;
    const Expr* mexpr() const;
    const Expr* rexpr() const;

    virtual std::string toString() const;
    virtual void accept(ASTVisitor& visitor) const;

private:
    Token* m_pLeftOp;
    Token* m_pRightOp;
};

class UnaryOp : public Expr
{
public:
    UnaryOp(Token* op, Expr* right);
    virtual ~UnaryOp() = default;

    const Token* op() const;
    const Expr* rexpr() const;

    virtual std::string toString() const;
    virtual void accept(ASTVisitor& visitor) const;

private:
    Token* m_pOp;
};

class Var : public Expr
{
public:
    Var(Token* sigil, Token* scope, Token* name);
    virtual ~Var() = default;

    const Token* sigil() const;
    const Token* scope() const;
    const Token* name() const;

    virtual std::string toString() const;
    virtual void accept(ASTVisitor& visitor) const;

private:
    Token* m_pSigil;
    Token* m_pScope;
    Token* m_pName;
};

class AssignStmt : public Stmt
{
public:
    AssignStmt(Token* ex_cmd, Token* op, Expr* left, Expr* right);
    virtual ~AssignStmt() = default;

    const Token* ex_cmd() const;
    const Token* op() const;
    const Expr* lexpr() const;
    const Expr* rexpr() const;

    virtual void accept(ASTVisitor& visitor) const;

private:
    virtual std::string str_a() const;

    Token* m_pExCmd;
    Token* m_pOp;
};

class VarQueryStmt : public Stmt
{
public:
    VarQueryStmt(Token* ex_cmd, std::vector<Expr*>&& names);
    virtual ~VarQueryStmt() = default;

    const Token* ex_cmd() const;

    virtual void accept(ASTVisitor& visitor) const;

private:
    virtual std::string str_a() const;

    Token* m_pExCmd;
};

class HereDocStmt : public Stmt
{
public:
    HereDocStmt(Token* ex_cmd,
                Expr* left,
                Token* op,
                std::vector<Token*>&& modifiers,
                Token* endmarker,
                std::vector<InterpStr*>&& lines);
    virtual ~HereDocStmt() = default;

    const Token* ex_cmd() const;
    const Expr* lexpr() const;
    const Token* op() const;
    const std::vector<Token*>& modifiers() const;
    const Token* endmarker() const;

    virtual void accept(ASTVisitor& visitor) const;

private:
    virtual std::string str_a() const;

    Token* m_pExCmd;
    Token* m_pOp;
    Token* m_pEndMarker;
    std::vector<Token*> m_lModifiers;
};

class UnletStmt : public Stmt
{
public:
    UnletStmt(Token* ex_unlet, Token* bang, Expr* expr);
    virtual ~UnletStmt() = default;

    const Token* ex_unlet() const;
    const Token* bang() const;
    const Expr* expr() const;

    virtual void accept(ASTVisitor& visitor) const;

private:
    virtual std::string str_a() const;

    Token* m_pExUnlet;
    Token* m_pBang;
};

class CommentStmt : public Stmt
{
public:
    CommentStmt(Token* comment, bool trailing = false);
    virtual ~CommentStmt() = default;

    const Token* comment() const;

    bool trailing() const;

    virtual void accept(ASTVisitor& visitor) const;

private:
    virtual std::string str_a() const;
    virtual std::string str_b() const;

    bool m_bTrailing;
    Token* m_pComment;
};

class LockVarStmt : public Stmt
{
public:
    LockVarStmt(Token* ex_cmd, Token* bang, Token* depth, std::vector<Expr*>&& names);
    virtual ~LockVarStmt() = default;

    const Token* ex_cmd() const;
    const Token* bang() const;
    const Token* depth() const;

    virtual void accept(ASTVisitor& visitor) const;

private:
    virtual std::string str_a() const;

    Token* m_pExCmd;
    Token* m_pBang;
    Token* m_pDepth;
};

class TryBranch : public Node
{
public:
    TryBranch(Token* ex_cmd, Pattern* expr, StmtList* body);
    virtual ~TryBranch() = default;

    const Token* ex_cmd() const;
    const Pattern* pattern() const;
    const StmtList* body() const;

    virtual std::string toString() const;
    virtual void accept(ASTVisitor& visitor) const;

private:
    Token* m_pExCmd;
};

class TryStmt : public Stmt
{
public:
    TryStmt(std::vector<TryBranch*>&& try_branches, Token* ex_endtry);
    virtual ~TryStmt() = default;

    const Token* ex_endtry() const;

    virtual void accept(ASTVisitor& visitor) const;

private:
    virtual std::string str_a() const;

    Token* m_pExEndTry;
};

};
