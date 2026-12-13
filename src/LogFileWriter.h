#pragma once
#include <fstream>
#include <string>

class LogFileWriter {
public:
	bool write(const std::string& path, const std::string& text) const {
		std::ofstream out(path, std::ios::app);
		if (!out)
			return false;
		out << text;
		out.close();
		return bool(out);
	}
};
