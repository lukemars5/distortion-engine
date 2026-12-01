#pragma once

#include <string>
#include <vector>

struct TextureAsset
{
	int width{};
	int height{};
	int channels{};

	std::string name;
	std::string path;

	std::vector<unsigned char> data;
};
