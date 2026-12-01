#pragma once

#include <string>

#include "TextureAsset.h"

class TextureLoader
{
public:
	static TextureAsset Load(const std::string& path);
};
