#include "texture.h"
#include <GL/freeglut.h>
#include <FreeImage.h>
#include <iostream>

/**
 * @brief Constructs a Texture object with a specified name.
 *
 * Initializes the texture with default values for file path, dimensions, and texture ID.
 *
 * @param name The name of the texture.
 */
Texture::Texture(const std::string& name)
    : Object(name), filePath(""), width(0), height(0), textureId(0) {
}

/**
 * @brief Destructor for the Texture class.
 *
 * Deletes the OpenGL texture if it was created.
 */
Texture::~Texture() {
    if (textureId) {
        glDeleteTextures(1, &textureId);
    }
}

/**
 * @brief Loads a texture from a file.
 *
 * This method loads the texture data using the FreeImage library and creates
 * OpenGL mipmaps for efficient rendering.
 *
 * @param filePath The path to the texture file.
 * @return `true` if the texture was successfully loaded, `false` otherwise.
 */
bool Texture::load(const std::string& filePath) {
    if (textureId) {
        glDeleteTextures(1, &textureId);
    }

    glGenTextures(1, &textureId);
    glBindTexture(GL_TEXTURE_2D, textureId);

    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    // Load image using FreeImage
    FIBITMAP* bitmap = FreeImage_Load(FreeImage_GetFileType(filePath.c_str(), 0), filePath.c_str());
    if (!bitmap) {
        std::cerr << "Failed to load texture: " << filePath << std::endl;
        return false;
    }

    FreeImage_FlipVertical(bitmap); // Flip vertically to match OpenGL's coordinate system

    // Handle different bit depths
    if (FreeImage_GetBPP(bitmap) == 32) {
        gluBuild2DMipmaps(GL_TEXTURE_2D, GL_RGBA,
                          FreeImage_GetWidth(bitmap), FreeImage_GetHeight(bitmap),
                          GL_BGRA_EXT, GL_UNSIGNED_BYTE,
                          FreeImage_GetBits(bitmap));
    } else if (FreeImage_GetBPP(bitmap) == 24) {
        gluBuild2DMipmaps(GL_TEXTURE_2D, GL_RGB,
                          FreeImage_GetWidth(bitmap), FreeImage_GetHeight(bitmap),
                          GL_BGR_EXT, GL_UNSIGNED_BYTE,
                          FreeImage_GetBits(bitmap));
    } else {
        std::cerr << "Unsupported texture format in: " << filePath << std::endl;
        FreeImage_Unload(bitmap);
        return false;
    }

    // Store texture dimensions
    width = FreeImage_GetWidth(bitmap);
    height = FreeImage_GetHeight(bitmap);

    FreeImage_Unload(bitmap);

    return true;
}

/**
 * @brief Applies the texture in the rendering context.
 *
 * This method binds the texture and sets its wrapping and filtering parameters.
 */
void Texture::apply() {
    glBindTexture(GL_TEXTURE_2D, textureId);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
}
