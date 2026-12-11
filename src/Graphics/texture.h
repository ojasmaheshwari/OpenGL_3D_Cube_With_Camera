#ifndef TEXTURE_H
#define TEXTURE_H

#include <glad/glad.h>
#include <cstddef>

class Texture
{
public:
    Texture(const char* path, GLenum format, std::size_t index, bool flipVertical = false);
    ~Texture();

    Texture(Texture &&other) noexcept;
    Texture& operator=(Texture &&other) noexcept;

    Texture(Texture &other) = delete;
    Texture operator=(Texture &other) = delete;

    void bind();

private:
    unsigned int ID = 0;
    std::size_t index;
};

#endif // TEXTURE_H
