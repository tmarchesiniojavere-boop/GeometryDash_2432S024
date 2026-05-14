// Geometry Dash - Rebuild
// Landscape mode (320x240) with dual input

#define LGFX_USE_V1
#include "Arduino.h"
#include <LovyanGFX.hpp>

class LGFX : public lgfx::LGFX_Device {
  lgfx::Panel_ILI9341 _panel_instance;
  lgfx::Bus_SPI _bus_instance;
  lgfx::Light_PWM _light_instance;
  lgfx::Touch_XPT2046 _touch_instance;

public:
  LGFX(void) {
    {
      auto cfg = _bus_instance.config();
      cfg.spi_host = HSPI_HOST;
      cfg.spi_mode = 0;
      cfg.freq_write = 55000000;
      cfg.freq_read = 20000000;
      cfg.spi_3wire = false;
      cfg.use_lock = true;
      cfg.dma_channel = 1;
      cfg.pin_sclk = 14;
      cfg.pin_mosi = 13;
      cfg.pin_miso = 12;
      cfg.pin_dc = 2;
      _bus_instance.config(cfg);
      _panel_instance.setBus(&_bus_instance);
    }

    {
      auto cfg = _panel_instance.config();
      cfg.pin_cs = 15;
      cfg.pin_rst = -1;
      cfg.pin_busy = -1;
      cfg.memory_width = 240;
      cfg.memory_height = 320;
      cfg.panel_width = 240;
      cfg.panel_height = 320;
      cfg.offset_x = 0;
      cfg.offset_y = 0;
      cfg.offset_rotation = 0;
      cfg.dummy_read_pixel = 8;
      cfg.dummy_read_bits = 1;
      cfg.readable = true;
      cfg.invert = false;
      cfg.rgb_order = false;
      cfg.dlen_16bit = false;
      cfg.bus_shared = true;
      _panel_instance.config(cfg);
    }

    {
      auto cfg = _light_instance.config();
      cfg.pin_bl = BACKLIGHT_PIN;
      cfg.invert = false;
      cfg.freq = 44100;
      cfg.pwm_channel = 7;
      _light_instance.config(cfg);
      _panel_instance.setLight(&_light_instance);
    }

    {
      auto cfg = _touch_instance.config();
      cfg.pin_cs = TOUCH_CS_PIN;
      cfg.x_min = 200;
      cfg.x_max = 3800;
      cfg.y_min = 200;
      cfg.y_max = 3800;
      cfg.pin_int = -1;
      cfg.bus_shared = true;
      cfg.spi_host = HSPI_HOST;
      cfg.freq = 2500000;
      _touch_instance.config(cfg);
      _panel_instance.setTouch(&_touch_instance);
    }

    setPanel(&_panel_instance);
  }
};

static LGFX tft;

// ==================== DISPLAY CONFIGURATION ====================
const int ScreenWidth = 320;      // Screen width in landscape mode
const int ScreenHeight = 240;     // Screen height in landscape mode
const int GroundY = 200;          // Ground Y position (40px from bottom)

// ==================== GAMEPLAY CONSTANTS ====================
const int GRID_SIZE = 20;         // Size of one grid block (20x20 pixels)
const float gravity = 0.8;         // Gravity applied to player per frame
const float jumpVelocity = -10;   // Initial upward velocity when jumping
const float scrollSpeed = 4.0;    // Speed at which level scrolls (pixels per frame)

// ==================== PLAYER CONFIGURATION ====================
const int PLAYER_SIZE = 18;       // Player square size (slightly smaller than grid)
const uint16_t PLAYER_COLOR = 0xF800;  // Player color (red)
const int PLAYER_START_X = 80;    // Player starting X position (1/3 of screen)
const int PLAYER_START_Y = 180;   // Player starting Y position (on ground)

// ==================== LEVEL CONFIGURATION ====================
const int MAX_OBJECTS = 50;       // Maximum number of level objects
const uint16_t BLOCK_COLOR = 0x07E0;    // Block color (green)
const uint16_t SPIKE_COLOR = 0xFFFF;    // Spike color (white)
const uint16_t GROUND_COLOR = 0x8410;   // Ground line color (dark blue)
const uint16_t BG_COLOR = 0x0000;       // Background color (black)

// ==================== INPUT CONFIGURATION ====================
const int BUTTON_PIN = 0;         // Boot button GPIO pin
const int TOUCH_CS_PIN = 33;      // Touch screen chip select pin
const int BACKLIGHT_PIN = 21;     // Backlight control pin

// Player structure
struct Player {
  float x, y;
  int size;
  float velocityY;
  bool isJumping;
  uint16_t color;
};

// Level object structure
struct LevelObject {
  String type;
  int gridX, gridY;
  uint16_t color;
  bool visible;
};

// Game variables
Player player;
LevelObject levelObjects[MAX_OBJECTS];
int objectCount = 0;
float worldOffset = 0;
bool gameOver = false;
lgfx::touch_point_t tp;

void setup();
void createTestLevel();
void loop();
void updateGame();
void renderGame();

void setup() {
  Serial.begin(115200);
  Serial.println("Geometry Dash Rebuild - Phase 1");
  
  pinMode(BACKLIGHT_PIN, OUTPUT);
  digitalWrite(BACKLIGHT_PIN, HIGH);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  
  tft.init();
  tft.initDMA();
  tft.startWrite();
  tft.fillScreen(BG_COLOR);
  tft.setRotation(1);
  
  player.x = PLAYER_START_X;
  player.y = PLAYER_START_Y;
  player.velocityY = 0;
  player.isJumping = false;
  player.size = PLAYER_SIZE;
  player.color = PLAYER_COLOR;
  
  createTestLevel();
  
  Serial.println("Setup complete");
}

void createTestLevel() {
  objectCount = 0;
  
  // Add simple test obstacles
  levelObjects[objectCount++] = {"block", 15, 8, BLOCK_COLOR, true};
  levelObjects[objectCount++] = {"spike", 20, 9, SPIKE_COLOR, true};
  levelObjects[objectCount++] = {"block", 25, 8, BLOCK_COLOR, true};
  
  Serial.print("Test level loaded with ");
  Serial.print(objectCount);
  Serial.println(" objects");
}

void loop() {
  updateGame();
  renderGame();
}

void updateGame() {
  // Boot button input
  int buttonState = digitalRead(BUTTON_PIN);
  if (buttonState == LOW && !player.isJumping) {
    player.velocityY = jumpVelocity;
    player.isJumping = true;
  }
  
  // Touch input
  if (tft.getTouch(&tp) && !player.isJumping) {
    player.velocityY = jumpVelocity;
    player.isJumping = true;
  }
  
  player.velocityY += gravity;
  player.y += player.velocityY;
  
  if (player.y >= GroundY - GRID_SIZE) {
    player.y = GroundY - GRID_SIZE;
    player.velocityY = 0;
    player.isJumping = false;
  }
  
  worldOffset += scrollSpeed;
}

void renderGame() {
  tft.fillScreen(0x0000);
  
  tft.drawFastHLine(0, GroundY, ScreenWidth, 0x8410);
  
  for (int i = 0; i < objectCount; i++) {
    LevelObject obj = levelObjects[i];
    if (!obj.visible) continue;
    
    int objScreenX = obj.gridX * GRID_SIZE - (int)worldOffset;
    int objScreenY = obj.gridY * GRID_SIZE;
    
    if (objScreenX > -GRID_SIZE && objScreenX < ScreenWidth) {
      if (obj.type == "block") {
        tft.fillRect(objScreenX, objScreenY, GRID_SIZE, GRID_SIZE, obj.color);
      } else if (obj.type == "spike") {
        tft.fillTriangle(
          objScreenX + GRID_SIZE/2, objScreenY,
          objScreenX, objScreenY + GRID_SIZE,
          objScreenX + GRID_SIZE, objScreenY + GRID_SIZE,
          obj.color
        );
      }
    }
  }
  
  tft.fillRect(player.x, player.y, GRID_SIZE, GRID_SIZE, player.color);
  
  delay(16);
}
