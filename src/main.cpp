#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include "AVL.h"

static bool isEightDigits(const std::string& s) {
    if (s.size() != 8) return false;
    for (char c : s) if (!(c >= '0' && c <= '9')) return false;
    return true;
}
static bool isAlphaSpace(const std::string& s) {
    if (s.empty()) return false;
    for (char c : s) if (!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || c==' ')) return false;
    return true;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    AVL tree;
    int Q;
    if (!(std::cin >> Q)) return 0;
    std::string dummy; std::getline(std::cin, dummy); // consume endline

    for (int qi = 0; qi < Q; ++qi) {
        std::string line;
        std::getline(std::cin, line);
        if (line.empty()) { std::cout << "unsuccessful\n"; continue; }

        // identify command word
        std::string cmd;
        {
            std::istringstream iss(line);
            iss >> cmd;
        }

        if (cmd == "insert") {
            // format: insert "Name With Spaces" 12345678
            auto q1 = line.find('"');
            auto q2 = (q1 == std::string::npos) ? std::string::npos : line.find('"', q1+1);
            if (q1 == std::string::npos || q2 == std::string::npos || q2 <= q1+1) {
                std::cout << "unsuccessful\n";
                continue;
            }
            std::string name = line.substr(q1+1, q2 - (q1+1));

            // rest after second quote
            std::string rest = line.substr(q2+1);
            std::istringstream iss(rest);
            std::string id;
            iss >> id;

            if (!isAlphaSpace(name) || !isEightDigits(id)) {
                std::cout << "unsuccessful\n";
                continue;
            }
            bool ok = tree.insert(name, id);
            std::cout << (ok ? "successful" : "unsuccessful") << "\n";
        }
        else if (cmd == "remove") {
            // format: remove 12345678
            std::istringstream iss(line.substr(6));
            std::string id; iss >> id;
            if (!isEightDigits(id)) {
                std::cout << "unsuccessful\n"; continue;
            }
            bool ok = tree.remove(id);
            std::cout << (ok ? "successful" : "unsuccessful") << "\n";
        }
        else if (cmd == "search") {
            // two forms: search 12345678  OR search "Name"
            std::string rest = line.substr(6);
            // trim leading space
            std::size_t p = rest.find_first_not_of(' ');
            if (p == std::string::npos) { std::cout << "unsuccessful\n"; continue; }
            if (rest[p] == '"') {
                auto q1 = rest.find('"', p);
                auto q2 = (q1 == std::string::npos) ? std::string::npos : rest.find('"', q1+1);
                if (q1 == std::string::npos || q2 == std::string::npos || q2 <= q1+1) {
                    std::cout << "unsuccessful\n"; continue;
                }
                std::string name = rest.substr(q1+1, q2 - (q1+1));
                if (!isAlphaSpace(name)) { std::cout << "unsuccessful\n"; continue; }
                std::vector<std::string> ids;
                tree.searchName(name, ids);
                if (ids.empty()) { std::cout << "unsuccessful\n"; }
                else {
                    for (std::size_t i = 0; i < ids.size(); ++i) {
                        if (i) std::cout << "\n";
                        std::cout << ids[i];
                    }
                    std::cout << "\n";
                }
            } else {
                std::istringstream iss(rest.substr(p));
                std::string id; iss >> id;
                if (!isEightDigits(id)) { std::cout << "unsuccessful\n"; continue; }
                std::string nm;
                if (tree.searchId(id, nm)) std::cout << nm << "\n";
                else std::cout << "unsuccessful\n";
            }
        }
        else if (cmd == "printInorder") {
            tree.printInorder(std::cout);
        }
        else if (cmd == "printPreorder") {
            tree.printPreorder(std::cout);
        }
        else if (cmd == "printPostorder") {
            tree.printPostorder(std::cout);
        }
        else if (cmd == "printLevelCount") {
            std::cout << tree.levelCount() << "\n";
        }
        else if (cmd == "removeInorder") {
            // format: removeInorder N
            std::istringstream iss(line.substr(std::string("removeInorder").size()));
            int n;
            if (!(iss >> n) || n < 0) { std::cout << "unsuccessful\n"; continue; }
            bool ok = tree.removeInorder(n);
            std::cout << (ok ? "successful" : "unsuccessful") << "\n";
        }
        else {
            // invalid command
            std::cout << "unsuccessful\n";
        }
    }
    return 0;
}
