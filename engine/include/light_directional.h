#pragma once
#include "light.h"
#include <string>
#include <glm/glm.hpp>
#include "engine_exports.h"

/**
 * @class DirectionalLight
 * @brief Represents a directional light source in the scene graph.
 *
 * A directional light emits light in a specific direction, simulating light from a distant source, such as the sun.
 * It inherits from the `Light` class and provides specific behavior for rendering directional lights.
 *
 * @authors
 * Luca Del Curto, Mattia Christen, Pierpaolo Casati
 */
class ENG_API DirectionalLight : public Light {
public:
   /**
    * @brief Constructs a DirectionalLight with specified properties.
    *
    * @param name The name of the light.
    * @param lightNumber The OpenGL light number (e.g., GL_LIGHT0, GL_LIGHT1).
    * @param ambient The ambient color of the light as a 4D vector.
    * @param diffuse The diffuse color of the light as a 4D vector.
    * @param specular The specular color of the light as a 4D vector.
    */
   DirectionalLight(const std::string& name, int lightNumber,
                    const glm::vec4& ambient, const glm::vec4& diffuse,
                    const glm::vec4& specular)
       : Light(name, lightNumber, ambient, diffuse, specular) {
   }

   /**
    * @brief Default virtual destructor.
    */
   ~DirectionalLight() override = default;

   /**
    * @brief Move constructor (default).
    */
   DirectionalLight(DirectionalLight&&) noexcept = default;

   /**
    * @brief Move assignment operator (default).
    */
   DirectionalLight& operator=(DirectionalLight&&) noexcept = default;

   /**
    * @brief Renders the directional light in the scene.
    *
    * This method sets the light's properties (e.g., color, direction) in the current OpenGL context.
    *
    * @param view The view matrix.
    * @param data Optional additional data for rendering.
    */
   void render(const glm::mat4& view, void* data) override;

   /**
    * @brief Creates a deep copy of the DirectionalLight.
    *
    * This method clones the light and all its properties.
    *
    * @return A pointer to the cloned `Node` object.
    */
   Node* clone() const override;
};
