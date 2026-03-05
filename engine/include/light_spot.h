#pragma once
#include "light.h"

#include <glm/vec3.hpp>
#include <glm/mat4x4.hpp>
#include "engine_exports.h"

/**
 * @class SpotLight
 * @brief Represents a spotlight in the scene graph.
 *
 * A spotlight emits light in a specific direction within a defined cone.
 * The cone's size is determined by the cutoff angle, and the light's direction
 * is adjustable.
 *
 * This class extends the `Light` class and adds properties for the direction
 * and cutoff angle of the spotlight.
 *
 * @authors
 * Luca Del Curto, Mattia Christen, Pierpaolo Casati
 */
class ENG_API SpotLight : public Light {
public:
   /**
    * @brief Constructs a SpotLight with specified properties.
    *
    * @param name The name of the light.
    * @param lightNumber The OpenGL light number (e.g., GL_LIGHT0, GL_LIGHT1).
    * @param ambient The ambient color of the light as a 4D vector.
    * @param diffuse The diffuse color of the light as a 4D vector.
    * @param specular The specular color of the light as a 4D vector.
    * @param cutoff The cutoff angle of the spotlight in degrees.
    * @param direction The direction of the spotlight as a 3D vector.
    */
   SpotLight(const std::string& name, int lightNumber, const glm::vec4& ambient,
             const glm::vec4& diffuse, const glm::vec4& specular,
             float cutoff, const glm::vec3& direction);

   /**
    * @brief Sets the direction of the spotlight.
    *
    * The direction vector is normalized internally to ensure proper behavior.
    *
    * @param direction The new direction as a 3D vector.
    */
   inline void setDirection(const glm::vec3& direction) { this->direction = glm::normalize(direction); }

   /**
    * @brief Sets the cutoff angle for the spotlight.
    *
    * The cutoff angle determines the maximum angle of the cone of light.
    *
    * @param cutoff The new cutoff angle in degrees.
    */
   inline void setCutoff(float cutoff) { this->cutoff = cutoff; }

   /**
    * @brief Retrieves the cutoff angle of the spotlight.
    *
    * @return The cutoff angle in degrees.
    */
   inline float getCutoff() const { return cutoff; }

   /**
    * @brief Renders the spotlight in the scene.
    *
    * This method sets the spotlight's properties (e.g., direction, cutoff) in the current OpenGL context.
    *
    * @param view The view matrix.
    * @param ptr Optional additional data for rendering.
    */
   void render(const glm::mat4& view, void* ptr) override;

   /**
    * @brief Creates a deep copy of the SpotLight.
    *
    * This method clones the spotlight and all its properties.
    *
    * @return A pointer to the cloned `Node` object.
    */
   Node* clone() const override;

private:
   glm::vec3 direction; /**< The direction of the spotlight as a normalized 3D vector. */
   float cutoff; /**< The cutoff angle of the spotlight in degrees. */
};
