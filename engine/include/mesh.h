#pragma once
#include "renderable.h"
#include <vector>
#include <string>
#include <memory>
#include <glm/glm.hpp>
#include "engine_exports.h"

class Material;
class Vertex;

/**
 * @class Mesh
 * @brief Represents a 3D mesh in the scene graph.
 *
 * A `Mesh` is composed of vertices and a material, and it can be rendered with
 * different levels of detail (LOD). It inherits from `Node` and `Renderable`,
 * making it both part of the scene graph and a renderable object.
 *
 * @authors
 * Luca Del Curto, Mattia Christen, Pierpaolo Casati
 */
class ENG_API Mesh : public Node, public Renderable {
public:
   /**
    * @brief Constructs a Mesh with a specified name and material.
    *
    * @param name The name of the mesh.
    * @param material A shared pointer to the material applied to the mesh.
    */
   Mesh(const std::string& name, std::shared_ptr<Material> material);

   /**
    * @brief Destructor for the Mesh class.
    */
   ~Mesh() override;

   /**
    * @brief Move constructor (default).
    */
   Mesh(Mesh&&) noexcept = default;

   /**
    * @brief Move assignment operator (default).
    */
   Mesh& operator=(Mesh&&) noexcept = default;

   /**
    * @brief Deleted copy constructor.
    */
   Mesh(const Mesh&) = delete;

   /**
    * @brief Deleted copy assignment operator.
    */
   Mesh& operator=(const Mesh&) = delete;

   /**
    * @brief Adds a vertex to the mesh for a specified LOD.
    *
    * @param vertex A pointer to the vertex to add.
    * @param lod The level of detail to which the vertex belongs.
    */
   void addVertex(Vertex* vertex, int lod);

   /**
    * @brief Retrieves the vertices for a specified level of detail (LOD).
    *
    * @param lod The level of detail to retrieve vertices for.
    * @return A const reference to the vector of vertices for the specified LOD.
    */
   const std::vector<Vertex*>& getVerticesByLOD(int lod) const;

   /**
    * @brief Renders the mesh in the scene.
    *
    * This method renders the mesh using the specified view matrix and additional data.
    *
    * @param view The view matrix.
    * @param data Optional additional rendering data.
    */
   void render(const glm::mat4& view, void* data) override;

   /**
    * @brief Creates a deep copy of the Mesh.
    *
    * This method clones the mesh, including its vertices and material.
    *
    * @return A pointer to the cloned `Node` object.
    */
   Node* clone() const override;

   /**
    * @brief Retrieves the material applied to the mesh.
    *
    * @return A shared pointer to the material.
    */
   inline std::shared_ptr<Material> getMaterial() const { return material; };

   /**
    * @brief Retrieves the color of a vertex by its ID.
    *
    * @param id The ID of the vertex.
    * @return The color of the vertex as a 4D vector.
    */
   glm::vec4 getColorById(int id) const;

private:
   std::shared_ptr<Material> material; /**< The material applied to the mesh. */
   std::vector<std::vector<Vertex*>> vertices; /**< A 2D vector of vertices organized by LOD. */
   int lod; /**< The current level of detail for rendering. */
};
