// // Keypad configuration
// const int ROWS[] = {11, 12, 13, 10}; 
// const int COLS[] = {9, 8, 7, 6};
// const int NUM_ROWS = 4;
// const int NUM_COLS = 4;

// // Keypad layout (calculator style)
// const char KEYS[4][4] = {
//   {'7', '8', '9', '/'},
//   {'4', '5', '6', '*'},
//   {'1', '2', '3', '-'},
//   {'C', '0', '=', '+'}
// };

/*  ESP32-Calc V1 Keymap Definition
 * Layers: 0 = Base, 1 = 2nd, 2 = Alpha
 * Matrix: 6 Rows x 4 Columns
 */

 /*
const char* keymap[3][6][4] = {
  // LAYER 0: BASE
  {
    {"BACK", "^", "e^x", "DEL"},
    {"PI", "x^2", "()", "MUL"},
    {"7", "8", "9", "DIV"},
    {"4", "5", "6", "+"},
    {"1", "2", "3", "-"},
    {".", "0", "VAR", "="}
  },
  // LAYER 1: 2nd (GOLD)
  {
    {"n/d", "v_root", "ln", "AC"},
    {"TRIG", "sqrt", "[]", "INT"},
    {"", "", "", "d/dx"},
    {"", "", "", ","},
    {"", "", "", "NEG"},
    {"ABS", "LOG", "EE", "ANS"}
  },
  // LAYER 2: ALPHA (CHARACTERS)
  {
    {"X", "W", "V", "U"},
    {"T", "S", "R", "Q"},
    {"P", "O", "N", "M"},
    {"L", "K", "J", "I"},
    {"H", "G", "F", "E"},
    {"D", "C", "B", "A"}
  }
};

// Upper Panel and D-Pad are handled as separate GPIOs/Interrupts
const char* upper_panel[3][4] = {
    {"2nd", "ALPHA", "GRAPH", "MATH"}, // Base
    {"", "", "PLOT", ""},              // 2nd
    {"", "", "Z", "Y"}                 // Alpha
};
*/

#include <Arduino.h>
#include "renderer.h"
#include "settings.h"
#include "taskManager.h"

// --- OBJECTS ---
Renderer renderer;
TaskManager taskManager;

void setup() {
    Serial.begin(115200);

    // 2. Initialize Screen & UI
    renderer.begin(); // This loads LVGL and the Dark Theme

    // 3. Inject Data into Header
    // We manually set these for now to prove the UI works
    renderer.setHeaderInfo(
        "Blayne's Calculator",
        "Dec 22 2025"
    );
    
    // 4. Test the Battery Icon
    // Let's set it to 85% and 120uA to see if the green bar appears
    renderer.setBattery(85, 120.5);

    // 5. Start the Logic Engine
    taskManager.begin();
}

void loop() {
    // 1. Keep the OS alive
    taskManager.update();
    
    // 2. Update the Screen Animations
    renderer.update();
    
    // 3. Yield to CPU (Vital for LVGL stability)
    delay(5);
}