#include <stdio.h>
#include <unistd.h>
#include <time.h>
#include <termios.h>
#include <stdlib.h>

#define WIDTH 30
#define HEIGHT 20

typedef struct point {
  int h;
  int w;
}point;

point snake[WIDTH * HEIGHT];
point* head;
point apple;
int len;
char dir; // 0 - right, 1 - left, 2 - up, 3 - down
char board[HEIGHT][WIDTH];

point randp(){
  point p;
  do {
      p.w = 1 + rand() % (WIDTH - 2);   // 1..WIDTH-2
      p.h = 1 + rand() % (HEIGHT - 2);  // 1..HEIGHT-2
  } while (board[p.h][p.w] == 'O' || board[p.h][p.w] == 'o');
  return p;
}



void reset(){
  for(int i = 1; i < HEIGHT - 1; i++){
    for (int j = 1 ; j < WIDTH - 1; j++) {
      board[i][j] = ' ';    
    }
  }
}

void init(){
  for (int i = 0; i < HEIGHT;i++){
    board[i][0] = '#'; 
  }
  for (int i = 0; i < WIDTH;i++){
    if(i % 3 == 0)    
      board[0][i] = '#'; 
    else 
      board[0][i] = ' ';
  }
  for (int i = 0; i < HEIGHT;i++){
        board[i][WIDTH - 1] = '#'; 
  }
  for (int i = 0; i < WIDTH;i++){
    if(i % 3 == 0)    
      board[HEIGHT - 1][i] = '#'; 
    else
      board[HEIGHT - 1][i] = ' '; 
  }

  reset();
  apple = randp();
  for (int i = 0; i < WIDTH * HEIGHT; i++) {
    snake[i].h = -1;
  }
  head = &snake[0];
  head->w = WIDTH / 2;
  head->h = HEIGHT / 2;
  len = 1;
  dir = 0;
}

void update(){
  reset();
   switch (dir) {
    case 0:
      head->w++;  
      break;

    case 1:
      head->w--;  
      break;

    case 2:
      head->h++;  
      break;

    case 3:
      head->h--;  
      break;
  }

  char hit = 0;
  if(head->h == apple.h && head->w == apple.w){
    snake[len] = apple;
    len++;
    hit = 1;
  }

  for (int i = len - 1; i > 0; i--) {
    snake[i] = snake[i-1];
    board[snake[i].h][snake[i].w] = 'o';
  }
  


  board[head->h][head->w] = 'O';
  if (hit)
    apple = randp();
  board[apple.h][apple.w] = '@';
  
}


void draw(){
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c",board[i][j]);
    }
    printf("\n");
  }
  printf("Score: %d\nPress q to Quit\n", len-1);
}


int main(){
  printf("Snake Game\n");
  init();
  struct termios oldt, newt;
  char c;

  if (tcgetattr(STDIN_FILENO, &oldt) != 0){
    perror("getattr\n");
    exit(1);
  }
  
  newt = oldt;

  newt.c_lflag &= ~(ICANON | ECHO);
  newt.c_cc[VMIN] = 0;
  newt.c_cc[VTIME] = 0;

  if(tcsetattr(STDIN_FILENO, TCSANOW, &newt) != 0){
    perror("setattr\n");
    exit(1);
  }
  clock_t time = clock();
  while(1){

    if(clock() - time >= 250){
      update();
      time = clock();
    }
    draw();
    fflush(stdout);
    usleep(50000); // 0.1 sec per frame
    read(STDIN_FILENO, &c, 1);
    switch (c) {
      case 'q':
        // exit
        tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
        return 0;
        break;
      case 'j':
        dir = 1;
        break;
      case 'l':
        dir = 0;
        break;
      case 'k':
        dir = 2;
        break;
      case 'i':
        dir = 3;
        break;
    }

    printf("\033[2J\033[H"); // clear + move cursor home
    if(head->h == 0 || head->h == HEIGHT-1 || head->w == 0 || head->w == WIDTH-1){
      break;
    }
    for (int i = 1 ; i < len ; i++) {
      if (snake[i].w == head->w && snake[i].h == head->h)
        break;
    }

  }
  
  
  while(c != 'q')
    read(STDIN_FILENO, &c, 1);

  tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
  return 0;
}
