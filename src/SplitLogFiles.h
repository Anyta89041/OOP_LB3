#pragma once
#include "LogCategory.h"
#include "LogFileWriter.h"

class SplitLogFiles {
private:
	LogFileWriter writer;
public:
	bool write(LogCategory category, const std::string& text) const {
		const bool error = category == LogCategory::ProgramError || category == LogCategory::GameError;
		return writer.write(error ? "errors.log" : "info.log", text);
	}
};
