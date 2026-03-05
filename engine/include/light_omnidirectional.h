#pragma once
#include "light.h"
#include <glm/glm.hpp>
#include "engine_exports.h"

/**
 * @class OmnidirectionalLight
 * @brief Represents an omnidirectional light source in the scene graph.
 *
 * An omnidirectional light emits light uniformly in all directions from a single point,
 * simulating light sources like a light bulb or a flame.
 *
 * This class extends the `Light` class and includes additional properties, such as a cutoff angle.
 *
 * @authors
 * Luca Del Curto, Mattia Christen, Pierpaolo Casati
 */
class ENG_API OmnidirectionalLight : public Light {
public:
   /**
    * @brief Constructs an OmnidirectionalLight with specified properties.
    *
    * @param name The name of the light.
    * @param lightNumber The OpenGL light number (e.g., GL_LIGHT0, GL_LIGHT1).
    * @param ambient The ambient color of the light as a 4D vector.
    * @param diffuse The diffuse color of the light as a 4D vector.
    * @param specular The specular color of the light as a 4D vector.
    */
   OmnidirectionalLight(const std::string& name, int lightNumber,
                        const glm::vec4& ambient, const glm::vec4& diffuse,
                        const glm::vec4& specular);

   /**
    * @brief Default virtual destructor.
    */
   ~OmnidirectionalLight() override = default;

   /**
    * @brief Move constructor (default).
    */
   OmnidirectionalLight(OmnidirectionalLight&&) noexcept = default;

   /**
    * @brief Move assignment operator (default).
    */
   OmnidirectionalLight& operator=(OmnidirectionalLight&&) noexcept = default;

   /**
    * @brief Renders the omnidirectional light in the scene.
    *
    * This method sets the light's properties (e.g., color, cutoff) in the current OpenGL context.
    *
    * @param view The view matrix.
    * @param data Optional additional data for rendering.
    */
   void render(const glm::mat4& view, void* data) override;

   /**
    * @brief Creates a deep copy of the OmnidirectionalLight.
    *
    * This method clones the light and all its properties.
    *
    * @return A pointer to the cloned `Node` object.
    */
   Node* clone() const override;

   /**
    * @brief Sets the cutoff angle for the light.
    *
    * The cutoff angle specifies the maximum angle (in degrees) for the light's effective illumination.
    * It must be between 0 and 180 degrees.
    *
    * @param newCutoff The new cutoff angle in degrees.
    */
   inline void setCutoff(float newCutoff) {
      if (newCutoff >= 0.0f && newCutoff <= 180.0f) {
         cutoff = newCutoff;
      }
   }

   /**
    * @brief Retrieves the cutoff angle of the light.
    *
    * @return The cutoff angle in degrees.
    */
   inline float getCutoff() const { return cutoff; }

private:
   float cutoff; /**< The cutoff angle for the light in degrees. */
};
