//copy-and-swap в operator=(Draft o) через swap(*this, o)
//move-and-swap в operator=(Draft&& o) через Draft tmp(std::move(o)) и swap(*this, tmp)
//при move a a (this != &o ложно) ничего не ломается,  append после этого работает

#include <iostream>
#include <string>
#include <utility>
#include <map>

class Draft {
    char* d = nullptr;
    int sz = 0;
    int cap = 0;

    int slen(const char* s) {
        int n = 0;
        while (s && s[n] != '\0') ++n;
        return n;
    }

    void grow(int need) {
        if (need <= cap) return;
        int ncap = cap == 0 ? 16 : cap * 2;
        while (ncap < need) ncap *= 2;
        char* nd = new char[ncap];
        for (int i = 0; i < sz; ++i) nd[i] = d[i];
        nd[sz] = '\0';
        delete[] d;
        d = nd;
        cap = ncap;
    }

public:
    Draft() = default;

    Draft(const char* s) {
        if (!s) return;
        int len = slen(s);
        grow(len + 1);
        for (int i = 0; i <= len; ++i) d[i] = s[i];
        sz = len;
    }

    ~Draft() {
        delete[] d;
    }

    Draft(const Draft& o) {
        if (o.sz > 0 && o.d) {
            grow(o.sz + 1);
            for (int i = 0; i <= o.sz; ++i) d[i] = o.d[i];
            sz = o.sz;
        }
    }

    Draft& operator=(Draft o) {
        swap(*this, o);
        return *this;
    }

    Draft(Draft&& o) : d(o.d), sz(o.sz), cap(o.cap) {
        o.d = nullptr;
        o.sz = 0;
        o.cap = 0;
    }

    Draft& operator=(Draft&& o) {
        if (this != &o) {
            Draft tmp(std::move(o));
            swap(*this, tmp);
        }
        return *this;
    }

    friend void swap(Draft& a, Draft& b) {
        char* td = a.d; a.d = b.d; b.d = td;
        int ts = a.sz; a.sz = b.sz; b.sz = ts;
        int tc = a.cap; a.cap = b.cap; b.cap = tc;
    }

    void append(const char* s) {
        if (!s) return;
        int len = slen(s);
        grow(sz + len + 1);
        for (int i = 0; i <= len; ++i) d[sz + i] = s[i];
        sz += len;
    }

    void append(const std::string& s) {
        append(s.c_str());
    }

    void clear() {
        sz = 0;
        if (d) d[0] = '\0';
    }

    friend std::ostream& operator<<(std::ostream& os, const Draft& x) {
        if (!x.d || x.sz == 0) return os << "(empty)";
        return os << x.d;
    }
};

int main() {
    std::map<std::string, Draft> m;
    std::string cmd;
    while (std::cin >> cmd) {
        if (cmd == "quit") break;
        if (cmd == "new") {
            std::string name;
            if (std::cin >> name) m[name] = Draft();
        }
        else if (cmd == "append") {
            std::string name, txt;
            if (std::cin >> name >> txt) {
                auto it = m.find(name);
                if (it != m.end()) it->second.append(txt);
            }
        }
        else if (cmd == "copy") {
            std::string dst, src;
            if (std::cin >> dst >> src) {
                auto id = m.find(dst);
                auto is = m.find(src);
                if (id != m.end() && is != m.end()) id->second = is->second;
            }
        }
        else if (cmd == "move") {
            std::string dst, src;
            if (std::cin >> dst >> src) {
                auto id = m.find(dst);
                auto is = m.find(src);
                if (id != m.end() && is != m.end()) id->second = std::move(is->second);
            }
        }
        else if (cmd == "show") {
            std::string name;
            if (std::cin >> name) {
                auto it = m.find(name);
                if (it != m.end()) std::cout << it->second << "\n";
            }
        }
    }
}
