// Day05.cpp 

#include <iostream>
#include <map>
#include <functional>
#include <string>
#include <set>
#include <numeric>
#include <sstream>


long long static pushingNum(long long x, int num) {
    if (x == 0)
        return num;
    std::string strx = std::to_string(x);
    strx.append(std::to_string(num));
    return std::stoll(strx);
}

long long static change(long long x, int from, int to) {
    auto str_x = std::to_string(x);
    char digit_from = from + '0';
    char digit_to = to + '0';
    for (size_t i = 0; i < str_x.size(); ++i) {
        if (str_x.at(i) == digit_from)
            str_x.at(i) = digit_to;
    }
    return std::stoll(str_x);
}

long long static convertToOct(long long x) {
    std::ostringstream stream;
    stream << std::oct << x;
    return std::stoll(stream.str());
}

// [*9] [0->3] [/3] [*5] [5] [oct] [1->9] [9] [bksp]
static std::map<std::string, std::function<long long(long long)>> operations = {
    { "[*9]",     [](long long x) { return x * 9; } },
    { "[0->3]", [](long long x) { return change(x, 0, 3); } },
    { "[/3]", [](long long x) { return std::floor(x / 3); } },
    { "[*5]", [](long long x) { return x * 5; } },
    { "[5]", [](long long x) { return pushingNum(x, 5); } },
    { "[oct]", [](long long x) { return convertToOct(x); } },
    { "[1->9]", [](long long x) { return change(x, 1, 9); } },
    { "[9]", [](long long x) { return pushingNum(x, 9); } },
    { "[bksp]", [](long long x) { return x / 10; } }
};

// [9] [*9] [/2] [1->9] 
//static std::map<std::string, std::function<int(int)>> operations = {
//    { "[*9]",     [](int x) { return x * 9; } },
//    { "[/2]", [](int x) { return std::floor(x / 2); } },
//    { "[9]", [](int x) { return pushingNum(x, 9); } },
//    { "[oct]", [](int x) { return convertToOct(x); } },
//    { "[1->9]", [](int x) { return change(x, 1, 9); } },
//    { "[bksp]", [](int x) { return x / 10; } }
//};


int64_t SolutionPart2()
{
    using Operation = std::pair<std::string, std::function<long long(long long)>>;

    std::vector<Operation> operationList;
    for (const auto& operation : operations) {
        operationList.push_back(operation);
    }
    struct State {
        std::vector<size_t> sequence;
        long long value;
    };

    std::set<long long> results;
    std::vector<State> currentStates{ { {}, 0 } };

    for (int length = 1; length <= 15; ++length) {
        std::vector<State> nextStates;

        for (const auto& state : currentStates) {
            for (size_t i = 0; i < operationList.size(); ++i) {
                const auto& [name, operation] = operationList[i];

                long long value = operation(state.value);

                // Do not retain zero results, matching the original code.
                if (value == 0 || std::to_string(value).length() > 4
                    || results.find(value) != results.end()) {
                    continue;
                }

                State nextState = state;
                nextState.sequence.push_back(i);
                nextState.value = value;

                results.insert(value);
                nextStates.push_back(nextState);

                //std::cout << value << " : ";
                //for (size_t index : nextState.sequence) {
                //    std::cout << operationList[index].first;
                //}
                //std::cout << '\n';
            }
        }

        currentStates = std::move(nextStates);
    }

    return std::accumulate(results.begin(), results.end(), 0LL);
}


long long static SolutionPart1() {

    std::set<long long> results{};
    std::map<std::string, std::function<long long(long long)>> firstSubOperation{};
    std::map<std::string, std::function<long long(long long)>> secondSubOperation{};
    // take 1 operation
    for (auto const& operation : operations) {
        auto res = operation.second(0);
        if(res != 0) {
            results.emplace(res);
            firstSubOperation.emplace(operation);
            //std::cout << res << " : " << operation.first << "\n";
        }
    }
    // take every possible 2 operations
    for(size_t i = 0; i < firstSubOperation.size(); ++i) {
        for(size_t j = 0; j < operations.size(); ++j) {
            auto first = std::next(firstSubOperation.begin(), i);
            auto second = std::next(operations.begin(), j);
            auto res = first->second(0);
            res = second->second(res);
            if (res != 0){
                results.emplace(res);
                secondSubOperation.emplace(second->first, second->second);
                //std::cout << res << " : " << first->first << second->first << "\n";
            }
        }
    }

    for (size_t i = 0; i < firstSubOperation.size(); ++i) {
        for (size_t j = 0; j < secondSubOperation.size(); ++j) {
            for (size_t k = 0; k < operations.size(); ++k) {
                auto first = std::next(firstSubOperation.begin(), i);
                auto second = std::next(secondSubOperation.begin(), j);
                auto third = std::next(operations.begin(), k);

                auto res = first->second(0);
                res = second->second(res);
                res = third->second(res);
                if (res != 0) {
                    results.emplace(res);
                    //std::cout << res << " : " << first->first << second->first << third->first << "\n";
                }
            }
        }
    }

    
    return std::accumulate(results.begin(), results.end(), 0);

}


int main()
{
    auto result1 = SolutionPart1();
    auto result2 = SolutionPart2();

    std::cout << "Solution Part 1 : " << result1 << "\n";
    std::cout << "Solution Part 2 : " << result2 << "\n";
}
