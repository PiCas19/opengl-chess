#pragma once
#include <glm/glm.hpp>
#include "node.h"
#include "engine_exports.h"

/**
 * @class Renderable
 * @brief Represents an interface for objects that can be rendered in the scene.
 *
 * Classes that inherit from `Renderable` must implement the `render` method,
 * defining how the object is drawn in the scene using a provided view matrix.
 *
 * This interface ensures that all renderable objects in the engine adhere to a
 * consistent rendering mechanism.
 *
 * @authors
 * Luca Del Curto, Mattia Christen, Pierpaolo Casati
 */
class ENG_API Renderable {
public:
   /**
    * @brief Virtual destructor for the Renderable interface.
    *
    * Ensures proper cleanup of derived classes.
    */
   virtual ~Renderable() = default;

   /**
    * @brief Renders the object in the scene.
    *
    * This method must be implemented by derived classes to define how the object
    * should be drawn.
    *
    * @param view The view matrix used for rendering.
    * @param data Optional additional data that can be used during rendering.
    */
   virtual void render(const glm::mat4& view, void* data) = 0;
};
