#ifndef TEXTURE_H
#define TEXTURE_H

#include <glad/glad.h>
#include <string>

class Texture
{
public:
    Texture(const char* path, GLenum format, const std::string &uniformName, bool flipVertical = false);
    ~Texture();

    Texture(Texture &&other) noexcept;
    Texture& operator=(Texture &&other) noexcept;

    Texture(Texture &other) = delete;
    Texture operator=(Texture &other) = delete;

    void bind();

    std::string getName() const;
    void setName(const std::string &name);

    unsigned int getIndex() const;

private:
    unsigned int ID = 0;
    unsigned int index;
    static unsigned int counter;
    std::string name;
};

#endif // TEXTURE_H
