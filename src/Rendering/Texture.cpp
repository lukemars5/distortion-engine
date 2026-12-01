#include "Distortion/Rendering/Texture.h"

#include <stdexcept>

#include <glad/gl.h>

Texture::Texture(const TextureAsset& asset) : m_width(asset.width), m_height(asset.height)
{
	if (asset.data.empty() || m_width <= 0 || m_height <= 0)
	{
		throw std::runtime_error("Invalid TextureAsset");
	}

	GLenum format;

	switch (asset.channels)
	{
		case 1:
			format = GL_RED;
			break;
		case 3:
			format = GL_RGB;
			break;
		case 4:
			format = GL_RGBA;
			break;
		default:
			throw std::runtime_error("Unsupported texture format");
	}

	glGenTextures(1, &m_id);
	glBindTexture(GL_TEXTURE_2D, m_id);

	glTexImage2D(GL_TEXTURE_2D, 0, format, m_width, m_height, 0, format, GL_UNSIGNED_BYTE, asset.data.data());

	glGenerateMipmap(GL_TEXTURE_2D);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	glBindTexture(GL_TEXTURE_2D, 0);
}

Texture::Texture(Texture&& other) noexcept : m_id(std::exchange(other.m_id, 0)), m_width(std::exchange(other.m_width, 0)), m_height(std::exchange(other.m_height, 0)) {}

Texture& Texture::operator=(Texture&& other) noexcept
{
	if (this != &other)
	{
		if (m_id != 0)
		{
			glDeleteTextures(1, &m_id);
		}

		m_id = std::exchange(other.m_id, 0);
		m_width = std::exchange(other.m_width, 0);
		m_height = std::exchange(other.m_height, 0);
	}

	return *this;
}

Texture::~Texture()
{
	if (m_id != 0)
	{
		glDeleteTextures(1, &m_id);
	}
}

void Texture::Bind(const unsigned int slot) const
{
	glActiveTexture(GL_TEXTURE0 + slot);
	glBindTexture(GL_TEXTURE_2D, m_id);
}

void Texture::Unbind()
{
	glBindTexture(GL_TEXTURE_2D, 0);
}

unsigned int Texture::GetID() const
{
	return m_id;
}
