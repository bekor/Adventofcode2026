#include "pch.h"
#include "FileReader.h"
#include <fstream>
#include <sstream>

namespace Common
{
	std::vector<uint16_t> FileReader::ReadAsUInt16()
	{
		std::vector<uint16_t> result;
		std::ifstream file(_filepath);
		if (!file.is_open())
		{
			throw std::runtime_error("Could not open file: " + _filepath);
		}
		uint16_t value;
		while (file >> value)
		{
			result.push_back(value);
		}
		return result;
	}

	std::string FileReader::ReadAsString()
	{
		std::ifstream file(_filepath);
		if (!file.is_open())
		{
			throw std::runtime_error("Could not open file: " + _filepath);
		}
		std::string content((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
		return content;
	}

	std::vector<std::string> FileReader::ReadAsStringArray()
	{
		std::ifstream file(_filepath);
		if (!file.is_open())
		{
			throw std::runtime_error("Could not open file: " + _filepath);
		}
		std::string content((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
		std::vector<std::string> lines;
		std::stringstream ss(content);
		std::string line;
		while (std::getline(ss, line))
		{
			lines.push_back(line);
		}
		return lines;
	}
}