#pragma once
#include <glm/glm.hpp>
#include "engine_exports.h"

/**
 * @class Vertex
 * @brief Represents a single vertex in 3D space.
 *
 * The `Vertex` class encapsulates the data associated with a vertex in 3D space,
 * including its position, normal, and texture coordinates. Vertices are fundamental
 * components of 3D models and are used in mesh rendering.
 *
 * This class provides methods to access and modify vertex properties.
 *
 * @authors
 * Luca Del Curto, Mattia Christen, Pierpaolo Casati
 */
class ENG_API Vertex {
public:
    /**
     * @brief Constructs a Vertex with a specified position and normal.
     *
     * @param position The position of the vertex as a 3D vector.
     * @param normal The normal vector of the vertex, used for lighting calculations.
     */
    Vertex(const glm::vec3& position, const glm::vec3& normal);

    /**
     * @brief Default virtual destructor.
     */
    ~Vertex() = default;

    /**
     * @brief Move constructor (default).
     */
    Vertex(Vertex&&) noexcept = default;

    /**
     * @brief Move assignment operator (default).
     *
     * @return A reference to the current Vertex object.
     */
    Vertex& operator=(Vertex&&) noexcept = default;

    /**
     * @brief Retrieves the position of the vertex.
     *
     * @return The position as a 3D vector.
     */
    inline glm::vec3 getPosition() const { return position; }

    /**
     * @brief Retrieves the normal vector of the vertex.
     *
     * @return The normal vector as a 3D vector.
     */
    inline glm::vec3 getNormal() const { return normal; }

    /**
     * @brief Retrieves the texture coordinates of the vertex.
     *
     * @return The texture coordinates as a 2D vector.
     */
    inline glm::vec2 getTextureCoordinates() const { return textureCoordinates; }

    /**
     * @brief Sets the texture coordinates of the vertex.
     *
     * @param textCoord The new texture coordinates as a 2D vector.
     */
    inline void setTextureCoordinates(const glm::vec2& textCoord) { textureCoordinates = textCoord; }

private:
    glm::vec3 position; /**< The position of the vertex in 3D space. */
    glm::vec3 normal; /**< The normal vector of the vertex for lighting calculations. */
    glm::vec2 textureCoordinates; /**< The texture coordinates of the vertex. */
};
