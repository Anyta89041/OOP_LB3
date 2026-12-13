#pragma once
#include "Renderer.h"

class ConfiguredRenderer : public Renderer {
public:
	bool configure(const std::string& path);
};
