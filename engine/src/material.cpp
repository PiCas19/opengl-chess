#include "material.h"
#include "texture.h"
#include <GL/freeglut.h>
#include <glm/gtc/type_ptr.hpp>

/**
 * @brief Default constructor for the Material class.
 *
 * Initializes the material with default values for emission, ambient, diffuse,
 * and specular colors, as well as shininess and no texture.
 */
Material::Material()
    : emission(0.0f), ambient(0.0f), diffuse(0.0f), specular(0.0f),
      shininess(0.0f), texture(nullptr) {
    Object::setName("default");
}

/**
 * @brief Constructs a Material with specified properties.
 *
 * @param name The name of the material.
 * @param emission The emission color of the material as a 4D vector.
 * @param ambient The ambient color of the material as a 4D vector.
 * @param diffuse The diffuse color of the material as a 4D vector.
 * @param specular The specular color of the material as a 4D vector.
 * @param shininess The shininess factor of the material.
 */
Material::Material(const std::string& name, const glm::vec4& emission, const glm::vec4& ambient,
                   const glm::vec4& diffuse, const glm::vec4& specular, float shininess)
    : emission(emission), ambient(ambient), diffuse(diffuse), specular(specular),
      shininess(shininess), texture(nullptr) {
    Object::setName(name);
}

/**
 * @brief Applies the material properties in the rendering context.
 *
 * This method binds the material's texture (if available) and sets the material properties,
 * including emission, ambient, diffuse, and specular colors, as well as shininess, in the
 * current OpenGL context.
 */
void Material::apply() {
    if (texture) {
        texture->apply(); // Bind the texture if it exists
    }

    // Set material properties in the OpenGL context
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, shininess);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, glm::value_ptr(ambient));
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, glm::value_ptr(emission));
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, glm::value_ptr(diffuse));
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, glm::value_ptr(specular));
}
