#pragma once

#include <glm/glm.hpp>
#include <memory>

class Camera;

/**
 * @class FreeCamera
 * @brief Implements a free-moving camera system for 3D navigation.
 *
 * The FreeCamera class provides movement, rotation, and boundary constraints for
 * a free camera in a 3D environment. It is designed to integrate with an external
 * Camera object.
 */
class FreeCamera {
public:
   /**
    * @brief Constructs a FreeCamera with specified initial settings.
    *
    * @param startPos Initial position of the camera.
    * @param startFront Initial direction the camera is facing.
    * @param up Up vector for the camera orientation.
    * @param minBound Minimum boundary for camera movement.
    * @param maxBound Maximum boundary for camera movement.
    * @param startYaw Initial yaw (rotation around Y-axis) in degrees.
    * @param startPitch Initial pitch (rotation around X-axis) in degrees.
    * @param moveSpeed Initial movement speed of the camera.
    * @param sensitivity Initial sensitivity for rotation controls.
    */
   FreeCamera(const glm::vec3& startPos,
              const glm::vec3& startFront,
              const glm::vec3& up,
              const glm::vec3& minBound,
              const glm::vec3& maxBound,
              float startYaw,
              float startPitch,
              float moveSpeed,
              float sensitivity);

   /**
    * @brief Associates an external Camera object with this FreeCamera.
    *
    * @param cam Pointer to the external Camera object.
    */
   void setCamera(Camera* cam);

   /**
    * @brief Applies the FreeCamera's transformations to the associated Camera object.
    */
   void applyToCamera();

   // Movement methods
   void moveForward(float delta);
   void moveBackward(float delta);
   void moveLeft(float delta);
   void moveRight(float delta);
   void moveUp(float delta);
   void moveDown(float delta);

   /**
    * @brief Updates the movement speed by a specified delta.
    *
    * @param delta Amount to adjust the movement speed.
    */
   void updateMovementSpeed(float delta);

   /**
    * @brief Updates the rotation sensitivity by a specified delta.
    *
    * @param delta Amount to adjust the rotation sensitivity.
    */
   void updateRotationSpeed(float delta);

   // Rotation methods
   void rotateYaw(float delta);
   void rotatePitch(float delta);

   /**
    * @brief Sets the camera's movement speed.
    *
    * @param speed The new movement speed.
    */
   void setMoveSpeed(float speed);

   /**
    * @brief Sets the camera's rotation sensitivity.
    *
    * @param sens The new rotation sensitivity.
    */
   void setSensitivity(float sens);

   /**
    * @brief Retrieves the current movement speed.
    *
    * @return The movement speed.
    */
   float getMoveSpeed();

   /**
    * @brief Retrieves the current rotation sensitivity.
    *
    * @return The rotation sensitivity.
    */
   float getSensitivity();

   // Getters for camera state
   inline const glm::vec3& getPosition() const { return cameraPos; }
   inline const glm::vec3& getFront() const { return cameraFront; }
   inline const glm::vec3& getUp() const { return cameraUp; }
   inline float getYaw() const { return yaw; }
   inline float getPitch() const { return pitch; }

   /**
    * @brief Retrieves the view matrix of the camera.
    *
    * @return The view matrix as a `glm::mat4`.
    */
   glm::mat4 getViewMatrix() const;

   /**
    * @brief Prints the current camera state (position, orientation, etc.) to the console.
    */
   void printInfo() const;

private:
   /**
    * @brief Updates the camera vectors based on the current yaw and pitch.
    */
   void updateCameraVectors();

   /**
    * @brief Ensures the camera position remains within the defined boundaries.
    */
   void clampPosition();

   glm::vec3 cameraPos;   /**< Current position of the camera. */
   glm::vec3 cameraFront; /**< Current direction the camera is facing. */
   glm::vec3 cameraUp;    /**< Current upward direction of the camera. */
   glm::vec3 cameraRight; /**< Current right direction of the camera. */

   glm::vec3 minBound; /**< Minimum boundary for camera movement. */
   glm::vec3 maxBound; /**< Maximum boundary for camera movement. */

   float yaw;   /**< Yaw (rotation around Y-axis) in degrees. */
   float pitch; /**< Pitch (rotation around X-axis) in degrees. */

   float moveSpeed;   /**< Movement speed of the camera. */
   float sensitivity; /**< Sensitivity of the camera for rotation. */

   Camera* camera; /**< Pointer to the external Camera object. */
};
