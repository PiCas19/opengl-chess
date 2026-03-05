/**
 * @file engine.h
 * @brief Defines the Engine class, the core of the rendering engine.
 */

#pragma once

#include <memory>
#include <string>
#include <vector>
#include <functional>
#include <glm/glm.hpp>
#include "engine_exports.h"

class Node;
class Camera;

/**
 * @class Engine
 * @brief Core class for managing the rendering engine.
 */
class ENG_API Engine {
public:
   /**
    * @brief Retrieves the singleton instance of the Engine.
    * @return Reference to the Engine instance.
    */
   static Engine& getInstance();

   /**
    * @brief Destructor.
    */
   virtual ~Engine();

   Engine(const Engine&) = delete; /**< Deleted copy constructor. */
   Engine& operator=(const Engine&) = delete; /**< Deleted copy assignment operator. */

   /**
    * @brief Initializes the engine with a window.
    * @param windowTitle Title of the window.
    * @param windowWidth Width of the window.
    * @param windowHeight Height of the window.
    * @return True if initialization was successful, false otherwise.
    */
   bool initialize(const char* windowTitle, int windowWidth, int windowHeight);

   /**
    * @brief Shuts down the engine, releasing resources.
    */
   void shutdown();

   /**
    * @brief Runs the engine's main loop.
    */
   void run();

   /**
    * @brief Updates the engine state.
    */
   void update();

   /**
    * @brief Loads a scene from a file.
    * @param filepath Path to the scene file.
    * @return Pointer to the root node of the loaded scene.
    */
   Node* loadScene(const std::string& filepath);

   /**
    * @brief Adds a node to the scene graph.
    * @param node Unique pointer to the node to add.
    * @return Pointer to the added node.
    */
   Node* addNode(std::unique_ptr<Node> node);

   /**
    * @brief Adds a node to the scene graph under a parent specified by ID.
    * @param node Unique pointer to the node to add.
    * @param parentId ID of the parent node.
    * @return Pointer to the added node.
    */
   Node* addNode(std::unique_ptr<Node> node, int parentId);

   /**
    * @brief Adds a node to the scene graph under a parent specified by name.
    * @param node Unique pointer to the node to add.
    * @param parentName Name of the parent node.
    * @return Pointer to the added node.
    */
   Node* addNode(std::unique_ptr<Node> node, const std::string& parentName);

   /**
    * @brief Removes a node from the scene graph by ID.
    * @param id ID of the node to remove.
    * @return True if the node was successfully removed, false otherwise.
    */
   bool removeNode(int id);

   /**
    * @brief Sets the active camera by index.
    * @param index Index of the camera to activate.
    */
   void setActiveCamera(int index);

   /**
    * @brief Switches to the next available camera.
    * @return The index of the newly active camera.
    */
   int setNextCamera();

   /**
    * @brief Retrieves all cameras in the scene.
    * @return A vector of pointers to the cameras.
    */
   std::vector<Camera*> getCameras();

   /**
    * @enum MouseButton
    * @brief Enum for mouse buttons.
    */
   enum class MouseButton { Left, Right, Middle };

   /**
    * @enum KeyCode
    * @brief Enum for key codes.
    */
   enum class KeyCode {
      None = 0, /**< No key. */
      Esc = 27, /**< Escape key. */
      Enter = 13, /**< Enter key. */
      Space = 32, /**< Space key. */

      ArrowUp = 256, /**< Up arrow key. */
      ArrowDown = 257, /**< Down arrow key. */
      ArrowLeft = 258, /**< Left arrow key. */
      ArrowRight = 259 /**< Right arrow key. */
   };

   using MouseCallback = std::function<void(Node* selected, MouseButton button, bool pressed)>; /**< Callback for mouse events. */
   using KeyCallback = std::function<void(KeyCode key, char rawChar)>; /**< Callback for keyboard events. */
   using ResizeCallback = std::function<void(int width, int height)>; /**< Callback for window resize events. */
   using IdleCallback = std::function<void()>; /**< Callback for idle events. */
   using DisplayCallback = std::function<void()>; /**< Callback for display events. */

   /**
    * @brief Sets the mouse callback function.
    * @param callback Function to call on mouse events.
    */
   void setMouseCallback(MouseCallback callback);

   /**
    * @brief Sets the keyboard callback function.
    * @param callback Function to call on keyboard events.
    */
   void setKeyCallback(KeyCallback callback);

   /**
    * @brief Sets the resize callback function.
    * @param callback Function to call on window resize events.
    */
   void setResizeCallback(ResizeCallback callback);

   /**
    * @brief Sets the idle callback function.
    * @param callback Function to call during idle time.
    */
   void setIdleCallback(IdleCallback callback);

   /**
    * @brief Sets the display callback function.
    * @param callback Function to call for display updates.
    */
   void setDisplayCallback(DisplayCallback callback);

   /**
    * @brief Sets the background color of the scene.
    * @param color RGB color vector.
    */
   void setBackgroundColor(const glm::vec3& color);

   /**
    * @brief Adds text to the scene.
    * @param text Text to display.
    * @param position Position of the text.
    * @param color Color of the text.
    * @param scale Scale of the text.
    * @return ID of the added text.
    */
   int addText(const std::string& text,
      const glm::vec2& position,
      const glm::vec3& color,
      float scale = 1.0f);

   /**
    * @brief Updates the content of a text element.
    * @param textId ID of the text element.
    * @param newText New text to display.
    */
   void updateText(int textId, const std::string& newText);

   /**
    * @brief Updates the position of a text element.
    * @param textId ID of the text element.
    * @param newPos New position of the text.
    */
   void updateTextPosition(int textId, glm::vec2 newPos);

   /**
    * @brief Prints the entire scene graph to the console.
    */
   void printSceneGraph();

   /**
    * @brief Retrieves the current frames per second (FPS).
    * @return The current FPS value.
    */
   float getFPS() const;

   /**
    * @brief Retrieves the currently active camera.
    * @return Pointer to the active camera.
    */
   Camera* getActiveCamera()const;

   /**
    * @brief Retrieves a node by its ID.
    * @param id ID of the node.
    * @return Pointer to the node, or nullptr if not found.
    */
   Node* getObjectById(int id) const;

   /**
    * @brief Retrieves a node by its name.
    * @param name Name of the node.
    * @return Pointer to the node, or nullptr if not found.
    */
   Node* getObjectByName(const std::string& name) const;

   /**
    * @brief Retrieves nodes whose names contain a specific substring.
    * @param name Substring to search for.
    * @return Vector of pointers to matching nodes.
    */
   std::vector<Node*> getObjectsByNameContaining(const std::string& name)const;

protected:
   /**
    * @brief Protected constructor to enforce singleton pattern.
    */
   Engine();

private:
   class Impl; /**< Forward declaration for the PIMPL idiom. */
   std::unique_ptr<Impl> pimpl; /**< Pointer to implementation. */
};
