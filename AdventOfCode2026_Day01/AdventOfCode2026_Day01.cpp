// AdventOfCode2026_Day01.cpp

#include <iostream>
#include "FileReader.h"
#include <vector>
#include <algorithm>
#include <numeric>
#include <map>
#include <set>
using vmap = std::vector<std::pair<uint16_t, uint16_t>>;

vmap sortItemsByValue(const std::vector<uint16_t>& data) {
	std::vector<std::pair<uint16_t, uint16_t>> counts;
	std::set<uint16_t> inCounts;

	for (size_t i = 0; i < data.size(); ++i)
	{
		if (inCounts.find(data[i]) == inCounts.end()) {
			inCounts.insert(data[i]);
			counts.push_back(std::make_pair(data[i], 1));
			continue;
		}

		size_t nidx = 0;
		for (; nidx < counts.size(); ++nidx)
		{
			if (counts[nidx].first == data[i])
			{
				counts[nidx].second++;
				break;
			}
		}
	}
	std::sort(counts.begin(), counts.end(), [](const std::pair<uint16_t, uint16_t>& a, const std::pair<uint16_t, uint16_t>& b) {
		return a.second > b.second;
		});
	return counts;
}

uint64_t SolvePart1(const vmap& data)
{
	int c = 0;
	uint64_t result = 1;
	for (const auto& pair : data)
	{
		if (c < 3) {
			c++;
			result *= pair.first;
		}
		else
			break;
	}
	return result;
}

uint64_t SolvePart2(const vmap& data)
{
	int c = 0;
	uint64_t result = 1;
	for (auto pair = data.rbegin(); pair != data.rend(); ++pair)
	{
		if (c < 3) {
			c++;
			result *= pair->first;
		}
		else
			break;
	}
	return result;
}

int main()
{
    Common::FileReader reader("input_1.txt");
    auto data = reader.ReadAsUInt16();
	auto sortedData = sortItemsByValue(data);
    auto solution_part1 = SolvePart1(sortedData);
    auto solution_part2 = SolvePart2(sortedData);

    std::cout << "Solution Part 1: " << solution_part1 << '\n';
    std::cout << "Solution Part 2: " << solution_part2 << '\n';
}

