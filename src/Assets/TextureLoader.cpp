#include "Distortion/Assets/TextureLoader.h"

#include <stdexcept>

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

TextureAsset TextureLoader::Load(const std::string& path)
{
	TextureAsset texture;

	int width{};
	int height{};
	int channels{};

	stbi_set_flip_vertically_on_load(true);

	unsigned char* data{ stbi_load(path.c_str(), &width, &height, &channels, 0) };

	if (!data)
	{
		throw std::runtime_error("Failed to load texture: " + path);
	}

	texture.width = width;
	texture.height = height;
	texture.channels = channels;
	texture.name = path.substr(path.find_last_of("/\\") + 1);
	texture.path = path;

	const size_t dataSize{ static_cast<std::size_t>(width) * static_cast<std::size_t>(height) * static_cast<std::size_t>(channels) };

	texture.data.assign(data, data + dataSize);

	stbi_image_free(data);

	return texture;
}
