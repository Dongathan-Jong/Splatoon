#include <Adafruit_NeoPixel.h>

#define PIN 18
#define WIDTH 16
#define HEIGHT 16
#define NUM_PLAYERS 3

#define GAME_TIME 30000 

#define up1 13
#define down1 14
#define right1 27
#define left1 26

#define up2 25
#define down2 33
#define right2 5
#define left2 32

#define up3 19
#define down3 23
#define right3 22
#define left3 21

Adafruit_NeoPixel strip(WIDTH * HEIGHT, PIN, NEO_GRB + NEO_KHZ800);

struct Point 
{
  int x;
  int y;
};

Point playerPos[NUM_PLAYERS];
uint32_t playerColor[NUM_PLAYERS];     
uint32_t playerHeadColor[NUM_PLAYERS];
uint32_t board[HEIGHT][WIDTH];

unsigned long gameStartTime = 0;
bool gameRunning = false;
bool waitingForStart = true;

int xyToIndex(int x, int y) 
{
  if (y % 2 == 0) 
  {
    return y * WIDTH + x;
  } 
  else 
  {
    return y * WIDTH + (WIDTH - 1 - x);
  }
}

void drawBoard() 
{
  for (int y = 0; y < HEIGHT; y++) 
  {
    for (int x = 0; x < WIDTH; x++) 
    {
      strip.setPixelColor(xyToIndex(x, y), board[y][x]);
    }
  }
  for (int p = 0; p < NUM_PLAYERS; p++) 
  {
    strip.setPixelColor(xyToIndex(playerPos[p].x, playerPos[p].y), playerHeadColor[p]);
  }
  strip.show();
}

void resetBoard() {
  for (int y = 0; y < HEIGHT; y++) 
  {
    for (int x = 0; x < WIDTH; x++) 
    {
      board[y][x] = strip.Color(0, 0, 0);
    }
  }
}

void resetGame() 
{
  resetBoard();

  playerPos[0] = {0, 0};
  playerPos[1] = {WIDTH - 1, 0};
  playerPos[2] = {WIDTH / 2, HEIGHT - 1};

  for (int p = 0; p < NUM_PLAYERS; p++) 
  {
    board[playerPos[p].y][playerPos[p].x] = playerColor[p];
  }

  gameStartTime = millis();
  gameRunning = true;
}

void movePlayer(int p, int dx, int dy) 
{
  playerPos[p].x += dx;
  playerPos[p].y += dy;

  if (playerPos[p].x < 0) playerPos[p].x = WIDTH - 1;
  if (playerPos[p].x >= WIDTH) playerPos[p].x = 0;
  if (playerPos[p].y < 0) playerPos[p].y = HEIGHT - 1;
  if (playerPos[p].y >= HEIGHT) playerPos[p].y = 0;

  board[playerPos[p].y][playerPos[p].x] = playerColor[p];
}

bool anyButtonPressed() 
{
  return digitalRead(up1) == LOW || digitalRead(down1) == LOW ||
         digitalRead(left1) == LOW || digitalRead(right1) == LOW ||
         digitalRead(up2) == LOW || digitalRead(down2) == LOW ||
         digitalRead(left2) == LOW || digitalRead(right2) == LOW ||
         digitalRead(up3) == LOW || digitalRead(down3) == LOW ||
         digitalRead(left3) == LOW || digitalRead(right3) == LOW;
}

void setup() 
{
  strip.begin();
  strip.show();
  randomSeed(analogRead(A0));

  playerColor[0] = strip.Color(0, 20, 0); 
  playerColor[1] = strip.Color(0, 0, 20);  
  playerColor[2] = strip.Color(20, 0, 0); 

  playerHeadColor[0] = strip.Color(0, 80, 0);  
  playerHeadColor[1] = strip.Color(0, 0, 80);  
  playerHeadColor[2] = strip.Color(80, 0, 0); 

  pinMode(up1, INPUT_PULLUP);
  pinMode(down1, INPUT_PULLUP);
  pinMode(left1, INPUT_PULLUP);
  pinMode(right1, INPUT_PULLUP);

  pinMode(up2, INPUT_PULLUP);
  pinMode(down2, INPUT_PULLUP);
  pinMode(left2, INPUT_PULLUP);
  pinMode(right2, INPUT_PULLUP);

  pinMode(up3, INPUT_PULLUP);
  pinMode(down3, INPUT_PULLUP);
  pinMode(left3, INPUT_PULLUP);
  pinMode(right3, INPUT_PULLUP);

  Serial.begin(9600);

  resetBoard();
  drawBoard();
}

void loop() 
{
  if (waitingForStart) 
  {
    if (anyButtonPressed()) 
    {
      resetGame();
      waitingForStart = false;
    }
    delay(50);
    return;
  }

  if (!gameRunning) 
  {
    waitingForStart = true;
    delay(1000);
    return;
  }

  if (digitalRead(up1) == LOW) movePlayer(0, 0, -1);
  else if (digitalRead(down1) == LOW) movePlayer(0, 0, 1);
  else if (digitalRead(left1) == LOW) movePlayer(0, -1, 0);
  else if (digitalRead(right1) == LOW) movePlayer(0, 1, 0);

  if (digitalRead(up2) == LOW) movePlayer(1, 0, -1);
  else if (digitalRead(down2) == LOW) movePlayer(1, 0, 1);
  else if (digitalRead(left2) == LOW) movePlayer(1, -1, 0);
  else if (digitalRead(right2) == LOW) movePlayer(1, 1, 0);

  if (digitalRead(up3) == LOW) movePlayer(2, 0, -1);
  else if (digitalRead(down3) == LOW) movePlayer(2, 0, 1);
  else if (digitalRead(left3) == LOW) movePlayer(2, -1, 0);
  else if (digitalRead(right3) == LOW) movePlayer(2, 1, 0);

  drawBoard();

  if (millis() - gameStartTime >= GAME_TIME) 
  {
    gameRunning = false;

    int counts[NUM_PLAYERS] = {0};
    for (int y = 0; y < HEIGHT; y++) 
    {
      for (int x = 0; x < WIDTH; x++) 
      {
        for (int p = 0; p < NUM_PLAYERS; p++) 
        {
          if (board[y][x] == playerColor[p]) counts[p]++;
        }
      }
    }

    int winner = 0;
    for (int p = 1; p < NUM_PLAYERS; p++) 
    {
      if (counts[p] > counts[winner]) winner = p;
    }

    Serial.print("Winner: Player ");
    Serial.println(winner + 1);

      for (int y = 0; y < HEIGHT; y++) 
      {
        for (int x = 0; x < WIDTH; x++) 
        {
          strip.setPixelColor(xyToIndex(x, y), playerHeadColor[winner]);
        }
      }
      strip.show();
  }

  delay(100);
}
