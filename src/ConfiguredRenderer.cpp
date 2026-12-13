#include "ConfiguredRenderer.h"
#include <fstream>
#include <sstream>
#include <utility>
#include <cctype>

bool ConfiguredRenderer::configure(const std::string& path) {
	std::ifstream in(path);
	symbols.clear();
	colors.clear();
	if (!in)
		return false;
	decltype(symbols) newSymbols;
	decltype(colors) newColors;
	const int firstColorCode = 30;
	const int lastColorCode = 37;
	const std::string allowedSymbols = "Z#.23PFES";
	const std::size_t fieldCount = 4;
	std::string line;
	while (std::getline(in, line)) {
		std::istringstream row(line);
		std::map<std::string, std::string> fields;
		std::string token;
		while (row >> token) {
			auto separator = token.find('=');
			if (separator == std::string::npos || separator == 0 || separator + 1 == token.size())
				return false;
			if (!fields.emplace(token.substr(0, separator), token.substr(separator + 1)).second)
				return false;
		}
		if (fields.empty()) continue;
		if (fields.size() != fieldCount || !fields.count("mode") || !fields.count("original") ||
			!fields.count("symbol") || !fields.count("color"))
			return false;
		int mode, color;
		std::istringstream modeInput(fields.at("mode")), colorInput(fields.at("color"));
		const std::string& original = fields.at("original");
		const std::string& replacement = fields.at("symbol");
		if (!(modeInput >> mode) || !modeInput.eof() || !(colorInput >> color) || !colorInput.eof() ||
			mode < static_cast<int>(ViewMode::Normal) || mode > static_cast<int>(ViewMode::Statuses) || original.size() != 1 ||
			allowedSymbols.find(original) == std::string::npos ||
			replacement.size() != 1 ||
			!std::isgraph(static_cast<unsigned char>(replacement[0])) ||
			(color != 0 && (color < firstColorCode || color > lastColorCode))) {
			return false;
		}
		auto key = std::make_pair(mode, original);
		if (!newSymbols.emplace(key, replacement).second)
			return false;
		newColors[key] = color == 0 ? "" : "\033[" + std::to_string(color) + "m";
	}
	if (in.bad() || !in.eof() || newSymbols.size() != allowedSymbols.size() * (static_cast<int>(ViewMode::Statuses) + 1))
		return false;
	symbols = std::move(newSymbols);
	colors = std::move(newColors);
	return true;
}
