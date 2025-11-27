#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>

// --- HARDWARE ---
#define SDA_PIN 8
#define SCL_PIN 9
#define JOY_Y_PIN 0  
#define JOY_X_PIN 1  
#define JOY_SW_PIN 3 

// --- DISPLAY ---
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_ADDR 0x3C 
Adafruit_SH1106G display = Adafruit_SH1106G(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// --- BITMAPS (SPRITES) ---
// 11x7 Player Ship
const unsigned char PROGMEM ship_bmp[] = {
  0x00, 0x00, 0x18, 0x00, 0x38, 0x00, 0x7e, 0x00, 0xff, 0xc0, 0xff, 0xe0, 
  0x7f, 0xc0, 0x38, 0x00, 0x18, 0x00
};
// 8x8 Alien Enemy
const unsigned char PROGMEM alien_bmp[] = {
  0x3c, 0x7e, 0xdb, 0xff, 0xff, 0xdb, 0xa5, 0x42
};

// --- GAME OBJECTS ---
struct GameObject {
  int x;
  int y;
  bool active;
};

// Settings
#define MAX_BULLETS 5
#define MAX_ENEMIES 6
#define SHIP_W 11
#define SHIP_H 9
#define ALIEN_W 8
#define ALIEN_H 8

// Global Variables
int playerX = 10;
int playerY = 28;
int score = 0;
int lives = 3;
bool gameOver = false;

// Object Pools
GameObject bullets[MAX_BULLETS];
GameObject enemies[MAX_ENEMIES];

// Timers
unsigned long lastFireTime = 0;
unsigned long lastEnemySpawn = 0;
unsigned long lastUpdate = 0;

void setup() {
  pinMode(JOY_SW_PIN, INPUT_PULLUP);
  
  Wire.setPins(SDA_PIN, SCL_PIN);
  Wire.begin();
  
  if(!display.begin(OLED_ADDR, true)) {
    while(1);
  }
  
  display.clearDisplay();
  display.setTextColor(SH110X_WHITE);
  
  // Initialize objects
  resetGame();
}

void loop() {
  if (gameOver) {
    drawGameOver();
    if (digitalRead(JOY_SW_PIN) == LOW) {
      resetGame();
      delay(500);
    }
    return;
  }

  // Game Loop Speed (30 FPS approx)
  if (millis() - lastUpdate > 30) {
    lastUpdate = millis();
    
    handleInput();
    updateBullets();
    updateEnemies();
    checkCollisions();
    
    drawGame();
  }
}

// --- INPUT & MOVEMENT ---
void handleInput() {
  int yRaw = analogRead(JOY_Y_PIN);
  int xRaw = analogRead(JOY_X_PIN);
  
  // Y Movement (Pin 0: Low=UP, High=DOWN)
  if (yRaw < 1000 && playerY > 0) playerY -= 2;
  if (yRaw > 3000 && playerY < SCREEN_HEIGHT - SHIP_H) playerY += 2;

  // X Movement (Pin 1: Low=RIGHT, High=LEFT)
  if (xRaw < 1000 && playerX < SCREEN_WIDTH - SHIP_W) playerX += 2;
  if (xRaw > 3000 && playerX > 0) playerX -= 2;

  // Shooting (Button)
  if (digitalRead(JOY_SW_PIN) == LOW) {
    if (millis() - lastFireTime > 250) { // Cooldown 250ms
      fireBullet();
      lastFireTime = millis();
    }
  }
}

void fireBullet() {
  for (int i = 0; i < MAX_BULLETS; i++) {
    if (!bullets[i].active) {
      bullets[i].active = true;
      bullets[i].x = playerX + SHIP_W;
      bullets[i].y = playerY + (SHIP_H / 2);
      break; 
    }
  }
}

// --- UPDATE LOGIC ---
void updateBullets() {
  for (int i = 0; i < MAX_BULLETS; i++) {
    if (bullets[i].active) {
      bullets[i].x += 4; // Bullet speed
      if (bullets[i].x > SCREEN_WIDTH) {
        bullets[i].active = false; // Deactivate if off screen
      }
    }
  }
}

void updateEnemies() {
  // 1. Spawn Enemies
  if (millis() - lastEnemySpawn > 1000) { // Spawn every 1 second
    for (int i = 0; i < MAX_ENEMIES; i++) {
      if (!enemies[i].active) {
        enemies[i].active = true;
        enemies[i].x = SCREEN_WIDTH;
        enemies[i].y = random(0, SCREEN_HEIGHT - ALIEN_H);
        break;
      }
    }
    lastEnemySpawn = millis();
  }

  // 2. Move Enemies
  for (int i = 0; i < MAX_ENEMIES; i++) {
    if (enemies[i].active) {
      enemies[i].x -= 2; // Enemy speed
      if (enemies[i].x < 0) {
        enemies[i].active = false; // Enemy passed you (no penalty in this simplified version)
      }
    }
  }
}

// --- COLLISIONS ---
void checkCollisions() {
  // Bullet vs Enemy
  for (int i = 0; i < MAX_BULLETS; i++) {
    if (!bullets[i].active) continue;
    
    for (int j = 0; j < MAX_ENEMIES; j++) {
      if (!enemies[j].active) continue;
      
      // Simple AABB Collision (Box overlapping Box)
      if (bullets[i].x < enemies[j].x + ALIEN_W &&
          bullets[i].x + 2 > enemies[j].x &&
          bullets[i].y < enemies[j].y + ALIEN_H &&
          bullets[i].y + 2 > enemies[j].y) {
            
            // Hit!
            bullets[i].active = false;
            enemies[j].active = false;
            score += 10;
      }
    }
  }

  // Player vs Enemy
  for (int j = 0; j < MAX_ENEMIES; j++) {
    if (!enemies[j].active) continue;

    if (playerX < enemies[j].x + ALIEN_W &&
        playerX + SHIP_W > enemies[j].x &&
        playerY < enemies[j].y + ALIEN_H &&
        playerY + SHIP_H > enemies[j].y) {
          
          // Crash!
          enemies[j].active = false;
          lives--;
          if (lives <= 0) gameOver = true;
    }
  }
}

// --- DRAWING ---
void drawGame() {
  display.clearDisplay();

  // Draw Player
  display.drawBitmap(playerX, playerY, ship_bmp, 12, 9, SH110X_WHITE);

  // Draw Bullets
  for (int i = 0; i < MAX_BULLETS; i++) {
    if (bullets[i].active) {
      display.drawLine(bullets[i].x, bullets[i].y, bullets[i].x + 4, bullets[i].y, SH110X_WHITE);
    }
  }

  // Draw Enemies
  for (int i = 0; i < MAX_ENEMIES; i++) {
    if (enemies[i].active) {
       display.drawBitmap(enemies[i].x, enemies[i].y, alien_bmp, 8, 8, SH110X_WHITE);
    }
  }

  // Draw HUD (Heads Up Display)
  display.setCursor(0, 0);
  display.print("Score:");
  display.print(score);
  display.setCursor(80, 0);
  display.print("HP:");
  display.print(lives);

  display.display();
}

void drawGameOver() {
  display.clearDisplay();
  display.setCursor(35, 20);
  display.print("GAME OVER");
  display.setCursor(35, 35);
  display.print("Score: ");
  display.print(score);
  display.setCursor(10, 50);
  display.print("Button to Restart");
  display.display();
}

void resetGame() {
  playerX = 10; 
  playerY = 28;
  score = 0;
  lives = 3;
  gameOver = false;

  // Clear all entities
  for(int i=0; i<MAX_BULLETS; i++) bullets[i].active = false;
  for(int i=0; i<MAX_ENEMIES; i++) enemies[i].active = false;
}