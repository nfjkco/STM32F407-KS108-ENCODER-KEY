#ifndef KS108_H_INCLUDED
#define KS108_H_INCLUDED

#include "main.h"
#include <stdbool.h>
#include "Font.h"



#define  SYSTEM_CORE_CLOCK              72  //72 Mhz

#define __KS108_Screen_Width          	128
#define __KS108_Screen_Height         	64

#define __KS108_ChipSelectActive 	 	HIGHT    //LOW = active low cs --- HIGHT = active hight cs

#define __KS108_Command_On				0x3F
#define __KS108_Command_Off				0x3E
#define __KS108_Command_Set_Address		0x40
#define __KS108_Command_Set_Page	   	0xB8
#define __KS108_Command_Display_Start	0xC0

#define	__KS108_Screen_Line_Height		8
#define __KS108_Screen_Lines				__KS108_Screen_Height / __KS108_Screen_Line_Height
#define __KS108_Screen_Chips			2

#define __KS108_BUSY_FLAG				0x80

#define GetMaxX()						((unsigned int)__KS108_Screen_Width-1)
#define GetMaxY()						((unsigned int)__KS108_Screen_Height-1)

#define OUTPUTS 0
#define INPUTS  1

#define HIGHT 1
#define LOW   0

enum Chip_t
{
	Chip_1,
	Chip_2,
	Chip_All
};

enum OperatingMode_t
{
	Non_Inverted,
	Inverted
};

enum Color_t
{
	WHITE = 0x00,
	BLACK = 0xFF
};


typedef struct
{
	uint8_t X;
	uint8_t Y;
	enum OperatingMode_t Mode;
}KS108_t;
//------------------------------------------------//

void KS108_SendCommand(const uint8_t Command, enum Chip_t Chip);
void KS108_SendData(const uint8_t Data, enum Chip_t Chip);
void KS108_Init(void);
void KS108_Screen_Update(void);
void KS108_InvertMode(void);
void KS108_Clear(void);
void KS108_ClearLine(const uint8_t Line);
void KS108_GotoX(const uint8_t X);
void KS108_GotoY(const uint8_t Y);
void KS108_GotoXY(const uint8_t X, const uint8_t Y);
void KS108_GotoLine(const uint8_t line);
uint8_t KS108_GetX(void);
uint8_t KS108_GetY(void);
uint8_t KS108_GetLine(void);

void KS108_SetPixel(const uint8_t X, const uint8_t Y, enum Color_t Color);
void KS108_SetPixels(uint8_t X1, uint8_t Y1, uint8_t X2, uint8_t Y2, enum Color_t Color);
void KS108_DrawBitmap(const unsigned char *bitmap, unsigned char x, unsigned char y,unsigned char Width, unsigned char Height);
void KS108_DrawLine(const uint8_t X1, const uint8_t Y1, const uint8_t X2, const uint8_t Y2, enum Color_t Color);
void KS108_DrawHLine(uint8_t X1, uint8_t X2, const uint8_t Y, enum Color_t Color);
void KS108_DrawVLine(uint8_t Y1, uint8_t Y2, const uint8_t X, enum Color_t Color);
void KS108_DrawRectangle(const uint8_t X1, const uint8_t Y1, const uint8_t X2, const uint8_t Y2, enum Color_t Color);
void KS108_DrawRoundRectangle(const uint8_t X1, const uint8_t Y1, const uint8_t X2, const uint8_t Y2, const uint8_t Radius, enum Color_t Color);
void KS108_DrawTriangle(const uint8_t X1, const uint8_t Y1, const uint8_t X2, const uint8_t Y2, const uint8_t X3, const uint8_t Y3, enum Color_t Color);
void KS108_DrawCircle(const uint8_t CenterX, const uint8_t CenterY, uint8_t Radius, enum Color_t Color);

void KS108_FillScreen(enum Color_t Color);
void KS108_FillRectangle(const uint8_t X1, const uint8_t Y1, const uint8_t X2, const uint8_t Y2, enum Color_t Color);
void KS108_FillRoundRectangle(const uint8_t X1, const uint8_t Y1, const uint8_t X2, const uint8_t Y2, const uint8_t Radius, enum Color_t Color);
void KS108_FillTriangle(uint8_t X1, uint8_t Y1, uint8_t X2, uint8_t Y2, uint8_t X3, uint8_t Y3, enum Color_t Color);
void KS108_FillCircle(const uint8_t CenterX, const uint8_t CenterY, const uint8_t Radius, enum Color_t Color);

void KS108_InvertScreen(void);
void KS108_InvertRect(uint8_t X1, uint8_t Y1, uint8_t X2, uint8_t Y2);

void KS108_ScrollRight(uint8_t s);
void KS108_ScrollLeft(uint8_t s);
void KS108_ScrollDown(uint8_t s);
void KS108_ScrollUp(uint8_t s);

//-----------------------------------------------------------------------------//
#endif
