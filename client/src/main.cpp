#include <chessgame.h>

int main() {
   ChessGame game(800, 600);
   game.initialize();
   game.run();
   game.shutdown();
   return 0;
}