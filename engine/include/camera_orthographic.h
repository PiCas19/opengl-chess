#pragma once
#include "camera.h"
#include "engine_exports.h"

/**
 * @class OrthographicCamera
 * @brief Represents a camera using an orthographic projection in the scene graph.
 *
 * This class allows for the configuration of an orthographic projection defined
 * by left, right, bottom, top, near, and far planes.
 *
 * @authors
 * Luca Del Curto, Mattia Christen, Pierpaolo Casati
 */
class ENG_API OrthographicCamera : public Camera {
public:
   /**
    * @brief Constructs an OrthographicCamera with specified projection parameters.
    *
    * @param left The left plane of the orthographic projection.
    * @param right The right plane of the orthographic projection.
    * @param bottom The bottom plane of the orthographic projection.
    * @param top The top plane of the orthographic projection.
    * @param near The near clipping plane distance.
    * @param far The far clipping plane distance.
    */
   OrthographicCamera(float left, float right, float bottom, float top, float near, float far);

   /**
    * @brief Default virtual destructor.
    */
   ~OrthographicCamera() override = default;

   /**
    * @brief Move constructor (default).
    */
   OrthographicCamera(OrthographicCamera&&) noexcept = default;

   /**
    * @brief Move assignment operator (default).
    */
   OrthographicCamera& operator=(OrthographicCamera&&) noexcept = default;

   /**
    * @brief Retrieves the left plane value of the orthographic projection.
    *
    * @return The left plane value.
    */
   inline float getLeft() const { return left; }

   /**
    * @brief Retrieves the right plane value of the orthographic projection.
    *
    * @return The right plane value.
    */
   inline float getRight() const { return right; }

   /**
    * @brief Retrieves the bottom plane value of the orthographic projection.
    *
    * @return The bottom plane value.
    */
   inline float getBottom() const { return bottom; }

   /**
    * @brief Retrieves the top plane value of the orthographic projection.
    *
    * @return The top plane value.
    */
   inline float getTop() const { return top; }

   /**
    * @brief Sets the left plane value of the orthographic projection.
    *
    * Updates the projection matrix after setting the value.
    *
    * @param left The new left plane value.
    */
   inline void setLeft(float left) { this->left = left; updateProjection(); }

   /**
    * @brief Sets the right plane value of the orthographic projection.
    *
    * Updates the projection matrix after setting the value.
    *
    * @param right The new right plane value.
    */
   inline void setRight(float right) { this->right = right; updateProjection(); }

   /**
    * @brief Sets the bottom plane value of the orthographic projection.
    *
    * Updates the projection matrix after setting the value.
    *
    * @param bottom The new bottom plane value.
    */
   inline void setBottom(float bottom) { this->bottom = bottom; updateProjection(); }

   /**
    * @brief Sets the top plane value of the orthographic projection.
    *
    * Updates the projection matrix after setting the value.
    *
    * @param top The new top plane value.
    */
   inline void setTop(float top) { this->top = top; updateProjection(); }

   /**
    * @brief Updates the orthographic projection matrix.
    *
    * Recomputes the projection matrix based on the current plane values and
    * the near and far clipping planes.
    */
   void updateProjection() override;

   /**
    * @brief Clones the current OrthographicCamera object.
    *
    * Creates a deep copy of the current camera, including its properties
    * and child nodes.
    *
    * @return A pointer to the newly cloned OrthographicCamera object.
    */
   Node* clone() const override;

private:
   float left;  /**< The left plane of the orthographic projection. */
   float right; /**< The right plane of the orthographic projection. */
   float bottom;/**< The bottom plane of the orthographic projection. */
   float top;   /**< The top plane of the orthographic projection. */
};
