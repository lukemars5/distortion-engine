#pragma once
#include <string>
#include <vector>

struct MaterialTextureReference
{
	std::string name;
	std::string path;
};

struct MaterialAsset
{
	std::string name;
	std::vector<MaterialTextureReference> textures;
};
