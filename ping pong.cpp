//#include "raylib.h"
//#include <iostream>
//#include <vector>
//#include <string>
//
//using namespace std;
//
//// Constants
//const int GRID_SIZE = 5;
//const int CELL_SIZE = 100;
//const int SCREEN_WIDTH = GRID_SIZE * CELL_SIZE;
//const int SCREEN_HEIGHT = GRID_SIZE * CELL_SIZE + 100; // Extra space for UI
//
//// Forward declaration
//struct Player;
//
//// Unit structure
//struct Unit {
//    string type;
//    int health, attack, defense, range, x, y;
//    Player* owner;
//    bool selected = false;
//
//    Unit(string type, int health, int attack, int defense, int range, int x, int y, Player* owner)
//        : type(type), health(health), attack(attack), defense(defense), range(range), x(x), y(y), owner(owner) {}
//
//    bool isAlive() { return health > 0; }
//    void takeDamage(int dmg) { health = max(0, health - dmg); }
//};
//
//// Grid structure
//struct Grid {
//    Unit* map[GRID_SIZE][GRID_SIZE];
//
//    Grid() {
//        for (int i = 0; i < GRID_SIZE; i++)
//            for (int j = 0; j < GRID_SIZE; j++)
//                map[i][j] = nullptr;
//    }
//
//    void draw() {
//        // Draw grid lines
//        for (int i = 0; i <= GRID_SIZE; i++) {
//            DrawLine(i * CELL_SIZE, 0, i * CELL_SIZE, SCREEN_HEIGHT - 100, WHITE);
//            DrawLine(0, i * CELL_SIZE, SCREEN_WIDTH, i * CELL_SIZE, WHITE);
//        }
//
//        // Draw units
//        for (int i = 0; i < GRID_SIZE; i++) {
//            for (int j = 0; j < GRID_SIZE; j++) {
//                if (map[i][j]) {
//                    Unit* unit = map[i][j];
//
//                    // Draw unit as a circle
//                    Color unitColor = (unit->owner->name == "Attacker") ? RED : BLUE;
//                    DrawCircle(i * CELL_SIZE + CELL_SIZE / 2, j * CELL_SIZE + CELL_SIZE / 2, 20, unitColor);
//
//                    // Draw health bar
//                    DrawRectangle(i * CELL_SIZE + 10, j * CELL_SIZE + 10, (unit->health / 100.0) * 80, 5, GREEN);
//
//                    // Highlight selected unit
//                    if (unit->selected) {
//                        DrawCircleLines(i * CELL_SIZE + CELL_SIZE / 2, j * CELL_SIZE + CELL_SIZE / 2, 25, YELLOW);
//                    }
//                }
//            }
//        }
//    }
//};
//
//// Player structure
//struct Player {
//    string name;
//    vector<Unit*> units;
//
//    Player(string name) : name(name) {}
//
//    void addUnit(Unit* newUnit) {
//        units.push_back(newUnit);
//    }
//
//    bool hasUnits() { return !units.empty(); }
//};
//
//// Game structure
//struct Game {
//    Grid gameMap;
//    Player player1, player2;
//    Player* currentPlayer;
//    Unit* selectedUnit = nullptr;
//
//    Game() : player1("Attacker"), player2("Defender") {
//        currentPlayer = &player1;
//
//        // Add sample units
//        addUnit("Warrior", 100, 50, 10, 2, 0, 0, &player1);
//        addUnit("Archer", 80, 30, 5, 3, 3, 3, &player2);
//    }
//
//    void addUnit(string type, int health, int attack, int defense, int range, int x, int y, Player* player) {
//        Unit* newUnit = new Unit(type, health, attack, defense, range, x, y, player);
//        player->addUnit(newUnit);
//        gameMap.map[x][y] = newUnit;
//    }
//
//    void handleClick(int mouseX, int mouseY) {
//        int gridX = mouseX / CELL_SIZE;
//        int gridY = mouseY / CELL_SIZE;
//
//        if (selectedUnit) {
//            // If clicked on an enemy, attack
//            Unit* target = gameMap.map[gridX][gridY];
//            if (target && target->owner != currentPlayer) {
//                attackUnit(selectedUnit, target);
//                selectedUnit->selected = false;
//                selectedUnit = nullptr;
//                nextTurn();
//                return;
//            }
//
//            // If empty, move unit
//            if (!target && validMove(selectedUnit, gridX, gridY)) {
//                moveUnit(selectedUnit, gridX, gridY);
//                selectedUnit->selected = false;
//                selectedUnit = nullptr;
//                nextTurn();
//            }
//        }
//        else {
//            // Select unit
//            Unit* clickedUnit = gameMap.map[gridX][gridY];
//            if (clickedUnit && clickedUnit->owner == currentPlayer) {
//                selectedUnit = clickedUnit;
//                selectedUnit->selected = true;
//            }
//        }
//    }
//
//    bool validMove(Unit* unit, int newX, int newY) {
//        return (abs(unit->x - newX) + abs(unit->y - newY)) <= unit->range && !gameMap.map[newX][newY];
//    }
//
//    void moveUnit(Unit* unit, int newX, int newY) {
//        gameMap.map[unit->x][unit->y] = nullptr;
//        gameMap.map[newX][newY] = unit;
//        unit->x = newX;
//        unit->y = newY;
//    }
//
//    void attackUnit(Unit* attacker, Unit* defender) {
//        int damage = max(0, attacker->attack - defender->defense);
//        defender->takeDamage(damage);
//
//        if (!defender->isAlive()) {
//            gameMap.map[defender->x][defender->y] = nullptr;
//        }
//    }
//
//    void nextTurn() {
//        currentPlayer = (currentPlayer == &player1) ? &player2 : &player1;
//    }
//
//    bool checkVictory() {
//        if (!player1.hasUnits()) {
//            cout << "Player 2 wins!\n";
//            return true;
//        }
//        if (!player2.hasUnits()) {
//            cout << "Player 1 wins!\n";
//            return true;
//        }
//        return false;
//    }
//};
//
//// Main function
//int main() {
//    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Turn-Based Strategy Game");
//    SetTargetFPS(60);
//
//    Game game;
//
//    while (!WindowShouldClose()) {
//        BeginDrawing();
//        ClearBackground(DARKGRAY);
//
//        game.gameMap.draw();
//
//        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
//            Vector2 mouse = GetMousePosition();
//            game.handleClick(mouse.x, mouse.y);
//        }
//
//        EndDrawing();
//    }
//
//    CloseWindow();
//    return 0;
//}
