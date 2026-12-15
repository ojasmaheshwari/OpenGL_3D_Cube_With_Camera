#include "texture.h"
#include <stb_image.h>
#include <stdexcept>

unsigned int Texture::counter = 0;

Texture::Texture(const char* path, GLenum format, const std::string &uniformName, bool flipVertical)
    :   name(uniformName)
{
    index = counter++;

    glGenTextures(1, &ID);
    glBindTexture(GL_TEXTURE_2D, ID);

    // Texture settings
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_MIRRORED_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_MIRRORED_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    stbi_set_flip_vertically_on_load(flipVertical);

    int width, height, nrChannels;
    unsigned char *data = stbi_load(path, &width, &height, &nrChannels, 0);

    if (!data) {
        throw std::runtime_error("[Texture] stbi_load failed");
    }

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, format, GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_2D);

    stbi_image_free(data);
}

Texture::~Texture()
{
    glDeleteTextures(1, &ID);
}

void Texture::bind()
{
    glActiveTexture(GL_TEXTURE0 + index);
    glBindTexture(GL_TEXTURE_2D, ID);
}

Texture::Texture(Texture &&other) noexcept
    :   ID(other.ID),
        index(other.index),
        name(other.name)
{
    other.ID = 0;
}

Texture& Texture::operator=(Texture &&other) noexcept
{
    if (this == &other) {
        return *this;
    }

    glDeleteTextures(1, &ID);

    ID = other.ID;
    index = other.index;
    name = other.name;

    other.ID = 0;

    return *this;
}

std::string Texture::getName() const
{
    return name;
}

void Texture::setName(const std::string &name)
{
    this->name = name;
}

unsigned int Texture::getIndex() const
{
    return index;
}