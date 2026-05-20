#ifndef COMPILATION_ENGINE_H
#define COMPILATION_ENGINE_H
#include "Tokenizer.h"
#include <fstream>
#include <string>
#include <unordered_set>
namespace Parser{
class CompilationEngine{
private:
    Tokenise::Tokenizer &tk;
    std::ofstream &out;
    int indent = 0;
    void printIndent();
    void openTag(const std::string &tag);
    void closeTag(const std::string &tag);
    void writeToken();
    bool isOp(const std::string &s);
    void compileType();
    void compileVarName();
    void compileClassVarDec();
    void compileParameterList();
    void compileVarDec();
    void compileSubroutineBody();
    void compileSubroutine();
    void compileStatements();
    void compileDo();
    void compileLet();
    void compileWhile();
    void compileReturn();
    void compileIf();
    void compileExpression();
    void compileTerm();
    void compileExpressionList();
    void compileSubroutineCall();
public:
    CompilationEngine(Tokenise::Tokenizer &tokenizer, std::ofstream &output);
    void compileClass();
};
}

#endif