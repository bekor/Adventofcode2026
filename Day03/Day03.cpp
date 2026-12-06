// Day03.cpp 

#include <iostream>
#include "FileReader.h"

struct Coord {
	size_t x;
	size_t y;
};


uint64_t calculateSquares(const std::vector<std::string>& lines){
	uint64_t count = 0;

	for (size_t row = 0; row < lines.size(); ++row) {
		auto line = lines.at(row);
		for (size_t col = 0; col < line.size();) {
			if (line.at(col) == '#') {
				if (col + 1 >= line.size()) {
					break;
				}
				auto innerCol = col;
				while (size_t nextHash = line.find('#', innerCol + 1)) {
					if (nextHash == std::string::npos) {
						break;
					}

					auto distance = nextHash - col;

					if (row + distance >= lines.size())
						break;
					// check bottom left
					if (lines.at(row + distance).at(col) == '#') {
						if (lines.at(row + distance).at(nextHash) == '#') {
							count++;
						}
					}
					innerCol = nextHash;
				}
			}
			col++;
		}
	}
	return count;
}

uint64_t calculateTiltedSquares(const std::vector<std::string>& lines) {
	uint64_t count = 0;
	size_t maxLen = lines.size();
	for (size_t row = 0; row < lines.size()-1; ++row) {
		auto line = lines.at(row);
		for (size_t col = 0; col < line.size(); col++) {
			if (line.at(col) == '#') {
				if (col + 1 >= line.size()) {
					break;
				}

				for (auto tot_len = maxLen - 1; tot_len > 0; --tot_len) {
					for (size_t i = 1, j = tot_len - 1; i < tot_len ; ++i, --j) {
						auto next_r = row + i;
						auto next_c = col + j;
						auto rew_r = next_r + j;
						auto rew_c = next_c - i;
						auto sm_r = row + j;
						auto sm_c = col - i;

						if (next_r >= maxLen || next_c >= maxLen
							|| rew_r >= maxLen || rew_c >= maxLen
							|| sm_r >= maxLen || sm_c >= maxLen)
							continue;

						if (lines.at(next_r).at(next_c) == '#') {
							if (lines.at(rew_r).at(rew_c) == '#') {
								if (lines.at(sm_r).at(sm_c) == '#') {
									count++;
								}
							}
						}
					}
				}
			}
		}
	}
	return count;
}


int main()
{
	Common::FileReader fileReader("input_3.txt");
	auto lines = fileReader.ReadAsStringArray();

	auto result1 = calculateSquares(lines);
	auto result2 = calculateTiltedSquares(lines);

    std::cout << "Solution 1: " << result1 << "\n";
	std::cout << "Solution 2: " << result1+result2 << "\n";
}
