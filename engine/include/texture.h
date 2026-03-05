#pragma once

#include "object.h"
#include <glm/glm.hpp>
#include <string>
#include <memory>
#include "engine_exports.h"

/**
 * @class Texture
 * @brief Represents a texture in the engine.
 *
 * The `Texture` class provides functionality for loading, applying, and managing textures
 * in the rendering pipeline. Textures are associated with materials and used to enhance
 * the appearance of 3D objects.
 *
 * This class inherits from `Object` to provide unique identification and naming capabilities.
 *
 * @authors
 * Luca Del Curto, Mattia Christen, Pierpaolo Casati
 */
class ENG_API Texture : public Object {
public:
   /**
    * @brief Constructs a Texture with a specified name.
    *
    * @param name The name of the texture.
    */
   Texture(const std::string& name);

   /**
    * @brief Destructor for the Texture class.
    */
   ~Texture();

   /**
    * @brief Loads a texture from a file.
    *
    * This method loads the texture data from the specified file and initializes
    * the texture in the rendering context.
    *
    * @param filePath The path to the texture file.
    * @return True if the texture was successfully loaded, false otherwise.
    */
   bool load(const std::string& filePath);

   /**
    * @brief Applies the texture in the rendering context.
    *
    * This method binds the texture for use in subsequent rendering operations.
    */
   void apply();

   /**
    * @brief Retrieves the width of the texture.
    *
    * @return The width of the texture in pixels.
    */
   inline int getWidth() const { return width; }

   /**
    * @brief Retrieves the height of the texture.
    *
    * @return The height of the texture in pixels.
    */
   inline int getHeight() const { return height; }

   /**
    * @brief Retrieves the OpenGL texture ID.
    *
    * @return The unique OpenGL texture ID.
    */
   inline unsigned int getTextureId() const { return textureId; }

   /**
    * @brief Sets the dimensions of the texture.
    *
    * This method updates the width and height of the texture.
    *
    * @param w The new width of the texture in pixels.
    * @param h The new height of the texture in pixels.
    */
   inline void setSize(int w, int h) { width = w; height = h; }

private:
   std::string filePath; /**< The file path of the texture. */
   int width; /**< The width of the texture in pixels. */
   int height; /**< The height of the texture in pixels. */
   unsigned int textureId; /**< The OpenGL texture ID. */
};
