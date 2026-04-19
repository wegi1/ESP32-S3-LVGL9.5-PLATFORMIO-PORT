
#include <lvgl.h>

#include <demos/lv_demos.h>
#include <7inch_board.h>

 
static const char clr_scr[] = {"\033[2J\033[3J\033[92m\033[0;0f"};

void setup()
{

  BoardInit(true, 50);
  Serial.printf("Core no : %d\n\r", xPortGetCoreID());
}

void loop()
{
  while (1)
  {
    lv_timer_handler();
    delay(5);
  }
}
