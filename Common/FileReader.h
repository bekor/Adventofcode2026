#pragma once
#include <string>
#include <vector>

namespace Common
{
	class FileReader
	{
	public:
		FileReader(std::string filepath) : _filepath(filepath) {}

		std::vector<uint16_t> ReadAsUInt16();
		std::string ReadAsString();
		std::vector<std::string> ReadAsStringArray();

	private:
		const std::string _filepath;
	};

}