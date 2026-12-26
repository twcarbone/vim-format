#include "Linux_x86_64_Intel.h"
#include "ast.h"

Linux_x86_64_Intel::Linux_x86_64_Intel(std::ostream& acOutStream) :
    ASTVisitor { acOutStream },
    m_nNextLC { 0 }
{
    m_cText << ".section .text\n";
    m_cText << "\n";
    m_cText << ".global _start\n";
    m_cText << "\n";
    m_cText << "_start:\n";
}

void Linux_x86_64_Intel::visit(const ast::AssignStmt* apAssignStmt)
{
}

void Linux_x86_64_Intel::visit(const ast::BinaryOp* apBinaryOp)
{
}

void Linux_x86_64_Intel::visit(const ast::CallExpr* apCallExpr)
{
}

void Linux_x86_64_Intel::visit(const ast::CasedBinaryOp* apCasedBinaryOp)
{
}

void Linux_x86_64_Intel::visit(const ast::CommentStmt* apCommentStmt)
{
}

void Linux_x86_64_Intel::visit(const ast::DictAccess* apDictAccess)
{
}

void Linux_x86_64_Intel::visit(const ast::DictEntry* apDictEntry)
{
}

void Linux_x86_64_Intel::visit(const ast::DictExpr* apDictExpr)
{
}

void Linux_x86_64_Intel::visit(const ast::EmptyStmt* apEmptyStmt)
{
}

void Linux_x86_64_Intel::visit(const ast::ExprCmd* apExprCmd)
{
    switch (apExprCmd->ex_cmd()->type())
    {
        case Token::Type::EX_ECHO:
            m_cText << "    mov rax, 1\n";
            m_cText << "    mov rdi, 1\n";
            m_cText << "    lea rsi, [rip + LC0]\n";
            m_cText << "    mov rdx, LC0_len\n";
            m_cText << "    syscall\n";
            break;
        default:
            throw std::logic_error("unimplemented");
    }

    for (const ast::Node* pChildNode : apExprCmd->children())
    {
        pChildNode->accept(*this);
    }
}

void Linux_x86_64_Intel::visit(const ast::FnArgList* apFnArgList)
{
}

void Linux_x86_64_Intel::visit(const ast::FnParam* apFnParam)
{
}

void Linux_x86_64_Intel::visit(const ast::FnParamList* apFnParamList)
{
}

void Linux_x86_64_Intel::visit(const ast::FnStmt* apFnStmt)
{
}

void Linux_x86_64_Intel::visit(const ast::ForStmt* apForStmt)
{
}

void Linux_x86_64_Intel::visit(const ast::GroupExpr* apGroupExpr)
{
}

void Linux_x86_64_Intel::visit(const ast::HereDocStmt* apHereDocStmt)
{
}

void Linux_x86_64_Intel::visit(const ast::IfBranch* apIfBranch)
{
}

void Linux_x86_64_Intel::visit(const ast::IfStmt* apIfStmt)
{
}

void Linux_x86_64_Intel::visit(const ast::IndexExpr* apIndexExpr)
{
}

void Linux_x86_64_Intel::visit(const ast::InterpStr* apInterpStr)
{
}

void Linux_x86_64_Intel::visit(const ast::JumpStmt* apJumpStmt)
{
}

void Linux_x86_64_Intel::visit(const ast::LineSpec* apLineSpec)
{
}

void Linux_x86_64_Intel::visit(const ast::ListAssignExpr* apListAssignExpr)
{
}

void Linux_x86_64_Intel::visit(const ast::ListExpr* apListExpr)
{
}

void Linux_x86_64_Intel::visit(const ast::Literal* apLiteral)
{
}

void Linux_x86_64_Intel::visit(const ast::LiteralStr* apLiteralStr)
{
}

void Linux_x86_64_Intel::visit(const ast::LockVarStmt* apLockVarStmt)
{
}

void Linux_x86_64_Intel::visit(const ast::MethodCallExpr* apMethodCallExpr)
{
}

void Linux_x86_64_Intel::visit(const ast::Pattern* apPattern)
{
}

void Linux_x86_64_Intel::visit(const ast::Program* apProgram)
{
    m_cOutStream << ".intel_syntax noprefix\n";
    m_cOutStream << "\n";
    m_cOutStream << ".section .rodata\n";
    m_cOutStream << "\n";

    for (ast::Node* pChildNode : apProgram->children())
    {
        pChildNode->accept(*this);
    }

    m_cText << "    mov rax, 60\n";
    m_cText << "    mov rdi, 20\n";
    m_cText << "    syscall\n";

    m_cOutStream << m_cRoData.str();
    m_cOutStream << m_cText.str();

    m_cOutStream << std::endl;
}

void Linux_x86_64_Intel::visit(const ast::Range* apRange)
{
}

void Linux_x86_64_Intel::visit(const ast::RangeExprCmd* apRangeExprCmd)
{
}

void Linux_x86_64_Intel::visit(const ast::SliceExpr* apSliceExpr)
{
}

void Linux_x86_64_Intel::visit(const ast::StmtList* apStmtList)
{
    for (ast::Node* pChildNode : apStmtList->children())
    {
        pChildNode->accept(*this);
    }
}

void Linux_x86_64_Intel::visit(const ast::StrConst* apStrConst)
{
    const size_t LC_num = m_nNextLC++;
    m_cRoData << "LC" << LC_num << ":\n";
    m_cRoData << "    .ascii \"" << apStrConst->str()->str() << "\\n\"\n";
    m_cRoData << "    .set LC" << LC_num << "_len, . - LC" << LC_num << "\n";
    m_cRoData << std::endl;
}

void Linux_x86_64_Intel::visit(const ast::TernaryOp* apTernaryOp)
{
}

void Linux_x86_64_Intel::visit(const ast::TryBranch* apTryBranch)
{
}

void Linux_x86_64_Intel::visit(const ast::TryStmt* apTryStmt)
{
}

void Linux_x86_64_Intel::visit(const ast::UnaryOp* apUnaryOp)
{
}

void Linux_x86_64_Intel::visit(const ast::UnletStmt* apUnletStmt)
{
}

void Linux_x86_64_Intel::visit(const ast::Var* apVar)
{
}

void Linux_x86_64_Intel::visit(const ast::VarQueryStmt* apVarQueryStmt)
{
}

void Linux_x86_64_Intel::visit(const ast::WhileStmt* apWhileStmt)
{
}
