#include "mesh.h"
#include "material.h"
#include "vertex.h"
#include <GL/freeglut.h>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>
#include <stdexcept>

/**
 * @brief Constructs a Mesh with a specified name and material.
 *
 * @param name The name of the mesh.
 * @param material A shared pointer to the material associated with the mesh.
 */
Mesh::Mesh(const std::string& name, std::shared_ptr<Material> material)
    : Node(name), material(material), lod(0) {
}

/**
 * @brief Destructor for the Mesh class.
 *
 * Frees memory associated with the vertices at all LOD levels.
 */
Mesh::~Mesh() {
    for (auto& lodLevel : vertices) {
        for (Vertex* vertex : lodLevel) {
            delete vertex;
        }
        lodLevel.clear();
    }
    vertices.clear();
}

/**
 * @brief Creates a deep copy of the Mesh.
 *
 * This method clones the mesh, including its vertices and child nodes, while sharing the same material.
 *
 * @return A pointer to the cloned `Node` object.
 */
Node* Mesh::clone() const {
    auto cloned = std::make_unique<Mesh>(getName(), material);

    cloned->setLocalMatrix(getLocalMatrix());
    cloned->vertices = vertices;

    for (const auto& child : getChildren()) {
        cloned->addChild(std::unique_ptr<Node>(child->clone()));
    }

    return cloned.release();
}

/**
 * @brief Adds a vertex to the mesh at a specific LOD level.
 *
 * If the specified LOD level does not exist, it is created.
 *
 * @param vertex A pointer to the vertex to add.
 * @param lod The level of detail to which the vertex belongs.
 */
void Mesh::addVertex(Vertex* vertex, int lod) {
    if (lod >= static_cast<int>(vertices.size())) {
        vertices.resize(lod + 1);
    }
    vertices[lod].push_back(vertex);
}

/**
 * @brief Retrieves the vertices at a specified LOD level.
 *
 * @param lod The level of detail to retrieve vertices from.
 * @return A const reference to the vector of vertices at the specified LOD level.
 * @throws std::out_of_range if the specified LOD level is invalid.
 */
const std::vector<Vertex*>& Mesh::getVerticesByLOD(int lod) const {
    if (lod >= 0 && lod < static_cast<int>(vertices.size())) {
        return vertices[lod];
    }
    throw std::out_of_range("LOD index is out of range");
}

/**
 * @brief Renders the mesh in the scene.
 *
 * This method applies the material (if available) and renders the vertices at the current LOD level.
 * If a custom data pointer is provided, the mesh is rendered with a color derived from its ID.
 *
 * @param view The view matrix used for rendering.
 * @param data Optional additional data for rendering.
 */
void Mesh::render(const glm::mat4& view, void* data) {
    glm::mat4 modelViewMatrix = view * getFinalMatrix();
    glLoadMatrixf(glm::value_ptr(modelViewMatrix));

    if (data) {
        glColor4fv(glm::value_ptr(getColorById(getId())));
    } else if (material) {
        material->apply();
    }

    glFrontFace(GL_CCW);
    glBegin(GL_TRIANGLES);
    for (const auto& vertex : vertices[lod]) {
        if (!data) {
            glNormal3fv(glm::value_ptr(vertex->getNormal()));
            glTexCoord2fv(glm::value_ptr(vertex->getTextureCoordinates()));
        }
        glVertex3fv(glm::value_ptr(vertex->getPosition()));
    }
    glEnd();
}

/**
 * @brief Retrieves a unique color associated with the mesh ID.
 *
 * This method generates a color based on the ID for use in picking operations.
 *
 * @param id The ID of the mesh.
 * @return A `glm::vec4` representing the color.
 */
glm::vec4 Mesh::getColorById(int id) const {
    float r = ((id >> 16) & 0xFF) / 255.0f;
    float g = ((id >> 8) & 0xFF) / 255.0f;
    float b = (id & 0xFF) / 255.0f;
    return glm::vec4(r, g, b, 1.0f);
}
