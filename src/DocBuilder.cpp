#include "DocBuilder.h"
#include "Settings.h"
#include "ast.h"

doc::Doc* DocBuilder::root() const
{
    return m_lDocStack.at(0);
}

void DocBuilder::visit(const ast::AssignStmt* apAssignStmt)
{
    push_break();

    push_group();
    {
        push_text(apAssignStmt->ex_cmd()->str());
        m_pDeferredDoc = line_or_space(Settings::SpaceAfterExprCmd);
        apAssignStmt->lexpr()->accept(*this);
        push_line(Settings::OperatorPadding);
        push_text(apAssignStmt->op()->str());
    }
    pop();

    push_group();
    {
        m_pDeferredDoc = line_or_space(Settings::OperatorPadding);
        apAssignStmt->rexpr()->accept(*this);
    }
    pop();
}

void DocBuilder::visit(const ast::BinaryOp* apNode)
{
    apNode->lexpr()->accept(*this);
    push_line(Settings::OperatorPadding);
    push_group();
    {
        push_text(apNode->op()->str());
        m_pDeferredDoc = line_or_space(Settings::OperatorPadding);
        apNode->rexpr()->accept(*this);
    }
    pop();
}

void DocBuilder::visit(const ast::DictAccess* apNode)
{
    apNode->lexpr()->accept(*this);
    push_line(0);
    push_group();
    {
        push_text(apNode->op()->str());
        m_pDeferredDoc = line_or_space(0);
        apNode->rexpr()->accept(*this);
    }
    pop();
}

void DocBuilder::visit(const ast::CallExpr* apNode)
{
    apNode->callable()->accept(*this);
    push_group();
    {
        push_text("(");
        push_nest();
        {
            m_pDeferredDoc = line_or_space(Settings::ParenPadding);
            push_group();
            {
                apNode->args()->accept(*this);
            }
            pop();
            push_line(Settings::ParenPadding);
        }
        pop();
        push_text(")");
    }
    pop();
}

void DocBuilder::visit(const ast::CasedBinaryOp* apNode)
{
    push_group();
    {
        apNode->lexpr()->accept(*this);
        push_line(Settings::OperatorPadding);
        push_text(apNode->op()->str());
        push_text(apNode->case_sensitivity()->str());
        m_pDeferredDoc = line_or_space(Settings::OperatorPadding);
        apNode->rexpr()->accept(*this);
    }
    pop();
}

void DocBuilder::visit(const ast::CommentStmt* apCommentStmt)
{
    if (apCommentStmt->trailing())
    {
        // Force the trailing comment to be on the same line by not using a Break.
        push_text(' ', Settings::SpaceBeforeTrailingComment);
    }
    else
    {
        push_break();
    }

    push_text(apCommentStmt->comment()->str());
}

void DocBuilder::visit(const ast::DictEntry* apNode)
{
    // Push the deferred Line *outside* the group surrounding the dictionary entry. Set
    // the deferred doc to nullptr so we don't get a double Line when the key is visited.

    push_deferred_doc();

    push_group();
    {
        m_pDeferredDoc = nullptr;
        apNode->key()->accept(*this);
        push_line(Settings::SpaceAfterDictKey);
        push_text(":");
        m_pDeferredDoc = line_or_space(Settings::SpaceBeforeDictValue);
        apNode->value()->accept(*this);
    }
    pop();
}

void DocBuilder::visit(const ast::DictExpr* apNode)
{
    push_text(' ', m_pDeferredDoc->nWidth);
    push_text("{");
    m_pDeferredDoc = line_or_space(Settings::CurlyBracePadding);
    push_nest();
    {
        push_group();
        {
            for (size_t i = 0; i < apNode->children().size(); i++)
            {
                apNode->children().at(i)->accept(*this);

                if (i < apNode->children().size() - 1)
                {
                    push_text(",");
                    m_pDeferredDoc = line_or_space(Settings::SpaceAfterDictSeparator);
                }
            }
        }
        pop();
    }
    pop();
    push_line(Settings::CurlyBracePadding);
    push_text("}");
}

void DocBuilder::visit(const ast::EmptyStmt* apNode)
{
    // A Break renders leading whitespace inside a Nest. Use a literal newline instead.
    push_text('\n');
}

void DocBuilder::visit(const ast::ExprCmd* apExprCmd)
{
    push_break();

    push_group();
    {
        push_text(apExprCmd->ex_cmd()->str());

        if (apExprCmd->bang() != nullptr)
        {
            push_text(apExprCmd->bang()->str());
        }

        for (const ast::Node* pChildNode : apExprCmd->children())
        {
            m_pDeferredDoc = line_or_space(Settings::SpaceAfterExprCmd);
            pChildNode->accept(*this);
        }
    }
    pop();
}

void DocBuilder::visit(const ast::RangeExprCmd* apRangeExprCmd)
{
    push_break();

    push_group();
    {
        if (apRangeExprCmd->range() != nullptr)
        {
            apRangeExprCmd->range()->accept(*this);
        }

        push_text(apRangeExprCmd->ex_cmd()->str());

        if (apRangeExprCmd->bang() != nullptr)
        {
            push_text(apRangeExprCmd->bang()->str());
        }

        for (size_t i = 1; i < apRangeExprCmd->children().size(); i++)
        {
            m_pDeferredDoc = line_or_space(Settings::SpaceAfterExprCmd);
            apRangeExprCmd->children().at(i)->accept(*this);
        }
    }
    pop();
}

void DocBuilder::visit(const ast::FnArgList* apNode)
{
    for (size_t i = 0; i < apNode->children().size(); i++)
    {
        apNode->children().at(i)->accept(*this);

        if (i < apNode->children().size() - 1)
        {
            push_text(",");
            m_pDeferredDoc = line_or_space(Settings::SpaceAfterFnArgSeparator);
        }
    }
}

void DocBuilder::visit(const ast::FnParam* apNode)
{
    push_group();
    {
        apNode->name()->accept(*this);

        if (apNode->default_value() != nullptr)
        {
            push_line(Settings::DefaultFnParamPadding);
            push_text("=");
            m_pDeferredDoc = line_or_space(Settings::DefaultFnParamPadding);
            apNode->default_value()->accept(*this);
        }
    }
    pop();
}

void DocBuilder::visit(const ast::FnParamList* apNode)
{
    m_pDeferredDoc = nullptr;

    for (size_t i = 0; i < apNode->children().size(); i++)
    {
        apNode->children().at(i)->accept(*this);

        if (i < apNode->children().size() - 1)
        {
            push_text(",");
            push_line(Settings::SpaceAfterFnParamSeparator);
        }
    }
}

void DocBuilder::visit(const ast::FnStmt* apFnStmt)
{
    push_break();

    push_group();
    {
        push_text(apFnStmt->ex_fu()->str());

        if (apFnStmt->bang() != nullptr)
        {
            push_text(apFnStmt->bang()->str());
        }

        push_line(Settings::SpaceBeforeFunctionName);

        if (apFnStmt->scope() != nullptr)
        {
            push_text(apFnStmt->scope()->str());
        }

        push_text(apFnStmt->name()->str());

        push_text("(");
    }
    pop();

    push_group();
    {
        push_nest();
        {
            push_line(Settings::ParenPadding);
            apFnStmt->params()->accept(*this);
        }
        pop();

        push_line(Settings::ParenPadding);
        push_text(")");
    }
    pop();

    push_group();
    {
        for (const Token* pModifier : apFnStmt->modifiers())
        {
            if (pModifier != nullptr)
            {
                push_line(Settings::ExCmdModifierPadding);
                push_text(pModifier->str());
            }
        }
    }
    pop();

    if (apFnStmt->body()->size() > 0)
    {
        push_nest();
        {
            apFnStmt->body()->accept(*this);
        }
        pop();
    }

    push_break();
    push_text(apFnStmt->ex_endfu()->str());
}

void DocBuilder::visit(const ast::ForStmt* apForStmt)
{
    push_break();

    push_group();
    {
        push_text("for");
        m_pDeferredDoc = line_or_space(Settings::ControlStmtPadding);
        apForStmt->item()->accept(*this);
        push_line(Settings::ControlStmtPadding);
        push_text("in");
    }
    pop();

    push_group();
    {
        m_pDeferredDoc = line_or_space(Settings::ControlStmtPadding, true);
        apForStmt->items()->accept(*this);
    }
    pop();

    push_group();
    {
        if (apForStmt->stmts()->size() > 0)
        {
            push_nest();
            {
                apForStmt->stmts()->accept(*this);
            }
            pop();
        }
        push_break();
        push_text(apForStmt->ex_endfo()->str());
    }
    pop();
}

void DocBuilder::visit(const ast::GroupExpr* apGroupExpr)
{
    push_deferred_doc();
    push_text("(");
    m_pDeferredDoc = line_or_space(Settings::ParenPadding);
    push_group();
    {
        apGroupExpr->expr()->accept(*this);
        push_line(Settings::ParenPadding);
    }
    pop();
    push_text(")");
}

void DocBuilder::visit(const ast::HereDocStmt* apHereDocStmt)
{
    push_break();

    push_group();
    {
        push_text(apHereDocStmt->ex_cmd()->str());
        m_pDeferredDoc = line_or_space(Settings::SpaceAfterExprCmd);
        apHereDocStmt->lexpr()->accept(*this);
        push_line(Settings::OperatorPadding);
        push_text(apHereDocStmt->op()->str());

        push_line(Settings::OperatorPadding);
        for (const Token* pModifier : apHereDocStmt->modifiers())
        {
            push_text(pModifier->str());
            push_line(Settings::ExCmdModifierPadding);
        }

        push_text(apHereDocStmt->endmarker()->str());
    }
    pop();

    m_pDeferredDoc = new doc::Break();

    // heredoc lines shouldn't break. Strings don't break anyway, but expression portions
    // of interpolated strings would break otherwise.
    m_context.bInsideHereDoc = true;

    // Child 0 is left-hand side of =<<
    for (size_t i = 1; i < apHereDocStmt->children().size(); i++)
    {
        push_group();
        {
            apHereDocStmt->children().at(i)->accept(*this);
        }
        pop();
    }

    m_context.bInsideHereDoc = false;
    push_text(apHereDocStmt->endmarker()->str());
}

void DocBuilder::visit(const ast::IfBranch* apIfBranch)
{
    push_group();
    {
        push_text(apIfBranch->token()->str());

        if (apIfBranch->condition() != nullptr)
        {
            m_pDeferredDoc = line_or_space(Settings::ControlStmtPadding);
            apIfBranch->condition()->accept(*this);
        }
    }
    pop();
    if (apIfBranch->body()->size() > 0)
    {
        push_nest();
        {
            apIfBranch->body()->accept(*this);
        }
        pop();
    }
    push_break();
}

void DocBuilder::visit(const ast::IfStmt* apIfStmt)
{
    push_break();

    push_group();
    {
        for (const ast::Node* pChildNode : apIfStmt->children())
        {
            pChildNode->accept(*this);
        }

        push_text(apIfStmt->ex_endif()->str());
    }
    pop();
}

void DocBuilder::visit(const ast::IndexExpr* apNode)
{
    apNode->indexable()->accept(*this);
    push_text("[");
    m_pDeferredDoc = line_or_space(Settings::SquareBracketPadding);
    push_nest();
    {
        push_group();
        {
            apNode->index()->accept(*this);
            push_line(Settings::SquareBracketPadding);
        }
        pop();
    }
    pop();
    push_text("]");
}

void DocBuilder::visit(const ast::InterpStr* apInterpStr)
{
    for (ast::Node* pChildNode : apInterpStr->children())
    {
        pChildNode->accept(*this);

        // Reset the deferred line width so the expression parts of interpolated strings
        // don't get extra spaces printed.
        m_pDeferredDoc = line_or_space(0);
    }
}

void DocBuilder::visit(const ast::JumpStmt* apJumpStmt)
{
    push_break();

    push_group();
    {
        push_text(apJumpStmt->ex_cmd()->str());

        if (apJumpStmt->expr() != nullptr)
        {
            m_pDeferredDoc = line_or_space(Settings::ReturnStmtPadding);
            apJumpStmt->expr()->accept(*this);
        }
    }
    pop();
}

void DocBuilder::visit(const ast::ListAssignExpr* apListAssignExpr)
{
    push_text(' ', m_pDeferredDoc->nWidth);
    push_text("[");
    m_pDeferredDoc = line_or_space(Settings::SquareBracketPadding);
    push_nest();
    {
        push_group();
        {
            for (size_t i = 0; i < apListAssignExpr->children().size(); i++)
            {
                apListAssignExpr->children().at(i)->accept(*this);

                if (apListAssignExpr->semi() == nullptr)
                {
                    if (i < apListAssignExpr->children().size() - 1)
                    {
                        push_text(",");
                        m_pDeferredDoc = line_or_space(Settings::SpaceAfterListSeparator);
                    }
                }
                else
                {
                    if (i < apListAssignExpr->children().size() - 2)
                    {
                        push_text(",");
                        m_pDeferredDoc = line_or_space(Settings::SpaceAfterListSeparator);
                    }
                    else if (i == apListAssignExpr->children().size() - 2)
                    {
                        push_text(";");
                        m_pDeferredDoc = line_or_space(1);
                    }
                }
            }
        }
        pop();
    }
    pop();
    push_line(Settings::SquareBracketPadding);
    push_text("]");
}

void DocBuilder::visit(const ast::ListExpr* apNode)
{
    push_text(' ', m_pDeferredDoc->nWidth);
    push_text("[");
    m_pDeferredDoc = line_or_space(Settings::SquareBracketPadding);
    push_nest();
    {
        push_group();
        {
            for (size_t i = 0; i < apNode->children().size(); i++)
            {
                apNode->children().at(i)->accept(*this);

                if (i < apNode->children().size() - 1)
                {
                    push_text(",");
                    m_pDeferredDoc = line_or_space(Settings::SpaceAfterListSeparator);
                }
            }
        }
        pop();
    }
    pop();
    push_line(Settings::SquareBracketPadding);
    push_text("]");
}

void DocBuilder::visit(const ast::Literal* apNode)
{
    push_deferred_doc();
    push_text(apNode->token()->str());
}

void DocBuilder::visit(const ast::LiteralStr* apNode)
{
    push_deferred_doc();
    push_str_expr(apNode);
}

void DocBuilder::visit(const ast::LockVarStmt* apLockVarStmt)
{
    push_break();

    push_group();
    {
        push_text(apLockVarStmt->ex_cmd()->str());

        if (apLockVarStmt->bang() != nullptr)
        {
            push_text(apLockVarStmt->bang()->str());
        }

        if (apLockVarStmt->depth() != nullptr)
        {
            push_line(Settings::SpaceAfterExprCmd);
            push_text(apLockVarStmt->depth()->str());
        }

        m_pDeferredDoc = line_or_space(Settings::SpaceAfterExprCmd);

        for (const ast::Node* pChildNode : apLockVarStmt->children())
        {
            pChildNode->accept(*this);
            m_pDeferredDoc = line_or_space(Settings::SpaceAfterListSeparator);
        }
    }
    pop();
}

void DocBuilder::visit(const ast::MethodCallExpr* apMethodCallExpr)
{
    push_group();
    {
        apMethodCallExpr->receiver()->accept(*this);
        push_text(apMethodCallExpr->op()->str());
        m_pDeferredDoc = line_or_space(0);
        apMethodCallExpr->call()->accept(*this);
    }
    pop();
}

void DocBuilder::visit(const ast::Pattern* apNode)
{
    push_deferred_doc();
    push_str_expr(apNode);
}

void DocBuilder::visit(const ast::Program* apNode)
{
    push_group();
    {
        for (ast::Node* pChildNode : apNode->children())
        {
            pChildNode->accept(*this);
        }
    }

    // Newline at end of file
    push_break();
}

void DocBuilder::visit(const ast::LineSpec* apLineSpec)
{
    for (const ast::Node* pChildNode : apLineSpec->children())
    {
        pChildNode->accept(*this);
    }
}

void DocBuilder::visit(const ast::Range* apRange)
{
    m_pDeferredDoc = nullptr;

    push_group();
    {
        if (apRange->left() != nullptr)
        {
            apRange->left()->accept(*this);
        }

        if (apRange->sep() != nullptr)
        {
            push_text(apRange->sep()->str());
        }

        if (apRange->right() != nullptr)
        {
            apRange->right()->accept(*this);
        }
    }
    pop();
}

void DocBuilder::visit(const ast::SliceExpr* apNode)
{
    apNode->sliceable()->accept(*this);

    push_text("[");
    m_pDeferredDoc = line_or_space(Settings::SquareBracketPadding);

    if (apNode->start() != nullptr)
    {
        push_nest();
        {
            push_group();
            {
                apNode->start()->accept(*this);
                push_line(Settings::SquareBracketPadding);
            }
            pop();
        }
        pop();
    }

    push_text(":");
    m_pDeferredDoc = line_or_space(0);

    if (apNode->stop() != nullptr)
    {
        push_nest();
        {
            push_group();
            {
                apNode->stop()->accept(*this);
                push_line(Settings::SquareBracketPadding);
            }
            pop();
        }
        pop();
    }

    push_text("]");
}

void DocBuilder::visit(const ast::StmtList* apNode)
{
    for (size_t i = 0; i < apNode->children().size(); i++)
    {
        apNode->children().at(i)->accept(*this);
    }
}

void DocBuilder::visit(const ast::StrConst* apNode)
{
    push_deferred_doc();
    push_str_expr(apNode);
}

void DocBuilder::visit(const ast::TernaryOp* apTernaryOp)
{
    apTernaryOp->lexpr()->accept(*this);
    push_line(Settings::OperatorPadding);

    push_group();
    {
        push_text(apTernaryOp->lop()->str());
        m_pDeferredDoc = line_or_space(Settings::OperatorPadding);
        apTernaryOp->mexpr()->accept(*this);
        push_line(Settings::OperatorPadding);
    }
    pop();

    push_group();
    {
        push_text(apTernaryOp->rop()->str());
        m_pDeferredDoc = line_or_space(Settings::OperatorPadding);
        apTernaryOp->rexpr()->accept(*this);
    }
    pop();
}

void DocBuilder::visit(const ast::TryBranch* apTryBranch)
{
    push_group();
    {
        push_text(apTryBranch->ex_cmd()->str());

        if (apTryBranch->pattern() != nullptr)
        {
            m_pDeferredDoc = line_or_space(Settings::ControlStmtPadding);
            apTryBranch->pattern()->accept(*this);
        }
    }
    pop();
    if (apTryBranch->body()->size() > 0)
    {
        push_nest();
        {
            apTryBranch->body()->accept(*this);
        }
        pop();
    }
    push_break();
}

void DocBuilder::visit(const ast::TryStmt* apTryStmt)
{
    push_break();

    push_group();
    {
        for (const ast::Node* pChildNode : apTryStmt->children())
        {
            pChildNode->accept(*this);
        }

        push_text(apTryStmt->ex_endtry()->str());
    }
    pop();
}

void DocBuilder::visit(const ast::UnaryOp* apUnaryOp)
{
    push_group();
    {
        push_deferred_doc();
        push_text(apUnaryOp->op()->str());
        m_pDeferredDoc = line_or_space(0);
        apUnaryOp->rexpr()->accept(*this);
    }
    pop();
}

void DocBuilder::visit(const ast::UnletStmt* apUnletStmt)
{
    push_break();

    push_group();
    {
        push_text(apUnletStmt->ex_unlet()->str());

        if (apUnletStmt->bang() != nullptr)
        {
            push_text(apUnletStmt->bang()->str());
        }

        m_pDeferredDoc = line_or_space(Settings::SpaceAfterExprCmd);
        apUnletStmt->expr()->accept(*this);
    }
    pop();
}

void DocBuilder::visit(const ast::Var* apNode)
{
    push_deferred_doc();
    push_group();
    {
        if (apNode->sigil() != nullptr)
        {
            push_text(apNode->sigil()->str());
        }

        if (apNode->scope() != nullptr)
        {
            push_text(apNode->scope()->str());
        }

        if (apNode->name() != nullptr)
        {
            push_text(apNode->name()->str());
        }
    }
    pop();
}

void DocBuilder::visit(const ast::VarQueryStmt* apNode)
{
    push_break();

    push_group();
    {
        push_text(apNode->ex_cmd()->str());

        for (ast::Node* pChildNode : apNode->children())
        {
            m_pDeferredDoc = line_or_space(Settings::SpaceAfterExprCmd);
            pChildNode->accept(*this);
        }
        pop();
    }
}

void DocBuilder::visit(const ast::WhileStmt* apWhileStmt)
{
    push_break();

    push_group();
    {
        push_text(apWhileStmt->ex_cmd_while()->str());
        m_pDeferredDoc = line_or_space(Settings::ControlStmtPadding);
        apWhileStmt->condition()->accept(*this);
    }
    pop();
    if (apWhileStmt->stmts()->size() > 0)
    {
        push_nest();
        {
            apWhileStmt->stmts()->accept(*this);
        }
        pop();
    }
    push_break();
    push_text(apWhileStmt->ex_cmd_endwile()->str());
}

void DocBuilder::push_text(const std::string& asText)
{
    doc::Doc* pText = new doc::Text(asText);
    m_lDocStack.back()->push(pText);
}

void DocBuilder::push_text(char aText, size_t anCount)
{
    push_text(std::string(anCount, aText));
}

void DocBuilder::push_line(size_t anWidth, bool abTrailingWhitespace)
{
    m_lDocStack.back()->push(line_or_space(anWidth, abTrailingWhitespace));
}

doc::Doc* DocBuilder::line_or_space(size_t anWidth, bool abTrailingWhitespace)
{
    doc::Doc* pDoc;

    if (m_context.bInsideHereDoc)
    {
        pDoc = new doc::Text(' ', anWidth);
    }
    else
    {
        pDoc = new doc::Line(anWidth, abTrailingWhitespace);
    }

    return pDoc;
}

void DocBuilder::push_deferred_doc()
{
    // We "defer" a doc (usually whitespace) because the node we are currently visiting
    // decides what whitespace to include in the next node.

    if (m_pDeferredDoc == nullptr)
    {
        return;
    }

    m_lDocStack.back()->push(m_pDeferredDoc);
}

void DocBuilder::push_break()
{
    // Breaks are added at the beginning of a statement. The alternative is to simply add
    // a break at the end of each statement automatically. However, this causes trailing
    // comments to be rendered on a new line. By deferring the Break to the beginning of
    // the next statement, we give a trailing comment AST node a chance to be visited
    // without the previous statement adding a Break prematurely. We don't add a break
    // before the first line of the program.

    if (m_context.bBeginningOfProgram)
    {
        m_context.bBeginningOfProgram = false;
    }
    else
    {
        doc::Break* pBreak = new doc::Break();
        m_lDocStack.back()->push(pBreak);
    }
}

void DocBuilder::push_group()
{
    m_lDocStack.push_back(new doc::Group());
}

void DocBuilder::push_nest()
{
    m_lDocStack.push_back(new doc::Nest());
}

void DocBuilder::pop()
{
    doc::Doc* pOld = m_lDocStack.back();
    m_lDocStack.pop_back();
    m_lDocStack.back()->push(pOld);
}

void DocBuilder::push_str_expr(const ast::StrExpr* apStrExpr)
{
    std::string lstr = apStrExpr->ldelim() == nullptr ? "" : apStrExpr->ldelim()->str();
    std::string rstr = apStrExpr->rdelim() == nullptr ? "" : apStrExpr->rdelim()->str();
    std::string str = apStrExpr->str() == nullptr ? "" : apStrExpr->str()->str();

    push_text(lstr + str + rstr);
}

void DocBuilder::visit_children(const ast::Node* apNode, const std::string& asDelimiter)
{
    for (size_t i = 0; i < apNode->children().size(); i++)
    {
        push_group();
        {
            if (!asDelimiter.empty())
            {
                push_text(asDelimiter);
            }

            apNode->children().at(i)->accept(*this);
        }
        pop();
    }
}
