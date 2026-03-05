#include "light_omnidirectional.h"
#include <glm/gtc/type_ptr.hpp>
#include <GL/freeglut.h>

/**
 * @brief Constructs an OmnidirectionalLight with specified properties.
 *
 * @param name The name of the light.
 * @param lightNumber The OpenGL light number (e.g., GL_LIGHT0, GL_LIGHT1).
 * @param ambient The ambient color of the light as a 4D vector.
 * @param diffuse The diffuse color of the light as a 4D vector.
 * @param specular The specular color of the light as a 4D vector.
 */
OmnidirectionalLight::OmnidirectionalLight(const std::string& name, int lightNumber,
                                           const glm::vec4& ambient, const glm::vec4& diffuse,
                                           const glm::vec4& specular)
    : Light(name, lightNumber, ambient, diffuse, specular),
      cutoff(180.0f) // Default cutoff for omnidirectional light
{
}

/**
 * @brief Renders the omnidirectional light in the scene.
 *
 * This method calculates the light's position in world space and sets it in the OpenGL context.
 * Additionally, it applies the cutoff angle to define the light's spread.
 *
 * @param view The view matrix used for rendering.
 * @param data Optional additional data for rendering (not used in this implementation).
 */
void OmnidirectionalLight::render(const glm::mat4& view, void* data) {
   glm::mat4 modelViewMatrix = view * getFinalMatrix();
   glMatrixMode(GL_MODELVIEW);
   glPushMatrix();
   glLoadMatrixf(glm::value_ptr(modelViewMatrix));

   glm::vec4 localPosition(0.0f, 0.0f, 0.0f, 1.0f); // Light position in local space
   glLightfv(getLightNumber(), GL_POSITION, glm::value_ptr(localPosition));

   glLightf(getLightNumber(), GL_SPOT_CUTOFF, cutoff); // Set the cutoff angle

   Light::render(view, data); // Call the base class render method

   glPopMatrix();
}

/**
 * @brief Creates a deep copy of the omnidirectional light.
 *
 * This method clones the omnidirectional light, including its properties and child nodes.
 * A new unique OpenGL light number is assigned to the cloned light.
 *
 * @return A pointer to the cloned `OmnidirectionalLight` object.
 */
Node* OmnidirectionalLight::clone() const {
   auto cloned = std::make_unique<OmnidirectionalLight>(
      getName(), getNextLightNumber(),
      getAmbient(), getDiffuse(), getSpecular()
   );

   cloned->setLocalMatrix(getLocalMatrix());
   cloned->setCutoff(getCutoff());

   for (const auto& child : getChildren()) {
      cloned->addChild(std::unique_ptr<Node>(child->clone()));
   }

   return cloned.release();
}
