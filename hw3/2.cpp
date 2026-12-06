//ограничения: поддержка вывода через ostream<< и опреатор ==
//не полходит обычная структура без операторов типа struct P { int x; int y; } - как пример
//моя собственная команда flip(), меняющая местами два элемента, если они одного типа

#include<iostream>
#include<concepts>
#include<string>
#include<vector>

template <typename T>
concept CompAble = requires(std::ostream& os, const T & a, const T & b) {
	os << a;
	a == b;
};

template <typename A, typename B>
	requires CompAble<A>&& CompAble<B>
class MPair {
public:
	A first;
	B second;

	MPair(A f, B s) : first(f), second(s) {}

	bool operator==(const MPair& other) const {
		return first == other.first && second == other.second;
	}

	friend std::ostream& operator<<(std::ostream& os, const MPair& p) {
		return os << "(" << p.first << ", " << p.second << ")";
	}

	void flip() requires std::same_as<A, B> {
		A tmp = first;
		first = second;
		second = tmp;
	}
};

int main() {
    std::vector<MPair<std::string, int>> room;
    std::vector<MPair<int, std::string>> course;

    std::string cmd;
    while (std::cin >> cmd) {
        if (cmd == "quit") {
            break;
        }
        else if (cmd == "put") {
            std::string target;
            if (!(std::cin >> target)) {
                std::cout << "error\n";
                std::cin.clear();
                std::cin.ignore(1000000, '\n');
                continue;
            }
            if (target == "room") {
                std::string name;
                int aud = 0;
                if (!(std::cin >> name >> aud)) {
                    std::cout << "error\n";
                    std::cin.clear();
                    std::cin.ignore(1000000, '\n');
                    continue;
                }
                room.push_back(MPair<std::string, int>(name, aud));
            }
            else if (target == "course") {
                int num;
                std::string sub;
                if (!(std::cin >> num >> sub)) {
                    std::cout << "error\n";
                    std::cin.clear();
                    std::cin.ignore(1000000, '\n');
                    continue;
                }
                course.push_back(MPair<int, std::string>(num, sub));
            }
            else {
                std::cout << "error\n";
            }
        }
        else if (cmd == "print") {
            std::string target;
            if (!(std::cin >> target)) {
                std::cout << "error\n";
                std::cin.clear();
                std::cin.ignore(1000000, '\n');
                continue;
            }
            if (target == "room") {
                for (int i = 0; i < static_cast<int>(room.size()); ++i) {
                    if (i > 0) {
                        std::cout << " ";
                    }
                    std::cout << room[i];
                }
                std::cout << "\n";
            }
            else if (target == "course") {
                for (int i = 0; i < static_cast<int>(course.size()); ++i) {
                    if (i > 0) {
                        std::cout << " ";
                    }
                    std::cout << course[i];
                }
                std::cout << "\n";
            }
            else {
                std::cout << "error\n";
            }
        }
        else if (cmd == "find") {
            std::string target;
            if (!(std::cin >> target)) {
                std::cout << "error\n";
                std::cin.clear();
                std::cin.ignore(1000000, '\n');
                continue;
            }
            if (target == "room") {
                std::string key;
                if (!(std::cin >> key)) {
                    std::cout << "error\n";
                    std::cin.clear();
                    std::cin.ignore(1000000, '\n');
                    continue;
                }
                bool found = false;
                for (int i = 0; i < static_cast<int>(room.size()); ++i) {
                    if (room[i].first == key) {
                        std::cout << room[i] << "\n";
                        found = true;
                        break;
                    }
                }
                if (!found) {
                    std::cout << "error\n";
                }
            }
            else if (target == "course") {
                int key = 0;
                if (!(std::cin >> key)) {
                    std::cout << "error\n";
                    std::cin.clear();
                    std::cin.ignore(1000000, '\n');
                    continue;
                }
                bool found = false;
                for (int i = 0; i < static_cast<int>(course.size()); ++i) {
                    if (course[i].first == key) {
                        std::cout << course[i] << "\n";
                        found = true;
                        break;
                    }
                }
                if (!found) {
                    std::cout << "error\n";
                }
            }
            else {
                std::cout << "error\n";
            }
        }
        else if (cmd == "eq") {
            std::string target;
            int i = 0;
            int j = 0;
            if (!(std::cin >> target >> i >> j)) {
                std::cout << "error\n";
                std::cin.clear();
                std::cin.ignore(1000000, '\n');
                continue;
            }

            auto check = [](const auto& vec, int a, int b) {
                int n = static_cast<int>(vec.size());
                if (a < 0 || b < 0 || a >= n || b >= n) {
                    std::cout << "error\n";
                    return;
                }
                if (vec[a] == vec[b]) {
                    std::cout << "equal\n";
                }
                else {
                    std::cout << "not equal\n";
                }
                };

            if (target == "room") {
                check(room, i, j);
            }
            else if (target == "course") {
                check(course, i, j);
            }
            else {
                std::cout << "error\n";
            }
        }
        else {
            std::cout << "error\n";
        }
    }
}


