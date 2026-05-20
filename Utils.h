#ifndef UTILS_H
#define UTILS_H
#include <string>
inline std::string escapeXML(const std::string &s){
    if(s == "<") return "&lt;";
    if(s == ">") return "&gt;";
    if(s == "&") return "&amp;";
    if(s == "\"") return "&quot;";
    return s;
}
#endif