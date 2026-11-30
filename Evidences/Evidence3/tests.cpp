// Ian Armando Borde Escobar A00846007

#include "BST.h"
#include "Heap.h"
#include "LectorJSON.h"
#include "Registro.h"

#include <cstdint>
#include <cstdio>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct MaxInt {
    bool operator()(int a, int b) const { return a > b; }
};

struct MinInt {
    bool operator()(int a, int b) const { return a < b; }
};

int total = 0;
int passed = 0;

void check(const std::string& name, const std::string& expected, const std::string& obtained) {
    ++total;
    const bool ok = expected == obtained;
    if (ok) ++passed;
    std::cout << std::left << std::setw(46) << name
              << " esperado: " << std::setw(18) << expected
              << " obtenido: " << std::setw(18) << obtained
              << (ok ? "OK" : "FALLO") << '\n';
}

std::string str(unsigned long long n) {
    std::ostringstream out;
    out << n;
    return out.str();
}

std::string join(const std::vector<int>& v) {
    std::string s;
    for (std::size_t i = 0; i < v.size(); ++i) s += (i ? " " : "") + str(v[i]);
    return s;
}

template <typename H>
std::string tryPop(H& heap) {
    try { heap.pop(); return "sin error"; } catch (const std::out_of_range&) { return "out_of_range"; }
}

template <typename H>
std::string tryTop(H& heap) {
    try { heap.top(); return "sin error"; } catch (const std::out_of_range&) { return "out_of_range"; }
}

Registro make(const std::string& ip, int date, int time, const std::string& message) {
    Registro r;
    std::uint32_t n = 0;
    parseIPv4(ip, n);
    r.ip = ip; r.ipNumber = n; r.dateKey = date; r.timeKey = time; r.message = message;
    r.day = 1; r.year = 2024;
    return r;
}

int main() {
    std::cout << "HEAP\n";
    Heap<int, MaxInt> h;
    check("Heap vacio: empty()", "1", str(h.empty()));
    check("Heap vacio: size()", "0", str(h.size()));
    check("Heap vacio: height()", "0", str(h.height()));
    check("Heap vacio: top()", "out_of_range", tryTop(h));
    check("Heap vacio: pop()", "out_of_range", tryPop(h));
    h.push(5);
    check("Un elemento: top()", "5", str(h.top()));
    check("Un elemento: height()", "1", str(h.height()));
    check("Un elemento: pop()", "5", str(h.pop()));
    check("Tras pop de unico elemento: empty()", "1", str(h.empty()));

    Heap<int, MaxInt> hh;
    for (int i = 1; i <= 7; ++i) hh.push(i);
    check("7 elementos: height()", "3", str(hh.height()));
    hh.push(8);
    check("8 elementos: height()", "4", str(hh.height()));

    Heap<int, MaxInt> mx;
    int xs[] = {4, 9, 1, 7, 9, 3};
    for (int i = 0; i < 6; ++i) mx.push(xs[i]);
    check("MaxHeap: top()", "9", str(mx.top()));
    std::vector<int> outMax;
    while (!mx.empty()) outMax.push_back(mx.pop());
    check("MaxHeap con duplicados: orden de pop", "9 9 7 4 3 1", join(outMax));

    Heap<int, MinInt> mn;
    for (int i = 0; i < 6; ++i) mn.push(xs[i]);
    check("MinHeap: top()", "1", str(mn.top()));
    std::vector<int> outMin;
    while (!mn.empty()) outMin.push_back(mn.pop());
    check("MinHeap con duplicados: orden de pop", "1 3 4 7 9 9", join(outMin));

    Heap<int, MaxInt> eq;
    for (int i = 0; i < 5; ++i) eq.push(2);
    check("Todos iguales: top()", "2", str(eq.top()));
    check("Todos iguales: size()", "5", str(eq.size()));

    Heap<int, MaxInt> cnt;
    cnt.push(1);
    check("Contador tras 1 push (sin padre)", "0", str(cnt.comparisonCount()));
    cnt.push(2);
    check("Contador tras 2o push (sube y compara)", "1", str(cnt.comparisonCount()));
    cnt.resetComparisons();
    check("resetComparisons()", "0", str(cnt.comparisonCount()));

    std::cout << "\nHEAP SORT\n";
    std::vector<int> v0;
    heapSort(v0, MaxInt());
    check("Vector vacio", "", join(v0));
    std::vector<int> v1(1, 7);
    heapSort(v1, MaxInt());
    check("Un elemento", "7", join(v1));
    std::vector<int> v2;
    for (int i = 1; i <= 6; ++i) v2.push_back(i);
    heapSort(v2, MaxInt());
    check("Ya ordenado, mayor a menor", "6 5 4 3 2 1", join(v2));
    std::vector<int> v3;
    for (int i = 6; i >= 1; --i) v3.push_back(i);
    heapSort(v3, MinInt());
    check("Inverso, menor a mayor", "1 2 3 4 5 6", join(v3));
    std::vector<int> v4;
    int ys[] = {3, 1, 3, 2, 1};
    for (int i = 0; i < 5; ++i) v4.push_back(ys[i]);
    heapSort(v4, MinInt());
    check("Con repetidos, menor a mayor", "1 1 2 3 3", join(v4));

    std::cout << "\nDESEMPATE DE REGISTROS (IP, fecha, hora, mensaje)\n";
    std::vector<Registro> rs;
    rs.push_back(make("10.0.0.1", 20240101, 100, "zeta"));
    rs.push_back(make("10.0.0.1", 20240101, 100, "alfa"));
    rs.push_back(make("10.0.0.1", 20240101, 100, "medio"));
    heapSort(rs, RegistroAscending());
    check("Misma IP, fecha y hora: ascendente", "alfa medio zeta", rs[0].message + " " + rs[1].message + " " + rs[2].message);
    heapSort(rs, RegistroDescending());
    check("Misma IP, fecha y hora: descendente", "zeta medio alfa", rs[0].message + " " + rs[1].message + " " + rs[2].message);
    std::vector<Registro> ips;
    ips.push_back(make("10.0.0.10", 20240101, 0, "a"));
    ips.push_back(make("10.0.0.9", 20240101, 0, "b"));
    heapSort(ips, RegistroAscending());
    check("IP numerica: 10.0.0.9 antes que 10.0.0.10", "10.0.0.9", ips[0].ip);
    std::vector<Registro> dates;
    dates.push_back(make("10.0.0.1", 20240102, 0, "a"));
    dates.push_back(make("10.0.0.1", 20240101, 5, "b"));
    heapSort(dates, RegistroAscending());
    check("Misma IP: fecha menor primero", "20240101", str(dates[0].dateKey));

    std::cout << "\nBST\n";
    BST<std::uint32_t> t;
    std::size_t c = 99;
    check("BST vacio: size()", "0", str(t.size()));
    check("BST vacio: height()", "0", str(t.height()));
    check("BST vacio: search()", "0", str(t.search(5, c)));
    check("BST vacio: comparaciones de search", "0", str(c));
    t.insert(50);
    t.insert(50);
    t.insert(50);
    check("Repetida x3: size() (un solo nodo)", "1", str(t.size()));
    check("Repetida x3: contador", "3", str(t.search(50, c)));
    check("Repetida x3: comparaciones en raiz", "1", str(c));
    t.insert(30);
    t.insert(70);
    t.insert(60);
    check("Tras 4 IPs distintas: size()", "4", str(t.size()));
    check("Buscar 60 (hijo de 70): comparaciones", "3", (t.search(60, c), str(c)));
    check("Buscar inexistente 65: contador", "0", str(t.search(65, c)));
    check("Buscar inexistente 65: comparaciones", "3", str(c));

    BST<std::uint32_t> degenerate;
    for (std::uint32_t i = 1; i <= 100; ++i) degenerate.insert(i);
    check("100 IPs ordenadas: height() (degenerado)", "100", str(degenerate.height()));
    check("100 IPs ordenadas: buscar la ultima", "100", (degenerate.search(100, c), str(c)));

    BST<std::uint32_t> order;
    std::uint32_t a9 = 0, a10 = 0, a200 = 0;
    parseIPv4("10.0.0.9", a9);
    parseIPv4("10.0.0.10", a10);
    parseIPv4("10.0.0.200", a200);
    order.insert(a200);
    order.insert(a10);
    order.insert(a9);
    std::vector<int> seen;
    order.inorder([&seen](std::uint32_t key, unsigned long long) { seen.push_back(static_cast<int>(key & 255)); });
    check("Inorden numerico (9, 10, 200)", "9 10 200", join(seen));

    std::cout << "\nVALIDACION DE IP, HORA Y MES\n";
    std::uint32_t n = 0;
    check("IP 0.0.0.0", "1", str(parseIPv4("0.0.0.0", n)));
    check("IP 255.255.255.255", "1", str(parseIPv4("255.255.255.255", n)));
    check("IP 255.255.255.255 como numero", "4294967295", str(n));
    check("IP 256.1.1.1", "0", str(parseIPv4("256.1.1.1", n)));
    check("IP 1.2.3 (3 octetos)", "0", str(parseIPv4("1.2.3", n)));
    check("IP 1.2.3.4.5 (5 octetos)", "0", str(parseIPv4("1.2.3.4.5", n)));
    check("IP 1..2.3 (octeto vacio)", "0", str(parseIPv4("1..2.3", n)));
    check("IP 1.2.3.a (letra)", "0", str(parseIPv4("1.2.3.a", n)));
    check("IP vacia", "0", str(parseIPv4("", n)));
    int s = 0;
    check("Hora 00:00:00", "1", str(validTime("00:00:00", s)));
    check("Hora 23:59:59", "1", str(validTime("23:59:59", s)));
    check("Hora 23:59:59 en segundos", "86399", str(s));
    check("Hora 24:00:00", "0", str(validTime("24:00:00", s)));
    check("Hora 12:60:00", "0", str(validTime("12:60:00", s)));
    check("Hora 1:00:00 (formato corto)", "0", str(validTime("1:00:00", s)));
    check("Mes Jan", "1", str(monthNumber("Jan")));
    check("Mes Dec", "12", str(monthNumber("Dec")));
    check("Mes inexistente Foo", "0", str(monthNumber("Foo")));

    std::cout << "\nLECTURA DE FECHAS Y TIPOS (JSON de prueba)\n";
    const char* fixture = "tests_fixture.json";
    {
        std::ofstream out(fixture);
        out << "["
            << "{\"month\":\"Feb\",\"day\":29,\"year\":2024,\"time\":\"23:59:59\",\"ip\":\"10.0.0.1\",\"message\":\"bisiesto\"},"
            << "{\"month\":\"Feb\",\"day\":29,\"year\":2023,\"time\":\"12:00:00\",\"ip\":\"10.0.0.2\",\"message\":\"no bisiesto\"},"
            << "{\"month\":\"Feb\",\"day\":29,\"year\":1900,\"time\":\"12:00:00\",\"ip\":\"10.0.0.3\",\"message\":\"1900\"},"
            << "{\"month\":\"Feb\",\"day\":29,\"year\":2000,\"time\":\"12:00:00\",\"ip\":\"10.0.0.4\",\"message\":\"2000\"},"
            << "{\"month\":\"Apr\",\"day\":31,\"year\":2024,\"time\":\"12:00:00\",\"ip\":\"10.0.0.5\",\"message\":\"abril 31\"},"
            << "{\"month\":\"Jan\",\"day\":0,\"year\":2024,\"time\":\"12:00:00\",\"ip\":\"10.0.0.6\",\"message\":\"dia 0\"},"
            << "{\"month\":\"Jan\",\"day\":\"1\",\"year\":2024,\"time\":\"00:00:00\",\"ip\":\"10.0.0.7\",\"message\":\"dia texto\"},"
            << "{\"month\":\"Jan\",\"day\":1,\"year\":2024,\"time\":\"00:00:00\",\"message\":\"sin ip\"},"
            << "{\"month\":\"Jan\",\"day\":1,\"year\":2024,\"time\":\"00:00:00\",\"ip\":\"10.0.0.8\",\"message\":\"   \"}"
            << "]";
    }
    BST<std::uint32_t> tree;
    const ReadReport rep = readLog(fixture, tree);
    std::remove(fixture);
    check("Leidos", "9", str(rep.read));
    check("Validos (2024 bisiesto y 2000)", "2", str(rep.records.size()));
    check("Invalidos", "7", str(rep.invalid.size()));
    check("BST solo guarda IPs de registros validos", "2", str(tree.size()));
    check("Registro valido: dia", "29", str(rep.records[0].day));
    check("Registro valido: ip", "10.0.0.1", rep.records[0].ip);
    const std::string reasons[] = {
        "", "dia imposible", "dia imposible", "", "dia imposible", "dia imposible", "tipos", "falta ip", "message vacio"
    };
    std::vector<std::string> got(9, "");
    for (std::size_t i = 0; i < rep.invalid.size(); ++i) {
        const std::string& r = rep.invalid[i].reason;
        std::string tag = r.find("imposible") != std::string::npos ? "dia imposible"
                        : r.find("deben ser texto") != std::string::npos ? "tipos"
                        : r.find("falta campo 'ip'") != std::string::npos ? "falta ip"
                        : r.find("vacio") != std::string::npos ? "message vacio" : r;
        got[rep.invalid[i].position - 1] = tag;
    }
    const char* labels[] = {"29 feb 2024", "29 feb 2023", "29 feb 1900", "29 feb 2000", "31 abril", "dia 0", "day como texto", "falta campo ip", "message solo espacios"};
    for (int i = 0; i < 9; ++i) check(std::string("Registro ") + str(i + 1) + ": " + labels[i], reasons[i], got[i]);

    try {
        BST<std::uint32_t> other;
        readLog("no_existe.json", other);
        check("Archivo inexistente", "excepcion", "sin error");
    } catch (const std::exception&) {
        check("Archivo inexistente", "excepcion", "excepcion");
    }

    std::cout << "\nResultado: " << passed << " de " << total << " casos correctos.\n";
    return passed == total ? 0 : 1;
}