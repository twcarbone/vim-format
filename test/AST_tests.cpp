#include <gtest/gtest.h>

#include <filesystem>
#include <string>

#include "ASTParser.h"
#include "ASTVisitor.h"
#include "Lexer.h"
#include "util.h"

class ASTTest : public testing::Test
{
protected:
    void test_file(const std::string& asPath)
    {
        std::filesystem::path lcSrcPath { asPath };

        Context lcContext;
        lcContext.add_path(asPath);

        Lexer lcLexer(lcContext);
        lcLexer.tokenize();

        ASTParser lcParser(lcContext, lcLexer.take_tokens());
        lcParser.parse();

        std::stringstream lcAstStrStream;
        ASTVisitor lcVisitor(lcAstStrStream);
        lcParser.root()->accept(lcVisitor);

        std::string lsAstStr = vf::read_file(lcSrcPath.replace_extension("ast"));

        EXPECT_EQ(lsAstStr, lcAstStrStream.str());
    }
};

TEST_F(ASTTest, userfunc)
{
    test_file("test/ast/userfunc.vim");
}

TEST_F(ASTTest, eval)
{
    test_file("test/ast/eval.vim");
}

TEST_F(ASTTest, lockvar)
{
    test_file("test/ast/lockvar.vim");
}

TEST_F(ASTTest, cmdline)
{
    test_file("test/ast/cmdline.vim");
}

TEST_F(ASTTest, heredoc)
{
    test_file("test/ast/heredoc.vim");
}

TEST_F(ASTTest, string)
{
    test_file("test/ast/string.vim");
}

TEST_F(ASTTest, repeat)
{
    test_file("test/ast/repeat.vim");
}

TEST_F(ASTTest, range)
{
    test_file("test/ast/range.vim");
}
