#include "vertex.h"

/**
 * @brief Constructs a Vertex with a specified position and normal vector.
 *
 * The texture coordinates are initialized to (0.0, 0.0) by default.
 *
 * @param position The position of the vertex in 3D space.
 * @param normal The normal vector of the vertex, used for lighting calculations.
 */
Vertex::Vertex(const glm::vec3& position, const glm::vec3& normal)
    : position(position), normal(normal), textureCoordinates(glm::vec2(0.0f)) {
}
