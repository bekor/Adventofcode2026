// Day02.cpp 

#include <iostream>
#include "FileReader.h"

uint64_t SolvePart1(const std::string_view data, const std::string_view pattern)
{
	uint64_t distance = 0;
    int previousIndex = 0;
    for (const auto& c : data) {
		if(int index = pattern.find(c); index != std::string::npos) {
			auto currentDistance = index - previousIndex;
			if (currentDistance == 0) {
				currentDistance = pattern.size();
			}
			else if (currentDistance < 0) {
				currentDistance += pattern.size();
			}
			distance += currentDistance;
			previousIndex = index;
		}
    }

    return distance;
}

uint64_t SolvePart2(const std::string_view data, const std::string pattern)
{
	uint16_t* countsOfColors = new uint16_t[pattern.size()]();
	for (const auto& c : data) {
		switch (c)
		{
		case 'r':
			countsOfColors[0]++;
			break;
		case 'o':
			countsOfColors[1]++;
			break;
		case 'y':
			countsOfColors[2]++;
			break;
		case 'g':
			countsOfColors[3]++;
			break;
		case 'b':
			countsOfColors[4]++;
			break;
		case 'v':
			countsOfColors[5]++;
			break;
		default:
			break;
		}
	}

	int64_t result = 1;
	int currentDistance = 5;
	int decrement = 1;
	int i = 0;
	for (int iteration = 0; iteration < pattern.size(); ++iteration) {
		if (countsOfColors[i] == 0) {
			currentDistance--;
		}
		else
		{
			result += currentDistance;
			result += (countsOfColors[i] - 1) * 6;
			currentDistance = 5;
		}
		i = pattern.size() - decrement;
		decrement++;
	}


	return result;
}

int main()
{
    Common::FileReader reader("input_2.txt");
	auto data = reader.ReadAsString();

    const char* pattern = "roygbv";

    uint64_t result1 = SolvePart1(data, pattern);
	uint64_t result2 = SolvePart2(data, pattern);
    std::cout << "Part 1 Result: " << result1 << std::endl;
    std::cout << "Part 2 Result: " << result2 << std::endl;

}

