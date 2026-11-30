// Ian Armando Borde Escobar A00846007

#ifndef REGISTRO_H
#define REGISTRO_H

#include <cstdint>
#include <string>

struct Registro {
    std::string month;
    int day;
    int year;
    std::string time;
    std::string ip;
    std::string message;
    std::uint32_t ipNumber;
    int dateKey;
    int timeKey;
};

struct RegistroAscending {
    bool operator()(const Registro& a, const Registro& b) const {
        if (a.ipNumber != b.ipNumber) return a.ipNumber < b.ipNumber;
        if (a.dateKey != b.dateKey) return a.dateKey < b.dateKey;
        if (a.timeKey != b.timeKey) return a.timeKey < b.timeKey;
        return a.message < b.message;
    }
};

struct RegistroDescending {
    bool operator()(const Registro& a, const Registro& b) const {
        return RegistroAscending()(b, a);
    }
};

#endif
