#pragma once

#include "engine_exports.h"
#include "node.h"
#include <glm/glm.hpp>
#include <string>

/**
 * @class Camera
 * @brief Abstract base class representing a camera in the scene graph.
 *
 * This class provides basic functionalities for handling projection matrices,
 * near and far planes, and camera-specific transformations. It inherits from Node.
 *
 * @authors
 * Luca Del Curto, Mattia Christen, Pierpaolo Casati
 */
class ENG_API Camera : public Node {
public:
    /**
     * @brief Default constructor.
     */
    Camera();

    /**
     * @brief Default virtual destructor.
     */
    virtual ~Camera() = default;

    /**
     * @brief Move constructor (default).
     */
    Camera(Camera&&) noexcept = default;

    /**
     * @brief Move assignment operator (default).
     */
    Camera& operator=(Camera&&) noexcept = default;

    /**
     * @brief Updates the projection matrix.
     *
     * This is a pure virtual function that must be implemented in derived classes.
     */
    virtual void updateProjection() = 0;

    /**
     * @brief Retrieves the current projection matrix.
     *
     * @return The 4x4 projection matrix.
     */
    inline glm::mat4 getProjection() const { return projectionMatrix; }

    /**
     * @brief Retrieves the near clipping plane value.
     *
     * @return The distance to the near clipping plane.
     */
    inline float getNearPlane() const { return nearPlane; }

    /**
     * @brief Retrieves the far clipping plane value.
     *
     * @return The distance to the far clipping plane.
     */
    inline float getFarPlane() const { return farPlane; }

    /**
     * @brief Retrieves the inverse of the camera matrix.
     *
     * @return The inverse of the final camera matrix.
     */
    inline glm::mat4 getInverseCameraMat() { return glm::inverse(getFinalMatrix()); }

    /**
     * @brief Sets the projection matrix.
     *
     * @param projectionMatrix The new 4x4 projection matrix.
     */
    inline void setProjectionMatrix(const glm::mat4& projectionMatrix) { this->projectionMatrix = projectionMatrix; }

    /**
     * @brief Sets the near clipping plane value.
     *
     * Updates the projection matrix after setting the value.
     *
     * @param nearPlane The new near clipping plane value.
     */
    inline void setNearPlane(float nearPlane) { this->nearPlane = nearPlane; updateProjection(); }

    /**
     * @brief Sets the far clipping plane value.
     *
     * Updates the projection matrix after setting the value.
     *
     * @param farPlane The new far clipping plane value.
     */
    inline void setFarPlane(float farPlane) { this->farPlane = farPlane; updateProjection(); }

    /**
     * @brief Creates a clone of the camera.
     *
     * This is a pure virtual function that must be implemented in derived classes.
     *
     * @return A pointer to the cloned Node object.
     */
    virtual Node* clone() const override = 0;

private:
    glm::mat4 projectionMatrix; /**< The projection matrix of the camera. */
    float nearPlane;            /**< The near clipping plane value. */
    float farPlane;             /**< The far clipping plane value. */
};
