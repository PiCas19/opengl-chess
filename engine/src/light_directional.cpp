#include "light_directional.h"
#include "GL/freeglut.h"
#include <glm/gtc/type_ptr.hpp>

/**
 * @brief Renders the directional light in the scene.
 *
 * This method sets the light's direction and position in the current OpenGL context.
 * It calculates the model-view matrix by combining the view matrix and the light's
 * final transformation matrix. The light's direction is assumed to be pointing along
 * the negative Z-axis in local space.
 *
 * @param view The view matrix used for rendering.
 * @param ptr Optional additional data for rendering (not used in this implementation).
 */
void DirectionalLight::render(const glm::mat4& view, void* ptr) {
   glm::mat4 modelViewMatrix = view * getFinalMatrix();
   glMatrixMode(GL_MODELVIEW);
   glPushMatrix();
   glLoadMatrixf(glm::value_ptr(modelViewMatrix));

   glm::vec4 direction(0.0f, 0.0f, -1.0f, 0.0f); // Direction of the light in local space
   glLightfv(getLightNumber(), GL_POSITION, glm::value_ptr(direction));

   Light::render(view, ptr); // Call the base class render method

   glPopMatrix();
}

/**
 * @brief Creates a deep copy of the directional light.
 *
 * This method clones the directional light, including its properties and child nodes.
 * A new unique OpenGL light number is assigned to the cloned light.
 *
 * @return A pointer to the cloned `DirectionalLight` object.
 */
Node* DirectionalLight::clone() const {
   auto cloned = std::make_unique<DirectionalLight>(
      getName(), getNextLightNumber(),
      getAmbient(), getDiffuse(), getSpecular()
   );
   cloned->setLocalMatrix(getLocalMatrix());

   for (const auto& child : getChildren()) {
      cloned->addChild(std::unique_ptr<Node>(child->clone()));
   }

   return cloned.release();
}
