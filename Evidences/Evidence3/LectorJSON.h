// Ian Armando Borde Escobar A00846007

#ifndef LECTORJSON_H
#define LECTORJSON_H

#include "Registro.h"
#include "BST.h"

#include <cctype>
#include <cstdint>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

struct InvalidRecord {
    std::size_t position;
    std::string reason;
};

struct ReadReport {
    std::size_t read;
    std::vector<Registro> records;
    std::vector<InvalidRecord> invalid;
};

class JsonParser {
public:
    struct Field { std::string name, value; bool isString; };

private:
    std::string input;
    std::size_t pos;

    void whitespace() {
        while (pos < input.size() && std::isspace(static_cast<unsigned char>(input[pos]))) ++pos;
    }

    char take() {
        if (pos >= input.size()) throw std::runtime_error("JSON incompleto.");
        return input[pos++];
    }

    void expect(char c) {
        whitespace();
        if (take() != c) throw std::runtime_error(std::string("Se esperaba '") + c + "'.");
    }

    static void appendUtf8(std::string& out, unsigned int code) {
        if (code <= 0x7f) out += static_cast<char>(code);
        else if (code <= 0x7ff) {
            out += static_cast<char>(0xc0 | (code >> 6));
            out += static_cast<char>(0x80 | (code & 0x3f));
        } else {
            out += static_cast<char>(0xe0 | (code >> 12));
            out += static_cast<char>(0x80 | ((code >> 6) & 0x3f));
            out += static_cast<char>(0x80 | (code & 0x3f));
        }
    }

    unsigned int hex4() {
        unsigned int value = 0;
        for (int i = 0; i < 4; ++i) {
            const char c = take();
            value <<= 4;
            if (c >= '0' && c <= '9') value += c - '0';
            else if (c >= 'a' && c <= 'f') value += c - 'a' + 10;
            else if (c >= 'A' && c <= 'F') value += c - 'A' + 10;
            else throw std::runtime_error("Escape unicode invalido.");
        }
        return value;
    }

    std::string stringValue() {
        expect('"');
        std::string result;
        while (true) {
            const char c = take();
            if (c == '"') break;
            if (static_cast<unsigned char>(c) < 0x20) throw std::runtime_error("Caracter de control en cadena JSON.");
            if (c != '\\') { result += c; continue; }
            const char esc = take();
            if (esc == '"' || esc == '\\' || esc == '/') result += esc;
            else if (esc == 'b') result += '\b';
            else if (esc == 'f') result += '\f';
            else if (esc == 'n') result += '\n';
            else if (esc == 'r') result += '\r';
            else if (esc == 't') result += '\t';
            else if (esc == 'u') appendUtf8(result, hex4());
            else throw std::runtime_error("Escape JSON invalido.");
        }
        return result;
    }

    std::string scalarValue(bool& isString) {
        whitespace();
        if (pos < input.size() && input[pos] == '"') { isString = true; return stringValue(); }
        isString = false;
        const std::size_t start = pos;
        while (pos < input.size() && input[pos] != ',' && input[pos] != '}' && !std::isspace(static_cast<unsigned char>(input[pos]))) ++pos;
        if (start == pos) throw std::runtime_error("Valor JSON vacio.");
        return input.substr(start, pos - start);
    }

    void skipValue() {
        whitespace();
        if (pos >= input.size()) throw std::runtime_error("JSON incompleto.");
        if (input[pos] == '"') { stringValue(); return; }
        if (input[pos] == '{' || input[pos] == '[') {
            const char open = take();
            const char close = open == '{' ? '}' : ']';
            whitespace();
            if (pos < input.size() && input[pos] == close) { ++pos; return; }
            while (true) {
                if (open == '{') { stringValue(); expect(':'); }
                skipValue();
                whitespace();
                if (take() == close) break;
                --pos;
                expect(',');
            }
            return;
        }
        bool flag = false;
        scalarValue(flag);
    }

    std::vector<Field> object() {
        std::vector<Field> fields;
        expect('{');
        whitespace();
        if (pos < input.size() && input[pos] == '}') { ++pos; return fields; }
        while (true) {
            const std::string key = stringValue();
            expect(':');
            whitespace();
            if (pos < input.size() && (input[pos] == '[' || input[pos] == '{')) {
                skipValue();
                fields.push_back(Field{key, "<complex>", false});
            } else {
                bool isString = false;
                const std::string value = scalarValue(isString);
                fields.push_back(Field{key, value, isString});
            }
            whitespace();
            const char separator = take();
            if (separator == '}') break;
            if (separator != ',') throw std::runtime_error("Se esperaba ',' o '}' en objeto JSON.");
            whitespace();
        }
        return fields;
    }

public:
    explicit JsonParser(const std::string& text) : input(text), pos(0) {}

    std::vector<std::vector<Field> > parse() {
        std::vector<std::vector<Field> > objects;
        expect('[');
        whitespace();
        if (pos < input.size() && input[pos] == ']') { ++pos; return objects; }
        while (true) {
            objects.push_back(object());
            whitespace();
            const char separator = take();
            if (separator == ']') break;
            if (separator != ',') throw std::runtime_error("Se esperaba ',' o ']' en arreglo JSON.");
            whitespace();
        }
        whitespace();
        if (pos != input.size()) throw std::runtime_error("Hay contenido despues del arreglo JSON.");
        return objects;
    }
};

inline bool parseIntStrict(const std::string& text, int& result) {
    if (text.empty()) return false;
    std::size_t i = (text[0] == '-') ? 1 : 0;
    if (i == text.size()) return false;
    long long value = 0;
    for (; i < text.size(); ++i) {
        if (!std::isdigit(static_cast<unsigned char>(text[i]))) return false;
        value = value * 10 + text[i] - '0';
        if (value > 2147483648LL) return false;
    }
    if (text[0] == '-') value = -value;
    if (value < -2147483647LL - 1 || value > 2147483647LL) return false;
    result = static_cast<int>(value);
    return true;
}

inline int monthNumber(const std::string& month) {
    const char* names[] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
    for (int i = 0; i < 12; ++i) if (month == names[i]) return i + 1;
    return 0;
}

inline bool validTime(const std::string& time, int& seconds) {
    if (time.size() != 8 || time[2] != ':' || time[5] != ':') return false;
    int parts[3] = {0, 0, 0};
    const int starts[] = {0, 3, 6};
    for (int p = 0; p < 3; ++p) {
        for (int j = 0; j < 2; ++j) {
            const char c = time[starts[p] + j];
            if (!std::isdigit(static_cast<unsigned char>(c))) return false;
            parts[p] = parts[p] * 10 + c - '0';
        }
    }
    if (parts[0] > 23 || parts[1] > 59 || parts[2] > 59) return false;
    seconds = parts[0] * 3600 + parts[1] * 60 + parts[2];
    return true;
}

inline bool parseIPv4(const std::string& ip, std::uint32_t& number) {
    unsigned int octets[4] = {0, 0, 0, 0};
    int part = 0, digits = 0;
    for (std::size_t i = 0; i <= ip.size(); ++i) {
        if (i == ip.size() || ip[i] == '.') {
            if (digits == 0 || part >= 4) return false;
            ++part;
            digits = 0;
            continue;
        }
        if (!std::isdigit(static_cast<unsigned char>(ip[i])) || part >= 4 || ++digits > 3) return false;
        octets[part] = octets[part] * 10 + static_cast<unsigned int>(ip[i] - '0');
        if (octets[part] > 255) return false;
    }
    if (part != 4) return false;
    number = (octets[0] << 24) | (octets[1] << 16) | (octets[2] << 8) | octets[3];
    return true;
}

inline std::string trim(const std::string& value) {
    std::size_t first = 0, last = value.size();
    while (first < last && std::isspace(static_cast<unsigned char>(value[first]))) ++first;
    while (last > first && std::isspace(static_cast<unsigned char>(value[last - 1]))) --last;
    return value.substr(first, last - first);
}

inline ReadReport readLog(const std::string& filename, BST<std::uint32_t>& ipTree) {
    std::ifstream file(filename.c_str());
    if (!file) throw std::runtime_error("No se pudo abrir " + filename);
    std::ostringstream buffer;
    buffer << file.rdbuf();
    JsonParser parser(buffer.str());
    const std::vector<std::vector<JsonParser::Field> > objects = parser.parse();
    ReadReport report;
    report.read = objects.size();
    const char* names[] = {"month", "day", "year", "time", "ip", "message"};

    for (std::size_t i = 0; i < objects.size(); ++i) {
        std::string values[6];
        bool found[6] = {false, false, false, false, false, false};
        bool types[6] = {false, false, false, false, false, false};

        for (std::size_t f = 0; f < objects[i].size(); ++f) {
            for (int k = 0; k < 6; ++k) if (objects[i][f].name == names[k]) {
                values[k] = objects[i][f].value;
                found[k] = true;
                types[k] = objects[i][f].isString;
            }
        }

        std::string reason;
        for (int k = 0; k < 6; ++k) if (!found[k]) { reason = std::string("falta campo '") + names[k] + "'"; break; }
        if (reason.empty() && (!types[0] || types[1] || types[2] || !types[3] || !types[4] || !types[5]))
            reason = "month, time, ip y message deben ser texto; day y year deben ser numeros";

        int day = 0, year = 0;
        if (reason.empty() && (!parseIntStrict(values[1], day) || !parseIntStrict(values[2], year)))
            reason = "day y year deben ser enteros";

        const int month = reason.empty() ? monthNumber(values[0]) : 0;
        if (reason.empty() && month == 0) reason = "mes inexistente (usa Jan ... Dec)";
        if (reason.empty() && (year < 1 || year > 9999)) reason = "año fuera de rango (1-9999)";

        if (reason.empty()) {
            const bool leap = year % 400 == 0 || (year % 4 == 0 && year % 100 != 0);
            const int days[] = {31, leap ? 29 : 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
            if (day < 1 || day > days[month - 1]) reason = "día imposible para el mes y año";
        }

        int timeKey = 0;
        if (reason.empty() && !validTime(values[3], timeKey))
            reason = "hora invalida (formato HH:MM:SS o rango)";

        std::uint32_t ipNumber = 0;
        if (reason.empty() && !parseIPv4(values[4], ipNumber))
            reason = "IP IPv4 mal formada";
        if (reason.empty() && trim(values[5]).empty()) reason = "message vacio";

        if (!reason.empty()) {
            report.invalid.push_back(InvalidRecord{i + 1, reason});
            continue;
        }

        Registro record;
        record.month = values[0]; record.day = day; record.year = year;
        record.time = values[3]; record.ip = values[4]; record.message = values[5];
        record.ipNumber = ipNumber; record.dateKey = year * 10000 + month * 100 + day; record.timeKey = timeKey;
        report.records.push_back(record);
        ipTree.insert(ipNumber);
    }

    return report;
}

#endif