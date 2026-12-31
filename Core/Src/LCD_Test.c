#include "LCD_Test.h"
#include <stdio.h>
#include "GLCD/AF8x8.h"
#include "GLCD/bitmap.h"
#include "GLCD/KS108.h"

//کاراکترهای سفارشی زیر فقط در فونت 8*8 وجود دارند
#define ant           0xa3
#define ant1          0x99
#define ant2          0xa4
#define ant3          0xa8
#define ant4          0xaa
#define bat           0xac
#define bat1          0xad
#define bat2          0xaf
#define bat3          0xb2
#define like          0x88
#define unlike        0x89
#define alarm         0x8b
#define speaker       0x8f
#define music         0x91
#define plugin        0x92
#define temp          0x93
#define hum           0x94
#define lock          0xa6
#define unlock        0xa7

static char buffer[50];

void LCD_Test_Run(void)
{
  KS108_Clear(); //پاک کردن بافر صفحه نمایش
  SetLetter(E_LETTER);//چپ چین کردن نوشتار
  SetFont(AF8x8); // تنظیم فونت
  LcdFontXScale(1);//تنظیم عرض فونت
  LcdFontYScale(1);//تنظیم ارتفاع فونت


  sprintf(buffer,"%c%c%c",ant,ant2,ant4);//قرار دادن چند کاراکتر داخل یک آرایه
  DrawString(0/*line*/, 0/*x*/,buffer/*text*/, BLACK/*font color*/, WHITE/*back ground color*/);

  SetLine(0,3);//تنظيم مختصات بر اساس سطر
  PutChar(bat);//نمايش فقط یک کاراکتر
  SetLine(0,4);
  PutChar(bat1);
  SetLine(0,5);
  PutChar(bat2);
  SetLine(0,6);
  PutChar(alarm);
  SetLine(0,7);
  PutChar(music);
  SetLine(0,8);
  PutChar(plugin);
  SetLine(0,9);
  PutChar(temp);
  SetLine(0,10);
  PutChar(hum);
  SetLine(0,11);
  PutChar(lock);
  SetLine(0,12);
  PutChar(unlock);


  SetLetter(P_LETTER);//راستچین کردن نوشتار
  DrawString(1, 0, "بسم الله رحمن الرحيم", BLACK, WHITE);
  DrawString(2, 0, "شرکت نوین فنون کرمان ", BLACK, WHITE);
  DrawString(3, 0, "قابليت نمايش فونت فارسي", BLACK, WHITE);
  SetLetter(E_LETTER);//چپ چین کردن نوشتار
  DrawString(5, 0, "STM32CubeIDE", BLACK, WHITE);
  DrawString(6, 0, "NFJKCO.ir", BLACK, WHITE);
  DrawString(7, 0, "KS108 GLCD", BLACK, WHITE);
  KS108_Screen_Update();//رفرش صفحه نمایش
  HAL_Delay(3000);
  KS108_Clear();

  SetLetter(P_LETTER);//
  sprintf(buffer, "نوین فنون کرمان");
  TextBox (0, 0,  GetMaxX(),   LcdFontHeight()+2 , buffer,  ALINE_CENTER | BORDER_RECT | BORDER_FILL  | BORDER_BEVEL);
  TextBox (0, 20, GetMaxX(), 20+LcdFontHeight()+2 , buffer, ALINE_RIGHT  | BORDER_RECT | BORDER_BEVEL );
  TextBox (0, 40, GetMaxX(), 40+LcdFontHeight()+2 , buffer, ALINE_LEFT   | BORDER_RECT );

  KS108_Screen_Update();
  HAL_Delay(3000);

  KS108_Clear();

  SetLetter(E_LETTER);//
  sprintf(buffer, "NFJKCO.");
  TextBox (0, 0,  GetMaxX(),   LcdFontHeight()+2 , buffer,  ALINE_CENTER  | BORDER_RECT | BORDER_FILL  | BORDER_BEVEL);
  TextBox (0, 20, GetMaxX(), 20+LcdFontHeight()+2 , buffer, ALINE_RIGHT   | BORDER_RECT | BORDER_BEVEL );
  TextBox (0, 40, GetMaxX(), 40+LcdFontHeight()+2 , buffer, ALINE_LEFT    | BORDER_RECT  );

  KS108_Screen_Update();
  HAL_Delay(3000);

  KS108_Clear();
  KS108_DrawBitmap( phone/*bitmap*/ , 0/*x*/ , 0/*y*/ , 128/*width*/ , 64/*height*/);//نمایش تصویر
  KS108_Screen_Update();
  HAL_Delay(1000);
  KS108_Clear();
  KS108_DrawBitmap( car , 0 , 0 , 128 , 64 );
  KS108_Screen_Update();
  HAL_Delay(1000);

  KS108_InvertScreen();
  KS108_Screen_Update();
  HAL_Delay(1000);
  KS108_InvertScreen();
  KS108_Screen_Update();
  HAL_Delay(1000);

  KS108_Clear();

  SetLetter(E_LETTER);
  for(int number=0;number<=10;number++)
  {
    sprintf(buffer,"Show number : %d   ",number);//نحوه نمایش متغیر
    DrawString( 0 , 0 ,buffer ,BLACK,WHITE);
    HAL_Delay(100);
    KS108_Screen_Update();
  }
  HAL_Delay(1000);


  KS108_Clear();

  SetCursor(0/*x*/, 0/*y*/);//تنظیم مختصات بر اساس پیکسل
  SetFont(AF8x8);
  LcdFontXScale(2);//تنظیم عرض فونت
  LcdFontYScale(2);//تنظیم ارتفاع فونت
  Puts("micronik.ir");
  KS108_Screen_Update();
  HAL_Delay(1000);

  // scroll right
  for (uint8_t scroll = 0; scroll < 0x0F; scroll++) {
    KS108_ScrollRight(1);
    KS108_Screen_Update();
    HAL_Delay(10);
  }
  HAL_Delay(1000);
  // scroll left
  for (uint8_t scroll = 0; scroll < 0x0F; scroll++) {
    KS108_ScrollLeft(1);
    KS108_Screen_Update();
    HAL_Delay(10);
  }
  HAL_Delay(1000);
  // scroll right-up
  for (uint8_t scroll = 0; scroll < GetMaxY()/2; scroll++) {
    KS108_ScrollRight(1);
    KS108_ScrollUp(1);
    KS108_Screen_Update();
    HAL_Delay(10);
  }
  HAL_Delay(1000);
  // scroll left-up
  for (uint8_t scroll = 0; scroll < GetMaxY()/2; scroll++) {
    KS108_ScrollLeft(1);
    KS108_ScrollUp(1);
    KS108_Screen_Update();
    HAL_Delay(10);
  }
  HAL_Delay(1000);
}

/* تست جدید: نمایش ردیف‌به‌ردیف کاراکترها، یک بار پس از هر ریست */
void LCD_Test_Cells(void)
{
  static bool finished = false;
  static const unsigned char chars[] =
      "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
  const unsigned int count = sizeof(chars) - 1U;
  const unsigned int text_y = (__KS108_Screen_Height - 8U) / 2U;
  unsigned int index = 0;

  if (finished) {
    return;
  }

  SetFont(AF8x8);
  LcdFontXScale(1);
  LcdFontYScale(1);
  LcdFontFixed(0);
  LcdRot(0);
  LcdReverse(0);
  SetFgColor(BLACK);
  SetBkColor(WHITE);

  KS108_Clear();
  SetLetter(P_LETTER);
  PutText(0, text_y, GetMaxX(), GetMaxY(), "تست ال سی دی", ALINE_CENTER);
  KS108_Screen_Update();
  HAL_Delay(3000);

  KS108_Clear();
  SetLetter(E_LETTER);
  for (unsigned int y = 0; y < __KS108_Screen_Height; y += 8U) {
    for (unsigned int x = 0; x < __KS108_Screen_Width; x += 8U) {
      SetCursor(x, y);
      PutChar(chars[index]);
      KS108_Screen_Update();
      HAL_Delay(60);

      if (++index == count) {
        index = 0;
      }
    }
  }

  KS108_Clear();
  SetLetter(P_LETTER);
  PutText(0, text_y, GetMaxX(), GetMaxY(), "تست تمام شد", ALINE_CENTER);
  KS108_Screen_Update();

  finished = true;
}
