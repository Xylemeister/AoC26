

#include <string>
#include <algorithm>
#include <iostream>
#include <vector>


class Instruction {
public:
    virtual void eval(std::string&) = 0;
    virtual ~Instruction() = default;
};

class Appends : public Instruction {
public:
    Appends(char _ap) : ap(_ap) {}

    void eval(std::string& display) override {
        if (display.size() == 1 && display[0] == '0') {
            display[0] = ap;
        } else {
            display.push_back(ap);
        }
    }

    char ap;
};

class Multiply : public Instruction {
public:
    Multiply(char _ap) : ap(_ap) {}

    void eval(std::string& display) override {
        int curr = std::stoi(display);
        int time = ap - '0';

        curr *= time;
        display = std::to_string(curr);
    }

    char ap;
};

class Divide : public Instruction {
public:
    Divide(char _ap) : ap(_ap) {}

    void eval(std::string& display) override {
        int curr = std::stoi(display);
        int time = ap - '0';

        curr /= time;
        display = std::to_string(curr);
    }

    char ap;
};

class Transform : public Instruction {
public:
    Transform(char _from, char _to) : to(_to), from(_from) {}

    void eval(std::string& display) override {
        for (int i = 0; i < display.size(); i++) {
            if (display[i] == from) {
                display[i] = to;
            }
        }
    }

    char from;
    char to;
};

class Oct : public Instruction {
public:
    void eval(std::string& display) override {
        std::string res = "";

        for (int curr = std::stoi(display); curr > 0; curr /= 8) {
            res.push_back((curr % 8) + '0');
        }

        std::reverse(res.begin(), res.end());
        if (res == "") return;
        display = res;
    }
};

class BackSpace : public Instruction {
public:
    void eval(std::string& display) override {
        if (display.size() == 1) {
            display = "0";
        } else {
            display.pop_back();
        }
    }
};

struct State {
    Instruction* inst;
    std::string display = "0";

    State(Instruction* _inst, std::string _display)
        : inst(_inst), display(_display){}
};

#include <unordered_set>
#include <stack>
#include<set>

int solve(std::vector<Instruction*>& avail) {
    int cum = 0;

    std::unordered_set<int> seen;
    std::stack<State> s;

    // s.push(State(avail[0], "0", 0));
    for (int i = 0; i < avail.size(); i++){
      s.push(State(avail[i], "0"));
    }

    while (!s.empty()) {
        auto top = s.top();
        s.pop();

        std::string display = top.display;

        top.inst->eval(display);

        if (display.size() > 4){
          continue;
        }

        int curr = std::stoi(display);

        if (!seen.count(curr)) {
            cum += curr;
        }
        else {
          continue;
        }
        seen.insert(curr);

        for (int i = 0; i < avail.size(); i++) {
            State newState(avail[i], display);
            s.push(newState);
        }
    }

    return cum;
}

int main() {
    std::vector<Instruction*> avail;

    avail.push_back(new Appends('1'));
    avail.push_back(new Multiply('6'));
    avail.push_back(new Appends('8'));
    avail.push_back(new Transform('0', '5'));
    avail.push_back(new Divide('3'));
    avail.push_back(new Oct());
    avail.push_back(new BackSpace());
    avail.push_back(new Transform('1', '9'));
    avail.push_back(new Multiply('7'));
    
    // avail.push_back(new Appends('9'));
    // avail.push_back(new Multiply('9'));
    // avail.push_back(new Divide('2'));
    // avail.push_back(new Transform('1', '9'));
    // avail.push_back(new Oct());
    // avail.push_back(new BackSpace());

    std::cout << solve(avail) << std::endl;

    // Release allocated memory
    for (Instruction* inst : avail) {
        delete inst;
    }

}
