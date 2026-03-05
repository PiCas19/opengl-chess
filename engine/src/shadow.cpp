#include "shadow.h"
#include <glm/gtc/type_ptr.hpp>
#include <stdexcept>
#include <memory>
#include <iostream>

/**
 * @brief Constructs a Shadow object for a specified mesh.
 *
 * Initializes the shadow by creating projected vertices based on the mesh's LOD 0 vertices.
 * If the mesh is null or has no vertices in LOD 0, warnings are logged and the shadow is left empty.
 *
 * @param mesh Pointer to the mesh that casts the shadow.
 */
Shadow::Shadow(Mesh* mesh)
    : Node("ShadowOf" + (mesh ? mesh->getName() : "Null")),
      meshToShadow(mesh) {
    if (!meshToShadow) {
        std::cerr << "Warning: Mesh is null. Shadow will have no vertices." << std::endl;
        return;
    }

    auto lod0Vertices = meshToShadow->getVerticesByLOD(0);
    if (lod0Vertices.empty()) {
        std::cerr << "Warning: Mesh has no vertices in LOD 0. Shadow will have no vertices." << std::endl;
        return;
    }

    for (Vertex* v : lod0Vertices) {
        addVertex(v);
    }
}

/**
 * @brief Adds a projected vertex to the shadow.
 *
 * The vertex is projected to a height slightly above the deepest point of the mesh.
 *
 * @param v Pointer to the original vertex.
 * @throws std::invalid_argument if the vertex is null.
 */
void Shadow::addVertex(Vertex* v) {
    if (!v) {
        throw std::invalid_argument("Cannot add a null vertex.");
    }

    float deepestPoint = getDeepestPoint();
    glm::vec3 position = v->getPosition();
    position.y = deepestPoint + 1.0f;

    Vertex* projectedVertex = new Vertex(position, v->getNormal());
    vertices.push_back(projectedVertex);
}

/**
 * @brief Retrieves the vertices used to render the shadow.
 *
 * @return A vector of pointers to the shadow's vertices.
 */
std::vector<Vertex*> Shadow::getVerticesByLOD() const {
    return vertices;
}

/**
 * @brief Renders the shadow in the scene.
 *
 * The shadow is rendered as a semi-transparent black shape with no specular highlights.
 *
 * @param view The view matrix used for rendering.
 * @param data Additional data (not used in this implementation).
 */
void Shadow::render(const glm::mat4& view, void*) {
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDisable(GL_DEPTH_TEST);

    glm::vec4 shadowColor(0.0f, 0.0f, 0.0f, 0.1f);

    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, glm::value_ptr(shadowColor));
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, glm::value_ptr(shadowColor));
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, glm::value_ptr(shadowColor));
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, glm::value_ptr(shadowColor));
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 0.0f);

    glBegin(GL_TRIANGLES);
    for (Vertex* v : vertices) {
        glNormal3fv(glm::value_ptr(v->getNormal()));
        glVertex3fv(glm::value_ptr(v->getPosition()));
    }
    glEnd();

    glEnable(GL_DEPTH_TEST);
    glDisable(GL_BLEND);
}

/**
 * @brief Creates a deep copy of the Shadow object.
 *
 * Clones the shadow, including its vertices and child nodes.
 *
 * @return A pointer to the cloned `Shadow` object.
 */
Node* Shadow::clone() const {
    auto cloned = std::make_unique<Shadow>(meshToShadow);

    cloned->setLocalMatrix(getLocalMatrix());
    cloned->vertices = vertices;

    for (const auto& child : getChildren()) {
        cloned->addChild(std::unique_ptr<Node>(child->clone()));
    }

    return cloned.release();
}

/**
 * @brief Calculates the deepest Y-coordinate among the mesh's LOD 0 vertices.
 *
 * @return The deepest point (minimum Y-coordinate) as a float.
 * @throws std::runtime_error if the mesh is null or has no vertices in LOD 0.
 */
float Shadow::getDeepestPoint() const {
    if (!meshToShadow) {
        throw std::runtime_error("Cannot calculate the deepest point: meshToShadow is null.");
    }

    auto lod0Vertices = meshToShadow->getVerticesByLOD(0);
    if (lod0Vertices.empty()) {
        throw std::runtime_error("Cannot calculate the deepest point: no vertices in LOD 0.");
    }

    float deepestPoint = lod0Vertices[0]->getPosition().y;
    for (Vertex* v : lod0Vertices) {
        if (v->getPosition().y < deepestPoint) {
            deepestPoint = v->getPosition().y;
        }
    }
    return deepestPoint;
}
