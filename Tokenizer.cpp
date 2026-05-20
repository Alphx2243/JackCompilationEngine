#include "Tokenizer.h"
#include "Utils.h"
#include <fstream>
#include <iterator>
Tokenise::Tokenizer::Tokenizer(const std::string &filename){
    std::ifstream fin(filename);
    std::istreambuf_iterator<char> it(fin.rdbuf());
    std::istreambuf_iterator<char> end;
    std::string code(it, end);
    fin.close();
    std::string cleaned;
    for(int i = 0; i < (int)code.size();){
        if(i + 1 < (int)code.size() && code[i] == '/' && code[i + 1] == '/'){
            while(i < (int)code.size() && code[i] != '\n') i++;
        }
        else if(i + 1 < (int)code.size() && code[i] == '/' && code[i + 1] == '*'){
            i += 2;
            while(i + 1 < (int)code.size() && !(code[i] == '*' && code[i + 1] == '/')) i++;
            i += 2;
        }
        else cleaned += code[i], i++;
    }
    for(int i = 0; i < (int)cleaned.size();){
        if(isspace(cleaned[i])) i++;
        else if(cleaned[i] == '"'){
            i++;
            std::string str;
            while(i < (int)cleaned.size() && cleaned[i] != '"') str += cleaned[i++];
            i++, tokens.push_back({"stringConstant", str});
        }
        else if(symbols.count(cleaned[i])){
            std::string s(1, cleaned[i]);
            tokens.push_back({"symbol", escapeXML(s)}), i++;
        }
        else if(isdigit(cleaned[i])){
            std::string num;
            while(i < (int)cleaned.size() && isdigit(cleaned[i])) num += cleaned[i], i++;
            tokens.push_back({"integerConstant", num});
        }
        else{
            std::string word;
            while(i < (int)cleaned.size() && !isspace(cleaned[i]) && !symbols.count(cleaned[i])) word += cleaned[i], i++;
            if(keywords.count(word)) tokens.push_back({"keyword", word});
            else tokens.push_back({"identifier", word});
        }
    }
}
bool Tokenise::Tokenizer::hasMoreTokens() const {
    return idx < (int)tokens.size();
}

void Tokenise::Tokenizer::advance(){
    if(Tokenise::Tokenizer::hasMoreTokens()) idx++;
}

void Tokenise::Tokenizer::reset(){
    idx = 0;
}

std::pair<std::string, std::string> Tokenise::Tokenizer::current() const {
    return tokens[idx];
}

std::pair<std::string, std::string> Tokenise::Tokenizer::peek(int offset) const {
    if(idx + offset < (int)tokens.size()) return tokens[idx + offset];
    return {"", ""};
}
const std::vector<std::pair<std::string, std::string>>& Tokenise::Tokenizer::getAllTokens() const {
    return tokens;
}