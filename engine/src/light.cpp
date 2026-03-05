#include "light.h"
#include <glm/gtc/type_ptr.hpp>
#include <iostream>
#include <GL/freeglut.h>

/**
 * @brief Retrieves the next available OpenGL light number.
 *
 * This function provides a unique light number starting from `GL_LIGHT0`.
 *
 * @return The next available OpenGL light number.
 */
int Light::nextLightNumber = GL_LIGHT0;
int Light::getNextLightNumber() {
    return nextLightNumber++;
}
/**
 * @brief Constructs a Light object with specified parameters.
 *
 * @param name The name of the light.
 * @param lightNumber The OpenGL light number (e.g., GL_LIGHT0, GL_LIGHT1, etc.).
 * @param ambient The ambient color of the light as a 4D vector.
 * @param diffuse The diffuse color of the light as a 4D vector.
 * @param specular The specular color of the light as a 4D vector.
 */
Light::Light(const std::string& name, int lightNumber, const glm::vec4& ambient,
             const glm::vec4& diffuse, const glm::vec4& specular)
    : Node(name), lightNumber(lightNumber), ambient(ambient), diffuse(diffuse),
      specular(specular), intensity(1.0f), constantAttenuation(1.0f),
      linearAttenuation(0.0f), quadraticAttenuation(0.0f) {
    glEnable(GL_LIGHTING);
    glEnable(lightNumber);
}
Light::~Light() {
    glDisable(lightNumber);
    nextLightNumber--;
}

/**
 * @brief Enables or disables the light.
 *
 * @param enable If true, enables the light. If false, disables the light.
 */
void Light::setEnabled(bool enable) {
    if (enable) {
        glEnable(lightNumber);
    } else {
        glDisable(lightNumber);
    }
}

/**
 * @brief Renders the light in the scene.
 *
 * This method sets the light's ambient, diffuse, specular colors, and attenuation parameters
 * in the current OpenGL context.
 *
 * @param view The view matrix.
 * @param ptr An optional pointer for additional rendering data (not used in this implementation).
 */
void Light::render(const glm::mat4& view, void* ptr) {
    glLightfv(lightNumber, GL_AMBIENT, glm::value_ptr(getAmbient()));
    glLightfv(lightNumber, GL_DIFFUSE, glm::value_ptr(getDiffuse()));
    glLightfv(lightNumber, GL_SPECULAR, glm::value_ptr(getSpecular()));

    glLightf(lightNumber, GL_CONSTANT_ATTENUATION, constantAttenuation);
    glLightf(lightNumber, GL_LINEAR_ATTENUATION, linearAttenuation);
    glLightf(lightNumber, GL_QUADRATIC_ATTENUATION, quadraticAttenuation);
}
