#ifndef TOKENIZER_H
#define TOKENIZER_H
#include <string>
#include <vector>
#include <unordered_set>
namespace Tokenise{
    class Tokenizer{
    private:
        std::vector<std::pair<std::string, std::string>> tokens;
        int idx = 0;
        const std::unordered_set<std::string> keywords = {
            "class", "constructor", "function", "method", "field", "static",
            "var", "int", "char", "boolean", "void", "true", "false",
            "null", "this", "let", "do", "if", "else", "while", "return"
        };
        const std::unordered_set<char> symbols = {
            '{', '}', '(', ')', '[', ']', '.', ',', ';',
            '+', '-', '*', '/', '&', '|', '<', '>', '=', '~'
        };
    public:
        Tokenizer(const std::string &filename);
        bool hasMoreTokens() const;
        void advance();
        void reset();
        std::pair<std::string, std::string> current() const;
        std::pair<std::string, std::string> peek(int offset = 1) const;
        const std::vector<std::pair<std::string, std::string>>& getAllTokens() const;
    };

}
#endif