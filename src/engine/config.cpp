/* --- This was made by Claude --- */

#include "engine/config.h"
#include <cctype>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <sstream>
#include <stdexcept>

static const std::string formatName = "aero_sim";
static const std::string formatVersion = "1";

struct Token {
    enum Type { Name, Number, Text, Symbol, End };
    Type type = End;
    std::string text;
    float number = 0.0f;
    int line = 1;
};

struct ConfigReader {
    std::string path;
    std::string source;
    size_t next = 0;
    int line = 1;
    Token token; // the one that is looked at
    std::vector<ConfigSetting> settings;

    std::string place(int line) const {
        return path + ", line " + std::to_string(line) + ": ";
    }

    [[noreturn]] void failExpected(const std::string& expected) const {
        std::string found = token.type == Token::End ? "the end of the file" : "\"" + token.text + "\"";
        throw std::runtime_error(place(token.line) + "expected " + expected + ", found " + found);
    }

    bool isSymbol(const std::string& symbol) const {
        return token.type == Token::Symbol && token.text == symbol;
    }

    template <typename Fits>
    std::string take(Fits fits) {
        size_t first = next;
        while (next < source.size() && fits((unsigned char)source[next])) next++;
        return source.substr(first, next - first);
    }

    void skipSpaceAndComments() {
        while (next < source.size()) {
            if (source[next] == '#') take([](unsigned char c) { return c != '\n'; });
            else if (!std::isspace((unsigned char)source[next])) return;
            else if (source[next++] == '\n') line++;
        }
    }

    void nextToken() {
        skipSpaceAndComments();
        token = {};
        token.line = line;
        if (next == source.size()) return;

        unsigned char first = source[next];
        if (std::isalpha(first) || first == '_') {
            token.type = Token::Name;
            token.text = take([](unsigned char c) { return std::isalnum(c) || c == '_'; });
        }
        else if (std::isdigit(first) || first == '-' || first == '+' || first == '.') {
            token.type = Token::Number;
            token.text = take([](unsigned char c) { return std::isalnum(c) || c == '-' || c == '+' || c == '.'; });
            char* end;
            token.number = std::strtof(token.text.c_str(), &end);
            if (*end != '\0' || !std::isfinite(token.number)) failExpected("a number");
        }
        else if (first == '"') {
            next++;
            token.type = Token::Text;
            token.text = take([](unsigned char c) { return c != '"' && c != '\n'; });
            if (next == source.size() || source[next] != '"') throw std::runtime_error(place(line) + "closing \" is missing");
            next++;
        }
        else {
            token.type = Token::Symbol;
            token.text = source[next++];
            token.text += take([](unsigned char c) { return (c & 0xC0) == 0x80; });
        }
    }

    void skipSymbol(const std::string& symbol) {
        if (!isSymbol(symbol)) failExpected("\"" + symbol + "\"");
        nextToken();
    }

    float readNumber() {
        if (token.type != Token::Number) failExpected("a number");
        float number = token.number;
        nextToken();
        return number;
    }

    std::variant<std::string, float, glm::vec3> readValue() {
        if (token.type == Token::Number) return readNumber();

        if (token.type == Token::Text) {
            std::string text = token.text;
            nextToken();
            return text;
        }

        if (!isSymbol("(")) failExpected("a number, (x, y, z) or \"text\"");
        nextToken();
        glm::vec3 vector;
        vector.x = readNumber();
        skipSymbol(",");
        vector.y = readNumber();
        skipSymbol(",");
        vector.z = readNumber();
        skipSymbol(")");
        return vector;
    }

    // Reads one setting or a block with everything inside
    void readEntry(const std::string& blocks) {
        if (token.type != Token::Name) failExpected("a name");
        std::string name = blocks + token.text;
        int start = token.line;
        nextToken();

        if (isSymbol("=")) {
            nextToken();
            settings.push_back({name, readValue(), place(start)});
            return;
        }

        if (!isSymbol("{")) failExpected("\"=\" or \"{\" after " + name);
        nextToken();
        if (isSymbol("}")) throw std::runtime_error(place(start) + "block " + name + " is empty");
        while (!isSymbol("}")) {
            if (token.type == Token::End) throw std::runtime_error(place(start) + "block " + name + " is never closed");
            readEntry(name + ".");
        }
        nextToken();
    }

    void readFile() {
        nextToken();
        if (token.type != Token::Name || token.text != formatName) failExpected("\"" + formatName + "\" and the version");
        nextToken();
        if (token.type != Token::Number || token.text != formatVersion) failExpected("version " + formatVersion + " of " + formatName);
        nextToken();
        while (token.type != Token::End) readEntry("");
    }
};

std::vector<ConfigSetting> readConfig(const std::string& path) {
    std::ifstream file(path);
    if (!file) throw std::runtime_error("Could not open file: " + path);
    std::stringstream source;
    source << file.rdbuf();

    ConfigReader reader;
    reader.path = path;
    reader.source = source.str();
    reader.readFile();
    return reader.settings;
}
