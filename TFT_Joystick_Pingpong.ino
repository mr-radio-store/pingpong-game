/*
Pingpong Game
TFT LCD ST7735S
Analog Joystick

Wire Connection 
1. TFT + UNO
ST7735 Pin	Arduino Pin
VCC	        5V or 3.3V
GND	        GND
CS	        D10
RST	        D9
DC (A0)	D8
SDA (MOSI)	D11
SCK	        D13
2.  Analog Joystick + Arduino Uno
Joystick Pin	Arduino Uno Pin	Function
VCC	            5V	            Power supply
GND	            GND	            Ground
VRx	            A0	            Horizontal analog input
VRy	            A1	            Vertical analog input
SW	            D2 (optional)	Button (digital read)
*/

#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include <SPI.h>

#define TFT_CS     10
#define TFT_RST    9
#define TFT_DC     8

#define JOY_X A0
#define JOY_Y A1

Adafruit_ST7735 tft = Adafruit_ST7735(TFT_CS, TFT_DC, TFT_RST);

#define WIDTH  128
#define HEIGHT 160
#define PADDLE_WIDTH 8
#define PADDLE_HEIGHT 32
#define BALL_SIZE 4

int leftPaddleY = HEIGHT / 2 - PADDLE_HEIGHT / 2;
int rightPaddleY = HEIGHT / 2 - PADDLE_HEIGHT / 2;
int ballX = WIDTH / 2, ballY = HEIGHT / 2;
int ballSpeedX = 2, ballSpeedY = 2;  // Increased speed to 2

void setup() {
  Serial.begin(9600);

  tft.initR(INITR_BLACKTAB); // Choose your TFT model: INITR_BLACKTAB
  tft.setRotation(1); 
  tft.fillScreen(ST77XX_BLACK);

  // Draw initial paddles
  drawPaddle(0, leftPaddleY, ST77XX_WHITE);
  drawPaddle(WIDTH - PADDLE_WIDTH, rightPaddleY, ST77XX_WHITE);

  // Draw initial ball
  drawBall(ballX, ballY, ST77XX_WHITE);
}

void loop() {
  int yVal = analogRead(JOY_Y); // Read joystick Y-axis for paddle movement
  int newY = map(yVal, 0, 1023, 0, HEIGHT - PADDLE_HEIGHT); // Map to screen height

  // Move left paddle based on joystick
  leftPaddleY = newY;
  if (leftPaddleY < 0) leftPaddleY = 0;
  if (leftPaddleY > HEIGHT - PADDLE_HEIGHT) leftPaddleY = HEIGHT - PADDLE_HEIGHT;

  // AI for right paddle (simple vertical movement)
  if (ballY < rightPaddleY + PADDLE_HEIGHT / 2) rightPaddleY--;
  if (ballY > rightPaddleY + PADDLE_HEIGHT / 2) rightPaddleY++;

  // Move ball
  ballX += ballSpeedX;
  ballY += ballSpeedY;

  // Ball collision with top and bottom
  if (ballY <= 0 || ballY >= HEIGHT - BALL_SIZE) {
    ballSpeedY = -ballSpeedY;
  }

  // Ball collision with paddles
  if (ballX <= PADDLE_WIDTH && ballY >= leftPaddleY && ballY <= leftPaddleY + PADDLE_HEIGHT) {
    ballSpeedX = -ballSpeedX;
  }

  if (ballX >= WIDTH - PADDLE_WIDTH - BALL_SIZE && ballY >= rightPaddleY && ballY <= rightPaddleY + PADDLE_HEIGHT) {
    ballSpeedX = -ballSpeedX;
  }

  // Ball out of bounds (left side)
  if (ballX <= 0 || ballX >= WIDTH) {
    // Reset ball position
    ballX = WIDTH / 2;
    ballY = HEIGHT / 2;
    ballSpeedX = -ballSpeedX;
    ballSpeedY = random(-1, 2); // Random vertical direction
  }

  // Draw everything
  tft.fillScreen(ST77XX_BLACK);
  drawPaddle(0, leftPaddleY, ST77XX_WHITE); // Left paddle
  drawPaddle(WIDTH - PADDLE_WIDTH, rightPaddleY, ST77XX_WHITE); // Right paddle
  drawBall(ballX, ballY, ST77XX_WHITE); // Ball

  delay(10); // Control the speed of the game loop
}

void drawPaddle(int x, int y, uint16_t color) {
  tft.fillRect(x, y, PADDLE_WIDTH, PADDLE_HEIGHT, color);
}

void drawBall(int x, int y, uint16_t color) {
  tft.fillRect(x, y, BALL_SIZE, BALL_SIZE, color);
}
