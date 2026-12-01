#pragma once

#include <string>

#include "Distortion/Assets/TextureAsset.h"

class TextureLoader
{
public:
	static TextureAsset Load(const std::string& path);
};
