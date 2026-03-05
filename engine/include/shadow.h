#pragma once

#include <memory>
#include <vector>
#include "renderable.h"
#include <GL/freeglut.h>
#include "node.h"
#include "mesh.h"
#include "vertex.h"
#include "engine_exports.h"

/**
 * @class Shadow
 * @brief Represents a shadow cast by a mesh in the scene.
 *
 * The `Shadow` class is used to create and render shadows for a given `Mesh`.
 * It stores vertices for shadow calculation and integrates with the scene graph
 * as a `Node`, while also being a `Renderable` object.
 *
 * @authors
 * Luca Del Curto, Mattia Christen, Pierpaolo Casati
 */
class ENG_API Shadow : public Node, public Renderable {
public:
   /**
    * @brief Constructs a Shadow for a specified mesh.
    *
    * @param mesh A pointer to the mesh that casts the shadow.
    */
   explicit Shadow(Mesh* mesh);

   /**
    * @brief Default virtual destructor.
    */
   ~Shadow() override = default;

   /**
    * @brief Move constructor (default).
    */
   Shadow(Shadow&&) noexcept = default;

   /**
    * @brief Move assignment operator (default).
    */
   Shadow& operator=(Shadow&&) noexcept = default;

   /**
    * @brief Adds a vertex to the shadow.
    *
    * @param v A pointer to the vertex to add.
    */
   void addVertex(Vertex* v);

   /**
    * @brief Retrieves the vertices used for shadow calculation.
    *
    * @return A vector of pointers to the vertices.
    */
   std::vector<Vertex*> getVerticesByLOD() const;

   /**
    * @brief Renders the shadow in the scene.
    *
    * This method calculates and renders the shadow using the provided view matrix.
    *
    * @param view The view matrix.
    * @param data Optional additional data for rendering.
    */
   void render(const glm::mat4& view, void* data) override;

   /**
    * @brief Creates a deep copy of the Shadow object.
    *
    * This method clones the shadow, including its associated vertices.
    *
    * @return A pointer to the cloned `Node` object.
    */
   Node* clone() const override;

private:
   Mesh* meshToShadow = nullptr; /**< A pointer to the mesh that casts the shadow. */
   std::vector<Vertex*> vertices; /**< The vertices used for shadow calculation. */

   /**
    * @brief Retrieves the deepest point of the shadow.
    *
    * @return The deepest point of the shadow as a float.
    */
   float getDeepestPoint() const;
};
