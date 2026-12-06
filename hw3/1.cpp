//моя функция - подсчет количества записей в журнале count()

#include<iostream>
#include<string>
#include<exception>
#include<vector>

class BaseError : public std::exception {
	std::string text;
public:
	explicit BaseError(std::string message) : text(message) {}

	const char* what() const noexcept override {
		return text.c_str();
	}
};

class ParseError : public BaseError {
public:
	using BaseError::BaseError;
};

class StateError : public BaseError {
public:
	using BaseError::BaseError;
};

class RangeError : public BaseError {
public:
	using BaseError::BaseError;
};

struct Write {
	int id;
	int score;
};

class Zhurn {
	std::vector<Write> array;
public:
	void add(int id, int score) {
		if (score < 0 || score > 10) {
			throw RangeError("score out of range");
		}
		array.push_back(Write{ id, score });
	}

	void undo() {
		if (array.empty()) {
			throw StateError("nothing to undo");
		}
		array.pop_back();
	}

	void list() {
		if (array.empty()) {
			std::cout << "(empty)" << "\n";
		}
		else {
			for (std::size_t i = 0; i < array.size(); ++i) {
				if (i > 0) {
					std::cout << " ";
				}
				std::cout << array[i].id << ":" << array[i].score;
			}
			std::cout << "\n";
		}
	}

	void count() {
		if (array.empty()) {
			throw StateError("nothing to count");
		}
		std::cout << array.size() << "\n";
	}
};

int main() {
	Zhurn journ;
	std::string cmd;
	while (std::cin >> cmd) {
		try {
			if (cmd == "stop") {
				break;
			}
			else if (cmd == "add") {
				int id = 0;
				int score = 0;
				std::cin >> id >> score;
				journ.add(id, score);
			}
			else if (cmd == "undo") {
				journ.undo();
			}
			else if (cmd == "list") {
				journ.list();
			}
			else if (cmd == "count") {
				journ.count();
			}
			else {
				throw ParseError("unknown command");
			}
		}
		catch (const BaseError& e) {
			std::cout << "error: " << e.what() << "\n";
		}
	}
}

