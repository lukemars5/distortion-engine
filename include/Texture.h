#pragma once

#include "TextureAsset.h"

class Texture
{
public:
	explicit Texture(const TextureAsset& asset);
	Texture(Texture&& other) noexcept;
	Texture& operator=(Texture&& other) noexcept;

	Texture(const Texture&) = delete;
	Texture& operator=(const Texture&) = delete;

	~Texture();

	void Bind(unsigned int slot = 0) const;
	static void Unbind();

	unsigned int GetID() const;

private:
	unsigned int m_id{};
	int m_width{};
	int m_height{};
};
