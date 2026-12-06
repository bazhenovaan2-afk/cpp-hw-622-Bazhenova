// ресурс: слот принтера, своё расширение: метод rename() для смены имени занятого ресурса
// при исключении вызывается Guard(), поэтому released печатается до catch и счётчик занятых снова становится 0
#include <iostream>
#include <string>

class Guard {
    std::string nm;
    bool ok = false;

public:
    static int busy;

    explicit Guard(const std::string& s) : nm(s) {
        ok = true;
        ++busy;
        std::cout << "acquired " << nm << "\n";
    }

    Guard(const Guard&) = delete;
    Guard& operator=(const Guard&) = delete;

    void use() const {
        if (ok) {
            std::cout << "using " << nm << "\n";
        }
    }

    void rename(const std::string& s) {
        if (ok) {
            nm = s;
        }
    }

    ~Guard() {
        if (ok) {
            ok = false;
            --busy;
            std::cout << "released " << nm << "\n";
        }
    }
};

int Guard::busy = 0;

int main() {
    try {
        {
            Guard g("lab-printer");
            g.use();
            g.rename("lab-printer-2");
            g.use();
        }
        std::cout << (Guard::busy == 0 ? "free" : "busy") << "\n";

        {
            Guard g("lab-printer");
            g.use();
            throw "simulated failure";
        }
    }
    catch (const char* msg) {
        std::cout << "error: " << msg << "\n";
    }
    std::cout << (Guard::busy == 0 ? "free" : "busy") << "\n";
}
