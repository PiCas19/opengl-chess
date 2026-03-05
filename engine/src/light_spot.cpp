#include "light_spot.h"
#include <glm/gtc/type_ptr.hpp>
#include <GL/freeglut.h>

/**
 * @brief Constructs a SpotLight with specified properties.
 *
 * @param name The name of the spotlight.
 * @param lightNumber The OpenGL light number (e.g., GL_LIGHT0, GL_LIGHT1).
 * @param ambient The ambient color of the spotlight as a 4D vector.
 * @param diffuse The diffuse color of the spotlight as a 4D vector.
 * @param specular The specular color of the spotlight as a 4D vector.
 * @param cutoff The cutoff angle of the spotlight in degrees.
 * @param direction The direction of the spotlight as a normalized 3D vector.
 */
SpotLight::SpotLight(const std::string& name, int lightNumber,
                     const glm::vec4& ambient, const glm::vec4& diffuse,
                     const glm::vec4& specular, float cutoff,
                     const glm::vec3& direction)
    : Light(name, lightNumber, ambient, diffuse, specular),
      direction(glm::normalize(direction)), cutoff(cutoff) {
}

/**
 * @brief Renders the spotlight in the scene.
 *
 * This method calculates the light's position and direction in world space and
 * sets them in the OpenGL context. The cutoff angle is applied to limit the light's cone.
 *
 * @param view The view matrix used for rendering.
 * @param ptr Optional additional data for rendering (not used in this implementation).
 */
void SpotLight::render(const glm::mat4& view, void* ptr) {
   glm::mat4 modelViewMatrix = view * getFinalMatrix();
   glMatrixMode(GL_MODELVIEW);
   glPushMatrix();

   glLoadMatrixf(glm::value_ptr(modelViewMatrix));

   glm::vec4 localPosition(0.0f, 0.0f, 0.0f, 1.0f); // Light's position in local space
   glLightfv(getLightNumber(), GL_POSITION, glm::value_ptr(localPosition));

   glm::vec4 dir(direction, 0.0f); // Spotlight's direction in local space
   glLightfv(getLightNumber(), GL_SPOT_DIRECTION, glm::value_ptr(dir));

   glLightf(getLightNumber(), GL_SPOT_CUTOFF, cutoff); // Set the cutoff angle

   Light::render(view, ptr); // Call the base class render method

   glPopMatrix();
}

/**
 * @brief Creates a deep copy of the spotlight.
 *
 * This method clones the spotlight, including its direction, cutoff, and child nodes.
 * A new unique OpenGL light number is assigned to the cloned light.
 *
 * @return A pointer to the cloned `SpotLight` object.
 */
Node* SpotLight::clone() const {
   auto cloned = std::make_unique<SpotLight>(
      getName(), getNextLightNumber(),
      getAmbient(), getDiffuse(), getSpecular(),
      getCutoff(), direction
   );

   cloned->setLocalMatrix(getLocalMatrix());
   cloned->setDirection(direction);

   for (const auto& child : getChildren()) {
      cloned->addChild(std::unique_ptr<Node>(child->clone()));
   }

   return cloned.release();
}
