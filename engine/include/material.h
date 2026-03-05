/**
 * @file material.h
 * @brief Defines the Material class for managing material properties in the rendering engine.
 */

#pragma once

#include "object.h"
#include <memory>
#include "engine_exports.h"

class Texture;

/**
 * @class Material
 * @brief Represents the material properties of a renderable object, including color, shininess, and textures.
 */
class ENG_API Material : public Object {
public:
   /**
    * @brief Default constructor.
    */
   Material();

   /**
    * @brief Parameterized constructor to initialize material properties.
    * @param name Name of the material.
    * @param emission Emissive color (RGBA).
    * @param ambient Ambient color (RGBA).
    * @param diffuse Diffuse color (RGBA).
    * @param specular Specular color (RGBA).
    * @param shininess Shininess factor for specular highlights.
    */
   Material(const std::string& name, const glm::vec4& emission, const glm::vec4& ambient,
      const glm::vec4& diffuse, const glm::vec4& specular, float shininess);

   /**
    * @brief Destructor.
    */
   ~Material() override = default;

   /**
    * @brief Copy constructor.
    */
   Material(const Material& other) = default;

   /**
    * @brief Move constructor.
    */
   Material(Material&& other) noexcept = default;

   /**
    * @brief Sets the emissive color of the material.
    * @param emission Emissive color (RGBA).
    */
   inline void setEmission(const glm::vec4& emission) { this->emission = emission; }

   /**
    * @brief Sets the ambient color of the material.
    * @param ambient Ambient color (RGBA).
    */
   inline void setAmbient(const glm::vec4& ambient) { this->ambient = ambient; }

   /**
    * @brief Sets the diffuse color of the material.
    * @param diffuse Diffuse color (RGBA).
    */
   inline void setDiffuse(const glm::vec4& diffuse) { this->diffuse = diffuse; }

   /**
    * @brief Sets the specular color of the material.
    * @param specular Specular color (RGBA).
    */
   inline void setSpecular(const glm::vec4& specular) { this->specular = specular; }

   /**
    * @brief Sets the shininess factor of the material.
    * @param shininess Shininess factor for specular highlights.
    */
   inline void setShininess(float shininess) { this->shininess = shininess; }

   /**
    * @brief Sets the texture of the material.
    * @param texture Shared pointer to the texture.
    */
   inline void setTexture(std::shared_ptr<Texture> texture) { this->texture = texture; }

   /**
    * @brief Sets the alpha value (transparency) of the material.
    * @param alpha Alpha value for transparency.
    */
   inline void setAlpha(float alpha) { diffuse.a = alpha; }

   /**
    * @brief Retrieves the emissive color of the material.
    * @return Emissive color (RGBA).
    */
   inline glm::vec4 getEmission() const { return emission; }

   /**
    * @brief Retrieves the ambient color of the material.
    * @return Ambient color (RGBA).
    */
   inline glm::vec4 getAmbient() const { return ambient; }

   /**
    * @brief Retrieves the diffuse color of the material.
    * @return Diffuse color (RGBA).
    */
   inline glm::vec4 getDiffuse() const { return diffuse; }

   /**
    * @brief Retrieves the specular color of the material.
    * @return Specular color (RGBA).
    */
   inline glm::vec4 getSpecular() const { return specular; }

   /**
    * @brief Retrieves the alpha value (transparency) of the material.
    * @return Alpha value for transparency.
    */
   inline float getAlpha() const { return diffuse.a; }

   /**
    * @brief Retrieves the shininess factor of the material.
    * @return Shininess factor for specular highlights.
    */
   inline float getShininess() const { return shininess; }

   /**
    * @brief Retrieves the texture of the material.
    * @return Shared pointer to the texture.
    */
   inline std::shared_ptr<Texture> getTexture() const { return texture; }

   /**
    * @brief Applies the material properties to the rendering pipeline.
    */
   void apply();

private:
   glm::vec4 emission;   /**< Emissive color (RGBA). */
   glm::vec4 ambient;    /**< Ambient color (RGBA). */
   glm::vec4 diffuse;    /**< Diffuse color (RGBA). */
   glm::vec4 specular;   /**< Specular color (RGBA). */
   float shininess;      /**< Shininess factor for specular highlights. */
   std::shared_ptr<Texture> texture;   /**< Texture associated with the material. */
};
