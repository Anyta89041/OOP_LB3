#pragma once
#include "LogCategory.h"
#include "LogFileWriter.h"

class SingleLogFile {
private:
	LogFileWriter writer;
public:
	bool write(LogCategory, const std::string& text) const {
		return writer.write("game.log", text);
	}
};
