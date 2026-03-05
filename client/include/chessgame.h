#pragma once
#include "engine.h"
#include "free_camera.h"
#include "camera_perspective.h"
#include "move_caretaker.h"
#include <memory>
#include <unordered_map>
#include "light_spot.h"

/**
 * @class ChessGame
 * @brief Manages the initialization, logic, and rendering of a chess game.
 *
 * The `ChessGame` class integrates various components of the engine, including cameras, lights,
 * and user input handling, to create an interactive chess game.
 */
class ChessGame {
public:
   /**
    * @brief Constructs a ChessGame instance with specified window dimensions.
    *
    * @param windowWidth The width of the game window (default: 800).
    * @param windowHeight The height of the game window (default: 600).
    */
   ChessGame(int windowWidth = 800, int windowHeight = 600);

   /**
    * @brief Initializes the game, including cameras, lights, and callbacks.
    */
   void initialize();

   /**
    * @brief Runs the main game loop.
    */
   void run();

   /**
    * @brief Shuts down the game and releases resources.
    */
   void shutdown();

   /**
    * @brief Undoes the last move using the undo/redo manager.
    */
   void undoMove();

   /**
    * @brief Redoes the last undone move using the undo/redo manager.
    */
   void redoMove();

private:
   /**
    * @brief Enum for managing menu text IDs.
    */
   enum class MenuText {
      CONTROLS_HEADER, /**< Header for controls menu. */
      UNDO_REDO,       /**< Undo/Redo instructions. */
      CAMERA_CHANGE,   /**< Camera change instructions. */
      FREECAM_HEADER,  /**< Header for free camera controls. */
      MOVE_CONTROLS,   /**< Move controls instructions. */
      UPDOWN_CONTROLS, /**< Up/Down controls instructions. */
      SPEED_CONTROLS,  /**< Speed controls instructions. */
      ROTATE_CONTROLS, /**< Rotation controls instructions. */
      ROTSPEED_CONTROLS, /**< Rotation speed controls instructions. */
      INFO_HEADER,     /**< Header for info section. */
      FPS,             /**< FPS display. */
      CAMERA_INFO,     /**< Camera info display. */
      MOVSPEED_INFO,   /**< Movement speed info. */
      ROTSPEED_INFO    /**< Rotation speed info. */
   };

   Caretaker undoRedoManager; /**< Manages undo/redo operations. */
   std::unordered_map<MenuText, int> menuTextIds; /**< Maps menu text identifiers to their IDs. */

   /**
    * @brief Sets up the in-game menu and its text elements.
    */
   void setupMenu();

   /**
    * @brief Updates the displayed camera information.
    */
   void updateTextCamera();

   /**
    * @brief Updates the displayed movement speed information.
    */
   void updateTextMovSpeed();

   /**
    * @brief Updates the displayed rotation speed information.
    */
   void updateTextRotSpeed();

   /**
    * @brief Updates the displayed FPS information.
    */
   void updateTextFPS();

   /**
    * @brief Updates the positions of menu elements based on window dimensions.
    *
    * @param windowWidth The width of the game window.
    * @param windowHeigth The height of the game window.
    */
   void updateMenuPositions(int windowWidth, int windowHeigth);

   /**
    * @brief Configures and initializes the cameras in the game.
    */
   void setupCameras();

   /**
    * @brief Configures and initializes the lights in the game.
    */
   void setupLights();

   /**
    * @brief Sets up callbacks for user input and rendering.
    */
   void setupCallbacks();

   /**
    * @brief Handles mouse button events.
    *
    * @param selection The selected node, if any.
    * @param mouseButton The mouse button pressed.
    * @param pressed Whether the button was pressed or released.
    */
   void onMousePressed(Node* selection, Engine::MouseButton mouseButton, bool pressed);

   /**
    * @brief Handles key press events.
    *
    * @param code The key code of the pressed key.
    * @param rawChar The raw character of the pressed key.
    */
   void onKeyPressed(Engine::KeyCode code, char rawChar);

   /**
    * @brief Handles rendering of each frame.
    */
   void onRenderFrame();

     /**
    * @brief Saves the current move for undo/redo operations.
    *
    * This method captures the state of a piece, its source position, and its destination
    * for later undo or redo functionality.
    *
    * @param piece The chess piece being moved.
    * @param source The source node of the move.
    * @param destination The destination node of the move.
    */
   void saveMove(Node* piece, Node* source, Node* destination);

   /**
    * @brief Performs an undo operation using the provided memento.
    *
    * Restores the chess piece to its previous position as recorded in the memento.
    *
    * @param memento The memento representing the state to restore.
    */
   void performUndo(const MoveMemento& memento);

   /**
    * @brief Performs a redo operation using the provided memento.
    *
    * Moves the chess piece back to its position after the undo operation.
    *
    * @param memento The memento representing the state to redo.
    */
   void performRedo(const MoveMemento& memento);

   /**
    * @brief Updates the position and visibility of the selection light.
    *
    * Adjusts the light's position to follow the currently selected piece.
    */
   void updateSelectionLight();

   // Private members
   Engine& engine; /**< Reference to the core game engine instance. */
   std::unique_ptr<FreeCamera> freeCamera; /**< Pointer to the free camera for user navigation. */
   SpotLight* selectionLight; /**< Pointer to the spotlight used to highlight selected pieces. */
   Node* sceneRoot; /**< Root node of the game scene. */
   Node* selectedPiece; /**< Pointer to the currently selected chess piece. */
   float width; /**< Current width of the game window. */
   float height; /**< Current height of the game window. */
};
