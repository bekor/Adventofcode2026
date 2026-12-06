// Day04.cpp 

#include <iostream>
#include "FileReader.h"
#include <algorithm>
#include <numeric>

bool checkSamecolorOrCheckMark(std::string line) {
    auto count_qmark = std::ranges::count(line, '?');
    if (count_qmark >= line.size() - 1)
        return true;
    std::string colors = "roygbv";
    for (auto const& c : colors) {
        auto count = std::ranges::count(line, c);
        if (count + count_qmark == line.size())
            return true;
    }

    return false;
}

uint64_t repetitionInString(std::string line) {
    if (checkSamecolorOrCheckMark(line))
        return 1;

    // slicing up
    for (size_t slice_length = 2; slice_length < line.size(); ++slice_length) {
        std::vector<std::string> substrs(slice_length, "");
        for (size_t idx = 0; idx < line.size(); ++idx) {
            auto pos = idx % slice_length;
            substrs.at(pos).push_back(line.at(idx));
        }
        bool allmetch = true;
        for (const auto& str : substrs) {
            if (!checkSamecolorOrCheckMark(str))
                allmetch = false;
        }
        if (allmetch)
            return slice_length;
    }
    return line.size();
}

uint64_t solutionPart1(const std::vector<std::string> & lines) {
    uint64_t counter = 0;

    for (auto const& line : lines) {
        counter += repetitionInString(line);
    }
    return counter;
}


int main()
{
    Common::FileReader reader("input_4.txt");
    auto lines = reader.ReadAsStringArray();
    auto mergeLines = std::accumulate(
        lines.begin(), lines.end(), std::string(""), [](std::string a, std::string b) {
            return a + b;
        });
	auto result2 = repetitionInString(mergeLines);

    auto result1 = solutionPart1(lines);
    std::cout << "Solution part 1: " << result1 << "\n";
    std::cout << "Solution part 2: " << result2 << "\n";
}