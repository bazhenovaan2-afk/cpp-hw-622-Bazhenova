// собств команда sort_course сортирует заявки по возрастанию номера курса через лямбду
#include <algorithm>
#include <functional>
#include <iostream>
#include <vector>

struct Req {
    int id;
    int c;
    int p;
};

struct IsC {
    int x;
    bool operator()(const Req& r) const {
        return r.c == x;
    }
};

void run_pred(std::vector<Req>& v, std::function<bool(const Req&)> f) {
    std::vector<Req> res;
    for (int i = 0; i < (int)v.size(); ++i) {
        if (f(v[i])) {
            res.push_back(v[i]);
        }
    }
    v = res;
}

int main() {
    std::vector<Req> v;
    std::string cmd;
    while (std::cin >> cmd) {
        if (cmd == "quit") {
            break;
        }
        else if (cmd == "add") {
            int id, c, p;
            if (std::cin >> id >> c >> p) {
                v.push_back({ id, c, p });
            }
            else {
                std::cout << "error\n";
            }
        }
        else if (cmd == "print") {
            if (v.empty()) {
                std::cout << "(empty)\n";
            }
            else {
                for (int i = 0; i < (int)v.size(); ++i) {
                    if (i > 0) std::cout << " ";
                    std::cout << v[i].id << ":" << v[i].c << ":" << v[i].p;
                }
                std::cout << "\n";
            }
        }
        else if (cmd == "filter_course") {
            int x;
            if (std::cin >> x) {
                run_pred(v, IsC{ x });
            }
            else {
                std::cout << "error\n";
            }
        }
        else if (cmd == "sort_priority") {
            auto cmp = [](const Req& a, const Req& b) {
                return a.p > b.p;
                };
            std::sort(v.begin(), v.end(), cmp);
        }
        else if (cmd == "sort_course") {
            int dir = 1;
            auto sc = [dir](const Req& a, const Req& b) {
                return dir * a.c < dir * b.c;
                };
            std::sort(v.begin(), v.end(), sc);
        }
        else {
            std::cout << "error\n";
        }
    }
}