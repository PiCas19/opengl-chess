#pragma once
#include "camera.h"
#include "engine_exports.h"

/**
 * @class PerspectiveCamera
 * @brief Represents a camera using a perspective projection in the scene graph.
 *
 * This class provides functionality for setting up a perspective projection
 * defined by the field of view (FOV), aspect ratio, near, and far clipping planes.
 *
 * @authors
 * Luca Del Curto, Mattia Christen, Pierpaolo Casati
 */
class ENG_API PerspectiveCamera : public Camera {
public:
   /**
    * @brief Constructs a PerspectiveCamera with specified parameters.
    *
    * @param fov The field of view in degrees.
    * @param aspectRatio The aspect ratio of the viewport (width/height).
    * @param nearPlane The near clipping plane distance.
    * @param farPlane The far clipping plane distance.
    */
   PerspectiveCamera(float fov, float aspectRatio, float nearPlane, float farPlane);

   /**
    * @brief Default virtual destructor.
    */
   ~PerspectiveCamera() override = default;

   /**
    * @brief Move constructor (default).
    */
   PerspectiveCamera(PerspectiveCamera&&) noexcept = default;

   /**
    * @brief Move assignment operator (default).
    */
   PerspectiveCamera& operator=(PerspectiveCamera&&) noexcept = default;

   /**
    * @brief Retrieves the field of view (FOV) of the perspective projection.
    *
    * @return The field of view in degrees.
    */
   inline float getFov() const { return fov; }

   /**
    * @brief Retrieves the aspect ratio of the perspective projection.
    *
    * @return The aspect ratio (width/height).
    */
   inline float getAspectRatio() const { return aspectRatio; }

   /**
    * @brief Sets the field of view (FOV) of the perspective projection.
    *
    * Updates the projection matrix after setting the value.
    *
    * @param fov The new field of view in degrees.
    */
   inline void setFov(float fov) { this->fov = fov; updateProjection(); }

   /**
    * @brief Sets the aspect ratio of the perspective projection.
    *
    * Updates the projection matrix after setting the value.
    *
    * @param aspectRatio The new aspect ratio (width/height).
    */
   inline void setAspectRatio(float aspectRatio) { this->aspectRatio = aspectRatio; updateProjection(); }

   /**
    * @brief Updates the perspective projection matrix.
    *
    * Recomputes the projection matrix based on the current field of view,
    * aspect ratio, and near/far clipping planes.
    */
   void updateProjection() override;

   /**
    * @brief Clones the current PerspectiveCamera object.
    *
    * Creates a deep copy of the current camera, including its properties
    * and child nodes.
    *
    * @return A pointer to the newly cloned PerspectiveCamera object.
    */
   Node* clone() const override;

private:
   float fov;          /**< The field of view (FOV) in degrees. */
   float aspectRatio;  /**< The aspect ratio (width/height) of the viewport. */
};
