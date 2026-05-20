#include "CompilationEngine.h"
namespace Parser{
CompilationEngine::CompilationEngine(Tokenise::Tokenizer &tokenizer, std::ofstream &output): tk(tokenizer), out(output){}
void CompilationEngine::printIndent(){
    for(int i = 0; i < indent; i++) out << "  ";
}
void CompilationEngine::openTag(const std::string &tag){
    printIndent();
    out << "<" << tag << ">\n";
    indent++;
}
void CompilationEngine::closeTag(const std::string &tag){
    indent--, printIndent();
    out << "</" << tag << ">\n";
}

void CompilationEngine::writeToken(){
    std::pair<std::string, std::string> cur = tk.current();
    std::string type = cur.first, val = cur.second;
    printIndent();
    out << "<" << type << "> " << val << " </" << type << ">\n";
    tk.advance();
}
bool CompilationEngine::isOp(const std::string &s){
    static const std::unordered_set<std::string> ops ={ "+", "-", "*", "/", "&amp;", "|", "&lt;", "&gt;", "=" };
    return ops.count(s);
}
void CompilationEngine::compileType(){
    writeToken();
}
void CompilationEngine::compileVarName(){
    writeToken();
}
void CompilationEngine::compileClassVarDec(){
    openTag("classVarDec");
    writeToken(), compileType(), compileVarName();
    while(tk.current().second == ",")writeToken(), compileVarName();
    writeToken(), closeTag("classVarDec");
}
void CompilationEngine::compileParameterList(){
    openTag("parameterList");
    if(tk.current().second != ")"){
        compileType(), compileVarName();
        while(tk.current().second == ",")writeToken(), compileType(), compileVarName();
    }
    closeTag("parameterList");
}
void CompilationEngine::compileVarDec(){
    openTag("varDec");
    writeToken(), compileType(), compileVarName();
    while(tk.current().second == ",")writeToken(), compileVarName();
    writeToken(), closeTag("varDec");
}
void CompilationEngine::compileSubroutineBody(){
    openTag("subroutineBody"), writeToken();
    while(tk.current().second == "var")compileVarDec();
    compileStatements();
    writeToken();
    closeTag("subroutineBody");
}
void CompilationEngine::compileSubroutine(){
    openTag("subroutineDec");
    writeToken(), writeToken(), writeToken(), writeToken();
    compileParameterList();
    writeToken(), compileSubroutineBody();
    closeTag("subroutineDec");
}
void CompilationEngine::compileStatements(){
    openTag("statements");
    while(1){
        std::string s = tk.current().second;
        if(s == "let")compileLet();
        else if(s == "if")compileIf();
        else if(s == "while")compileWhile();
        else if(s == "do")compileDo();
        else if(s == "return")compileReturn();
        else break;
    }

    closeTag("statements");
}

void CompilationEngine::compileDo(){
    openTag("doStatement");
    writeToken(), compileSubroutineCall(), writeToken();
    closeTag("doStatement");
}
void CompilationEngine::compileLet(){
    openTag("letStatement");
    writeToken(), writeToken();      
    if(tk.current().second == "[") writeToken(), compileExpression(), writeToken();
    writeToken(), compileExpression(), writeToken();
    closeTag("letStatement");
}
void CompilationEngine::compileWhile(){
    openTag("whileStatement");
    writeToken(), writeToken();
    compileExpression(), writeToken();
    writeToken(), compileStatements();
    writeToken(), closeTag("whileStatement");
}
void CompilationEngine::compileReturn(){
    openTag("returnStatement");
    writeToken();
    if(tk.current().second != ";") compileExpression();
    writeToken(), closeTag("returnStatement");
}
void CompilationEngine::compileIf(){
    openTag("ifStatement");
    writeToken(), writeToken(), compileExpression();
    writeToken(), writeToken(), compileStatements();
    writeToken();
    if(tk.current().second == "else"){
        writeToken(), writeToken();
        compileStatements(), writeToken();
    }
    closeTag("ifStatement");
}
void CompilationEngine::compileExpression(){
    openTag("expression");
    compileTerm();
    while(isOp(tk.current().second)) writeToken(), compileTerm();
    closeTag("expression");
}
void CompilationEngine::compileTerm(){
    openTag("term");
    std::pair<std::string, std::string> cur = tk.current();
    std::string type = cur.first, val = cur.second;
    if(type == "integerConstant" || type == "stringConstant" ||
       (type == "keyword" && (val == "true" || val == "false" || val == "null" || val == "this"))){
        writeToken();
    }
    else if(val == "(") writeToken(), compileExpression(), writeToken();
    else if(val == "-" || val == "~") writeToken(), compileTerm();
    else{
        if(tk.peek().second == "[") writeToken(),writeToken(), compileExpression(), writeToken();
        else if(tk.peek().second == "(" || tk.peek().second == ".") compileSubroutineCall();
        else writeToken();
    }
    closeTag("term");
}
void CompilationEngine::compileExpressionList(){
    openTag("expressionList");
    if(tk.current().second != ")"){
        compileExpression();
        while(tk.current().second == ",") writeToken(), compileExpression();
    }
    closeTag("expressionList");
}
void CompilationEngine::compileSubroutineCall(){
    writeToken();
    if(tk.current().second == ".") writeToken(), writeToken();
    writeToken(), compileExpressionList(), writeToken();
}
void CompilationEngine::compileClass(){
    openTag("class");
    writeToken(), writeToken(), writeToken();
    while(tk.current().second == "static" || tk.current().second == "field") compileClassVarDec();
    while(tk.current().second == "constructor" || tk.current().second == "function" || tk.current().second == "method"){
        compileSubroutine();
    }
    writeToken(), closeTag("class");
}
}