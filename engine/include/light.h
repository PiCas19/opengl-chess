#pragma once
#include "renderable.h"
#include "node.h"

#include <glm/gtc/type_ptr.hpp>
#include <string>
#include "engine_exports.h"

/**
 * @class Light
 * @brief Represents a light source in the scene graph.
 *
 * This class provides functionality for managing light properties, such as color, intensity,
 * and attenuation. It supports interaction with OpenGL light states.
 *
 * The Light class inherits from Node and Renderable, making it both a scene graph node and a renderable object.
 *
 * @authors
 * Luca Del Curto, Mattia Christen, Pierpaolo Casati
 */
class ENG_API Light : public Node, public Renderable {
public:
   /**
    * @brief Constructs a Light object with specified properties.
    *
    * @param name The name of the light.
    * @param lightNumber The OpenGL light number (e.g., GL_LIGHT0, GL_LIGHT1).
    * @param ambient The ambient color of the light as a 4D vector.
    * @param diffuse The diffuse color of the light as a 4D vector.
    * @param specular The specular color of the light as a 4D vector.
    */
   Light(const std::string& name, int lightNumber, const glm::vec4& ambient,
         const glm::vec4& diffuse, const glm::vec4& specular);

   /**
    * @brief Default virtual destructor.
    */
   ~Light() override;

   /**
    * @brief Move constructor (default).
    */
   Light(Light&&) noexcept = default;

   /**
    * @brief Move assignment operator (default).
    */
   Light& operator=(Light&&) noexcept = default;

   /**
    * @brief Retrieves the OpenGL light number.
    *
    * @return The OpenGL light number associated with this light.
    */
   int getLightNumber() const { return lightNumber; }

   /**
    * @brief Retrieves the ambient color of the light.
    *
    * The ambient color is scaled by the light's intensity.
    *
    * @return The ambient color as a 4D vector.
    */
   glm::vec4 getAmbient() const { return ambient * intensity; }

   /**
    * @brief Retrieves the diffuse color of the light.
    *
    * The diffuse color is scaled by the light's intensity.
    *
    * @return The diffuse color as a 4D vector.
    */
   glm::vec4 getDiffuse() const { return diffuse * intensity; }

   /**
    * @brief Retrieves the specular color of the light.
    *
    * The specular color is scaled by the light's intensity.
    *
    * @return The specular color as a 4D vector.
    */
   glm::vec4 getSpecular() const { return specular * intensity; }

   /**
    * @brief Retrieves the intensity of the light.
    *
    * @return The intensity of the light.
    */
   float getIntensity() const { return intensity; }

   /**
    * @brief Retrieves the constant attenuation factor of the light.
    *
    * @return The constant attenuation factor.
    */
   inline float getConstantAttenuation() const { return constantAttenuation; }

   /**
    * @brief Retrieves the linear attenuation factor of the light.
    *
    * @return The linear attenuation factor.
    */
   inline float getLinearAttenuation() const { return linearAttenuation; }

   /**
    * @brief Retrieves the quadratic attenuation factor of the light.
    *
    * @return The quadratic attenuation factor.
    */
   inline float getQuadraticAttenuation() const { return quadraticAttenuation; }

   /**
    * @brief Sets the constant attenuation factor of the light.
    *
    * @param value The new constant attenuation factor.
    */
   inline void setConstantAttenuation(float value) { constantAttenuation = value; }

   /**
    * @brief Sets the linear attenuation factor of the light.
    *
    * @param value The new linear attenuation factor.
    */
   inline void setLinearAttenuation(float value) { linearAttenuation = value; }

   /**
    * @brief Sets the quadratic attenuation factor of the light.
    *
    * @param value The new quadratic attenuation factor.
    */
   inline void setQuadraticAttenuation(float value) { quadraticAttenuation = value; }

   /**
    * @brief Sets the intensity of the light.
    *
    * @param value The new intensity value.
    */
   inline void setIntensity(float value) { intensity = value; }

   /**
    * @brief Enables or disables the light.
    *
    * @param enable If true, the light is enabled; if false, it is disabled.
    */
   void setEnabled(bool enable);

   /**
    * @brief Retrieves the next available OpenGL light number.
    *
    * This static method ensures unique light numbers starting from `GL_LIGHT0`.
    *
    * @return The next available OpenGL light number.
    */
   static int getNextLightNumber();

   /**
    * @brief Renders the light in the scene.
    *
    * Sets the light's properties (e.g., color, attenuation) in the current OpenGL context.
    *
    * @param view The view matrix.
    * @param ptr An optional pointer for additional rendering data.
    */
   void render(const glm::mat4& view, void* ptr) override;

protected:
   static int nextLightNumber;
   int lightNumber; /**< The OpenGL light number (e.g., GL_LIGHT0, GL_LIGHT1). */
   glm::vec4 ambient; /**< The ambient color of the light. */
   glm::vec4 diffuse; /**< The diffuse color of the light. */
   glm::vec4 specular; /**< The specular color of the light. */
   float intensity; /**< The intensity of the light. */

   float constantAttenuation; /**< The constant attenuation factor. */
   float linearAttenuation; /**< The linear attenuation factor. */
   float quadraticAttenuation; /**< The quadratic attenuation factor. */
};
