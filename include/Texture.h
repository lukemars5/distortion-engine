#pragma once

#include "TextureAsset.h"

class Texture
{
public:
	Texture(const Texture&) = delete;
	Texture& operator=(const Texture&) = delete;
	explicit Texture(const TextureAsset& asset);

	~Texture();

	void Bind(unsigned int slot = 0) const;
	void Unbind() const;

private:
	unsigned int m_id{};
	int m_width{};
	int m_height{};
};
