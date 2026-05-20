#include "Tokenizer.h"
#include "CompilationEngine.h"

#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <cstring>
#ifdef _WIN32
#ifndef popen
#define popen _popen
#endif
#ifndef pclose
#define pclose _pclose
#endif
#endif
std::string makeOutputName(const std::string &input, const std::string &suffix){
    return input.substr(0, input.size() - 5) + suffix + ".xml";
}
void writeTokensXML(const std::string &filename, Tokenise::Tokenizer &tokenizer){
    std::ofstream out(filename.c_str());
    out << "<tokens>\n";
    const std::vector<std::pair<std::string, std::string> > &tokens = tokenizer.getAllTokens();
    for(size_t i = 0; i < tokens.size(); i++){
        out << "<" << tokens[i].first << "> " << tokens[i].second << " </" << tokens[i].first << ">\n";
    }
    out << "</tokens>\n";
}
void processFile(const std::string &file){
    Tokenise::Tokenizer tokenizer(file);
    writeTokensXML(makeOutputName(file, "T"), tokenizer);
    tokenizer.reset();
    std::ofstream out(makeOutputName(file, "").c_str());
    Parser::CompilationEngine engine(tokenizer, out);
    engine.compileClass();
}
bool endsWith(const std::string &s, const std::string &suffix){
    if(s.size() < suffix.size()) return false;
    return s.substr(s.size() - suffix.size()) == suffix;
}
void processDirectory(const std::string &path){
    std::string cmd = "find \"" + path + "\" -maxdepth 1 -name \"*.jack\"";
    FILE *pipe = popen(cmd.c_str(), "r");
    if(pipe == NULL){
        std::cerr << "Invalid input path\n"; std::exit(1);
    }
    char buffer[4096];
    while(fgets(buffer, sizeof(buffer), pipe)){
        std::string file(buffer);
        while(!file.empty() && (file[file.size() - 1] == '\n' || file[file.size() - 1] == '\r')) file.pop_back();
        if(!file.empty()) processFile(file);
    }
    pclose(pipe);
}
int main(int argc, char *argv[]){
    if(argc != 2){
        std::cerr << "Usage: JackAnalyzer <input path>\n";
        return 1;
    }
    std::string path = argv[1];
    if(endsWith(path, ".jack")) processFile(path);
    else processDirectory(path);
    return 0;
}